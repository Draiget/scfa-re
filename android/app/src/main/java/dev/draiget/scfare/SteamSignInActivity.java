package dev.draiget.scfare;

import android.app.Activity;
import android.content.ActivityNotFoundException;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Intent;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.graphics.Insets;
import android.graphics.Rect;
import android.os.Build;
import android.os.Bundle;
import android.text.Editable;
import android.text.TextWatcher;
import android.util.Log;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowManager;
import android.view.autofill.AutofillManager;
import android.view.inputmethod.EditorInfo;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

import com.google.zxing.BarcodeFormat;
import com.google.zxing.EncodeHintType;
import com.google.zxing.WriterException;
import com.google.zxing.common.BitMatrix;
import com.google.zxing.qrcode.QRCodeWriter;

import java.nio.ByteBuffer;
import java.nio.CharBuffer;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;
import java.util.Map;

/**
 * Full-screen portrait sign-in page for Steam (SteamSignIn). Kept separate from SetupActivity so the setup page stays
 * in landscape and never gets squished on return. Credentials go to Steam alone and are never written to disk; Google
 * Autofill and password managers are enabled on the username and password fields.
 */
public final class SteamSignInActivity extends Activity implements SteamSignIn.Page {
    private static final String TAG = "scfa";
    private static final String STEAM_APP = "com.valvesoftware.android.steam.community";
    private static final int QR_DP = 132;

    private SteamDownload steam;
    private SteamSignIn signIn;
    private EditText name;
    private EditText password;
    private EditText code;
    private Button go;
    private TextView problem;
    private String link;
    private boolean qrMode;
    private boolean qrScanned;
    private boolean confirming;
    private volatile boolean over;
    private boolean asking;
    private boolean handedOff;
    private boolean autofillCommitted;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        Window window = getWindow();
        if (window != null) {
            window.addFlags(WindowManager.LayoutParams.FLAG_SECURE);
            window.setSoftInputMode(WindowManager.LayoutParams.SOFT_INPUT_ADJUST_RESIZE
                | WindowManager.LayoutParams.SOFT_INPUT_STATE_HIDDEN);
        }
        try {
            steam = new SteamDownload();
        } catch (UnsatisfiedLinkError e) {
            Toast.makeText(this, getString(R.string.download_failed, String.valueOf(e.getMessage())),
                Toast.LENGTH_LONG).show();
            finish();
            return;
        }
        signIn = new SteamSignIn(steam, this, false);
        setContentView(R.layout.dialog_steam);
        View backdrop = findViewById(R.id.steam_backdrop);
        View card = findViewById(R.id.steam_card);
        ViewGroup.LayoutParams cardParams = card.getLayoutParams();
        int shortSide = Math.min(getResources().getDisplayMetrics().widthPixels,
            getResources().getDisplayMetrics().heightPixels);
        cardParams.width = Math.min(shortSide - dp(32), dp(440));
        card.setLayoutParams(cardParams);
        ScrollView scroll = findViewById(R.id.steam_scroll);
        if (Build.VERSION.SDK_INT >= 30 && window != null) {
            window.setDecorFitsSystemWindows(false);
            backdrop.setOnApplyWindowInsetsListener((view, insets) -> {
                Insets bars = insets.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
                int imeBottom = insets.getInsets(WindowInsets.Type.ime()).bottom;
                int pad = dp(16);
                int bottom = Math.max(bars.bottom, imeBottom) + (imeBottom > 0 ? dp(10) : pad);
                view.setPadding(bars.left + pad, bars.top + pad, bars.right + pad, bottom);
                if (imeBottom > 0) {
                    View focused = getCurrentFocus();
                    if (focused != null) {
                        scroll.post(() -> focused.requestRectangleOnScreen(
                            new Rect(0, 0, focused.getWidth(), focused.getHeight()), false));
                    }
                }
                return insets;
            });
        }
        name = findViewById(R.id.steam_name);
        password = findViewById(R.id.steam_password);
        code = findViewById(R.id.steam_code);
        go = findViewById(R.id.steam_go);
        problem = findViewById(R.id.steam_problem);
        TextWatcher typed = new TextWatcher() {
            @Override
            public void beforeTextChanged(CharSequence s, int start, int count, int after) {}

            @Override
            public void onTextChanged(CharSequence s, int start, int before, int count) {}

            @Override
            public void afterTextChanged(Editable s) {
                update();
            }
        };
        for (EditText field : new EditText[] {name, password, code}) {
            field.addTextChangedListener(typed);
            field.setOnFocusChangeListener((view, hasFocus) -> {
                if (hasFocus) {
                    scroll.post(() -> view.requestRectangleOnScreen(
                        new Rect(0, 0, view.getWidth(), view.getHeight()), false));
                }
            });
        }
        password.setOnEditorActionListener((view, actionId, event) -> done(actionId));
        code.setOnEditorActionListener((view, actionId, event) -> done(actionId));
        go.setOnClickListener(view -> go());
        findViewById(R.id.steam_use_qr).setOnClickListener(view -> showQrMode());
        findViewById(R.id.steam_copy_link).setOnClickListener(view -> copyLink());
        findViewById(R.id.steam_confirm_open).setOnClickListener(view -> openSteamApp());
        findViewById(R.id.steam_new_code).setOnClickListener(view -> newQr());
        findViewById(R.id.steam_back).setOnClickListener(view -> showPasswordMode());
        findViewById(R.id.steam_cancel).setOnClickListener(view -> cancel());

        // Approving sign-in in Steam's app leaves this one, whose network Android cuts otherwise.
        KeepRunning.need(this, KeepRunning.Need.NETWORK);
        update();
        final SteamDownload session = steam;
        new Thread(() -> {
            boolean signedIn = false;
            try {
                signedIn = signIn.run();
            } finally {
                if (signedIn && !over) {
                    runOnUiThread(() -> {
                        if (!ended(session)) {
                            session.close();
                        }
                    });
                } else {
                    // Closed only after signIn.run() exits, never from onDestroy() while native code is active.
                    session.close();
                }
            }
        }, "steam sign-in").start();
    }

    @Override
    protected void onResume() {
        super.onResume();
        KeepRunning.entered(this);
        if (handedOff) {
            finish();
        }
    }

    @Override
    protected void onPause() {
        super.onPause();
        KeepRunning.left(this);
    }

    @Override
    protected void onDestroy() {
        if (!over) {
            over = true;
            KeepRunning.need(this, KeepRunning.Need.NOTHING);
            if (signIn != null) {
                signIn.end();
            }
        }
        if (!handedOff) {
            cancelAutofill();
            forget();
        }
        super.onDestroy();
    }

    private void cancel() {
        setResult(RESULT_CANCELED);
        finish();
    }

    /**
     * Hands `session` to SetupActivity if this page is still active; returns true if ownership moved.
     */
    private boolean ended(SteamDownload session) {
        if (!over && !isFinishing() && !isDestroyed()) {
            over = true;
            handedOff = true;
            boolean saveCredentials = !qrMode && !typed(name).isEmpty() && password.getText().length() > 0;
            String account = session.accountName();
            SteamDownload.setPending(session, account);
            KeepRunning.need(this, KeepRunning.Need.NOTHING);
            if (KeepRunning.inBackground()) {
                KeepRunning.notifySteamSignedIn(this,
                    getString(R.string.steam_signed_in_title),
                    getString(R.string.steam_signed_in_text, account));
            }
            if (saveCredentials) {
                // Commit right before finish() without clearing fields, so Android saves the real values.
                commitAutofill();
            } else {
                cancelAutofill();
                forget();
            }
            setResult(RESULT_OK);
            finish();
            return true;
        }
        return false;
    }

    @Override
    public void qr(String shown) {
        Bitmap picture = shown != null ? picture(shown, dp(QR_DP)) : null;
        onPage(() -> {
            link = shown;
            qrMode = true;
            confirming = false;
            asking = false;
            ImageView image = findViewById(R.id.steam_qr);
            image.setImageBitmap(picture);
            image.setVisibility(picture != null ? View.VISIBLE : View.INVISIBLE);
            findViewById(R.id.steam_qr_waiting).setVisibility(View.GONE);
            findViewById(R.id.steam_new_code).setVisibility(shown == null ? View.VISIBLE : View.GONE);
            if (shown == null) {
                qrScanned = false;
            }
            if (!qrScanned) {
                setQrHint(R.string.steam_qr_hint, R.color.muted);
            }
        });
    }

    @Override
    public void passwordForm() {
        onPage(() -> {
            qrMode = false;
            qrScanned = false;
            confirming = false;
            asking = false;
            link = null;
        });
    }

    @Override
    public void qrScanned() {
        onPage(() -> {
            qrScanned = true;
            setQrHint(R.string.steam_qr_scanned, R.color.good);
        });
    }

    private void setQrHint(int text, int color) {
        TextView hint = findViewById(R.id.steam_qr_hint);
        hint.setText(text);
        hint.setTextColor(getColor(color));
    }

    @Override
    public void confirm(int guard) {
        String hint = steam.guardHint();
        onPage(() -> {
            confirming = true;
            asking = false;
            link = null;
            problem.setVisibility(View.GONE);
            String text = getString(how(guard));
            boolean isMail = (guard & (SteamDownload.GUARD_MAIL | SteamDownload.GUARD_MAIL_APPROVAL)) != 0;
            if (isMail && !hint.isEmpty()) {
                text += " (" + hint + ")";
            }
            ((TextView) findViewById(R.id.steam_confirm_how)).setText(text);
            boolean wantsCode = (guard & SteamDownload.GUARD_CODE) != 0;
            boolean usesApp = (guard & SteamDownload.GUARD_APPROVAL) != 0
                || (wantsCode && (guard & SteamDownload.GUARD_MAIL) == 0);
            findViewById(R.id.steam_confirm_open).setVisibility(usesApp ? View.VISIBLE : View.GONE);
            code.setText("");
            code.setVisibility(wantsCode ? View.VISIBLE : View.GONE);
            if (wantsCode) {
                code.requestFocus();
            }
        });
    }

    /**
     * What the player does for a sign-in with the GUARD_ bits `guard`.
     */
    static int how(int guard) {
        boolean app = (guard & SteamDownload.GUARD_APPROVAL) != 0;
        if ((guard & SteamDownload.GUARD_CODE) == 0) {
            return app ? R.string.steam_confirm_app : R.string.steam_confirm_other;
        }
        if ((guard & SteamDownload.GUARD_MAIL) != 0) {
            return R.string.steam_confirm_mail;
        }
        return app ? R.string.steam_confirm_app_or_code : R.string.steam_confirm_code;
    }

    @Override
    public void problem(SteamDownload.Problem met) {
        if (steam != null) {
            Log.w(TAG, "signing in to Steam", steam.why());
        }
        onPage(() -> {
            asking = false;
            if (!confirming && met == SteamDownload.Problem.PASSWORD) {
                password.setText("");
            }
            if (met.text != 0) {
                say(met.text);
            }
        });
    }

    private void say(int text) {
        problem.setText(text);
        problem.setVisibility(View.VISIBLE);
    }

    private void onPage(Runnable change) {
        runOnUiThread(() -> {
            if (!over && !isFinishing() && !isDestroyed()) {
                change.run();
                update();
            }
        });
    }

    private void update() {
        show(R.id.steam_password_panel, !qrMode && !confirming);
        show(R.id.steam_qr_panel, qrMode && !confirming);
        show(R.id.steam_confirm, confirming);
        show(R.id.steam_use_qr, !qrMode && !confirming);
        show(R.id.steam_back, qrMode || confirming);
        go.setText(confirming ? R.string.steam_code_send : R.string.steam_sign_in);
        go.setVisibility(qrMode || (confirming && code.getVisibility() != View.VISIBLE) ? View.GONE : View.VISIBLE);
        go.setEnabled(!asking && (confirming ? !typed(code).isEmpty()
            : !typed(name).isEmpty() && password.getText().length() > 0));
        findViewById(R.id.steam_copy_link).setEnabled(link != null);
    }

    private void show(int view, boolean shown) {
        findViewById(view).setVisibility(shown ? View.VISIBLE : View.GONE);
    }

    private static String typed(EditText field) {
        return field.getText().toString().trim();
    }

    private boolean done(int actionId) {
        if (actionId != EditorInfo.IME_ACTION_DONE) {
            return false;
        }
        if (go.isEnabled()) {
            go();
        }
        return true;
    }

    private void go() {
        problem.setVisibility(View.GONE);
        asking = true;
        if (confirming) {
            signIn.code(typed(code));
            code.setText("");
        } else {
            signIn.password(typed(name).getBytes(StandardCharsets.UTF_8), utf8(password.getText()));
            // Keep the password in the field until Steam accepts it so AutofillManager.commit() sees the real value.
        }
        update();
    }

    private void waitingForQr() {
        qrScanned = false;
        problem.setVisibility(View.GONE);
        link = null;
        findViewById(R.id.steam_qr).setVisibility(View.INVISIBLE);
        findViewById(R.id.steam_new_code).setVisibility(View.GONE);
        findViewById(R.id.steam_qr_waiting).setVisibility(View.VISIBLE);
        setQrHint(R.string.steam_qr_hint, R.color.muted);
    }

    private void showQrMode() {
        qrMode = true;
        confirming = false;
        waitingForQr();
        update();
        signIn.newQr();
    }

    private void showPasswordMode() {
        qrMode = false;
        qrScanned = false;
        confirming = false;
        asking = false;
        link = null;
        problem.setVisibility(View.GONE);
        update();
        signIn.cancelQr();
    }

    private void newQr() {
        waitingForQr();
        update();
        signIn.newQr();
    }

    private void copyLink() {
        if (link == null) {
            return;
        }
        ClipboardManager clipboard = getSystemService(ClipboardManager.class);
        if (clipboard != null) {
            clipboard.setPrimaryClip(ClipData.newPlainText("Steam QR", link));
            Toast.makeText(this, R.string.steam_link_copied, Toast.LENGTH_SHORT).show();
        }
    }

    /**
     * Tells Android Autofill the credentials were accepted before the form is hidden or cleared.
     */
    private void commitAutofill() {
        if (autofillCommitted || typed(name).isEmpty() || password.getText().length() == 0) {
            return;
        }
        autofillCommitted = true;
        AutofillManager autofill = getSystemService(AutofillManager.class);
        if (autofill != null && autofill.isEnabled()) {
            autofill.commit();
        }
    }

    /**
     * Cancels the Autofill session so abandoned sign-ins are never offered for saving.
     */
    private void cancelAutofill() {
        if (autofillCommitted) {
            return;
        }
        AutofillManager autofill = getSystemService(AutofillManager.class);
        if (autofill != null && autofill.isEnabled()) {
            autofill.cancel();
        }
    }

    /**
     * Opens Steam's app normally (no s.team/q link) so the player can approve the prompt or read the Guard code.
     */
    private void openSteamApp() {
        Intent launch = getPackageManager().getLaunchIntentForPackage(STEAM_APP);
        if (launch == null) {
            say(R.string.steam_no_app);
            return;
        }
        try {
            startActivity(launch);
        } catch (ActivityNotFoundException none) {
            say(R.string.steam_no_app);
        }
    }

    /**
     * `text` as UTF-8, with no copy of it left behind.
     */
    static byte[] utf8(CharSequence text) {
        CharBuffer chars = CharBuffer.allocate(text.length());
        for (int i = 0; i < text.length(); i++) {
            chars.put(i, text.charAt(i));
        }
        ByteBuffer encoded = StandardCharsets.UTF_8.encode(chars);
        byte[] bytes = new byte[encoded.remaining()];
        encoded.get(bytes);
        Arrays.fill(encoded.array(), (byte) 0);
        Arrays.fill(chars.array(), '\0');
        return bytes;
    }

    private void forget() {
        for (EditText field : new EditText[] {name, password, code}) {
            if (field != null) {
                field.setText("");
            }
        }
    }

    /**
     * `text` as a QR code of `size` pixels, black on white with its quiet edge; null when it is too long for one.
     */
    private static Bitmap picture(String text, int size) {
        BitMatrix code;
        try {
            code = new QRCodeWriter().encode(text, BarcodeFormat.QR_CODE, size, size, Map.of(EncodeHintType.MARGIN, 4));
        } catch (WriterException e) {
            return null;
        }
        int width = code.getWidth();
        int[] pixels = new int[width * code.getHeight()];
        for (int i = 0; i < pixels.length; i++) {
            pixels[i] = code.get(i % width, i / width) ? Color.BLACK : Color.WHITE;
        }
        return Bitmap.createBitmap(pixels, width, code.getHeight(), Bitmap.Config.ARGB_8888);
    }

    private int dp(int units) {
        return Math.round(units * getResources().getDisplayMetrics().density);
    }
}

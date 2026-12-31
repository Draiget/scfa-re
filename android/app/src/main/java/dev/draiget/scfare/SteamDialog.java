package dev.draiget.scfare;

import android.app.Activity;
import android.app.Dialog;
import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.net.Uri;
import android.text.Editable;
import android.text.TextWatcher;
import android.util.Log;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.view.inputmethod.EditorInfo;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.TextView;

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
import java.util.function.Consumer;

/**
 * The setup page's sign-in to Steam (SteamSignIn): a QR code for Steam's app, on another phone or on this one by its
 * link, beside the account's name and password. What is typed goes to Steam alone and into nothing Android keeps: no
 * saved state, no autofill, no keyboard's memory, no screenshot.
 */
final class SteamDialog implements SteamSignIn.Page {
    private static final String TAG = "scfa";
    private static final String STEAM_APP = "com.valvesoftware.android.steam.community";
    private static final int QR_DP = 132;

    private final Activity activity;
    private final Dialog dialog;
    private final SteamDownload steam;
    private final SteamSignIn signIn;
    private final Consumer<SteamDownload> approved;
    private final EditText name;
    private final EditText password;
    private final EditText code;
    private final Button go;
    private final TextView problem;
    private String link;
    private boolean confirming;
    private boolean over; // closed, or its download is handed on
    private boolean asking; // Steam has the password or a code and hasn't answered yet

    /**
     * `approved` gets the download with its sign-in, on the page's thread, and closes it.
     */
    SteamDialog(Activity activity, Consumer<SteamDownload> approved) {
        this.activity = activity;
        this.approved = approved;
        steam = new SteamDownload();
        signIn = new SteamSignIn(steam, this);
        dialog = new Dialog(activity, R.style.Setup_Dialog);
        dialog.setContentView(R.layout.dialog_steam);
        dialog.setCanceledOnTouchOutside(false);
        Window window = dialog.getWindow();
        if (window != null) {
            int width = Math.min(activity.getResources().getDisplayMetrics().widthPixels - dp(24), dp(740));
            window.setLayout(width, ViewGroup.LayoutParams.WRAP_CONTENT);
            window.addFlags(WindowManager.LayoutParams.FLAG_SECURE);
        }
        name = dialog.findViewById(R.id.steam_name);
        password = dialog.findViewById(R.id.steam_password);
        code = dialog.findViewById(R.id.steam_code);
        go = dialog.findViewById(R.id.steam_go);
        problem = dialog.findViewById(R.id.steam_problem);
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
        }
        password.setOnEditorActionListener((view, actionId, event) -> done(actionId));
        code.setOnEditorActionListener((view, actionId, event) -> done(actionId));
        go.setOnClickListener(view -> go());
        dialog.findViewById(R.id.steam_open).setOnClickListener(view -> openSteam());
        dialog.findViewById(R.id.steam_new_code).setOnClickListener(view -> newQr());
        dialog.findViewById(R.id.steam_back).setOnClickListener(view -> newQr());
        dialog.findViewById(R.id.steam_cancel).setOnClickListener(view -> close());
        dialog.setOnDismissListener(shown -> close());
    }

    void show() {
        // Approving it in Steam's app leaves this one, whose network Android cuts then.
        KeepRunning.need(activity, KeepRunning.Need.NETWORK);
        update();
        dialog.show();
        new Thread(() -> {
            boolean signedIn = signIn.run();
            activity.runOnUiThread(() -> ended(signedIn));
        }, "steam sign-in").start();
    }

    /**
     * Ends the sign-in, unless it is over already.
     */
    void close() {
        if (!over) {
            over = true;
            KeepRunning.need(activity, KeepRunning.Need.NOTHING);
            signIn.end();
        }
        forget();
        dialog.dismiss();
    }

    private void ended(boolean signedIn) {
        if (signedIn && !over) {
            over = true;
            close();
            approved.accept(steam);
        } else { // closed in the moment that Steam approved it, too: the player wanted no more of it
            steam.close();
        }
    }

    @Override
    public void qr(String shown) {
        Bitmap picture = shown != null ? picture(shown, dp(QR_DP)) : null;
        onPage(() -> {
            link = shown;
            confirming = false;
            asking = false;
            ImageView image = dialog.findViewById(R.id.steam_qr);
            image.setImageBitmap(picture);
            image.setVisibility(picture != null ? View.VISIBLE : View.INVISIBLE);
            dialog.findViewById(R.id.steam_qr_waiting).setVisibility(View.GONE);
            dialog.findViewById(R.id.steam_new_code).setVisibility(shown == null ? View.VISIBLE : View.GONE);
        });
    }

    @Override
    public void confirm(int guard) {
        onPage(() -> {
            confirming = true;
            asking = false;
            link = null;
            problem.setVisibility(View.GONE);
            ((TextView) dialog.findViewById(R.id.steam_confirm_how)).setText(how(guard));
            boolean wantsCode = (guard & SteamDownload.GUARD_CODE) != 0;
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
        Log.w(TAG, "signing in to Steam", steam.why());
        onPage(() -> {
            asking = false;
            if (met.text != 0) {
                say(met.text);
            }
        });
    }

    private void say(int text) {
        problem.setText(text);
        problem.setVisibility(View.VISIBLE);
    }

    /**
     * Runs `change` on the page's thread unless the sign-in is over.
     */
    private void onPage(Runnable change) {
        activity.runOnUiThread(() -> {
            if (!over) {
                change.run();
                update();
            }
        });
    }

    private void update() {
        show(R.id.steam_choose, !confirming);
        show(R.id.steam_confirm, confirming);
        show(R.id.steam_back, confirming);
        go.setText(confirming ? R.string.steam_code_send : R.string.steam_sign_in);
        go.setVisibility(confirming && code.getVisibility() != View.VISIBLE ? View.GONE : View.VISIBLE);
        go.setEnabled(!asking && (confirming ? !typed(code).isEmpty()
            : !typed(name).isEmpty() && password.getText().length() > 0));
        dialog.findViewById(R.id.steam_open).setEnabled(link != null);
    }

    private void show(int view, boolean shown) {
        dialog.findViewById(view).setVisibility(shown ? View.VISIBLE : View.GONE);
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
            password.setText("");
        }
        update();
    }

    private void newQr() {
        problem.setVisibility(View.GONE);
        dialog.findViewById(R.id.steam_new_code).setVisibility(View.GONE);
        dialog.findViewById(R.id.steam_qr_waiting).setVisibility(View.VISIBLE);
        signIn.newQr();
    }

    /**
     * The QR code's link in Steam's app on this phone, or in what else opens it: Steam's page leads on from there.
     */
    private void openSteam() {
        if (link == null) {
            return;
        }
        Intent view = new Intent(Intent.ACTION_VIEW, Uri.parse(link)).addCategory(Intent.CATEGORY_BROWSABLE);
        try {
            activity.startActivity(new Intent(view).setPackage(STEAM_APP));
        } catch (ActivityNotFoundException e) {
            try {
                activity.startActivity(view);
            } catch (ActivityNotFoundException none) {
                say(R.string.steam_no_app);
            }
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
            field.setText("");
        }
    }

    /**
     * `text` as a QR code of `size` pixels, black on white with its quiet edge; null when it is too long for one.
     */
    private static Bitmap picture(String text, int size) {
        BitMatrix code;
        try {
            code = new QRCodeWriter().encode(text, BarcodeFormat.QR_CODE, size, size, Map.of(EncodeHintType.MARGIN, 2));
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
        return Math.round(units * activity.getResources().getDisplayMetrics().density);
    }
}

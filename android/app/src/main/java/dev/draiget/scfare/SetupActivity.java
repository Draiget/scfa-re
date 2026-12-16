package dev.draiget.scfare;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.graphics.Insets;
import android.net.Uri;
import android.os.Bundle;
import android.os.SystemClock;
import android.text.format.Formatter;
import android.view.View;
import android.view.WindowInsets;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.ProgressBar;
import android.widget.TextView;

import java.io.IOException;
import java.util.concurrent.atomic.AtomicBoolean;

/**
 * The app's first page. On the first start it asks for the game files: Forged Alliance's, copied onto the phone from
 * its folder or unpacked from a zip, rar or 7z of it, and FAF's game files, downloaded from FAF (GameFiles, FafFiles).
 * Every start after that goes on into the game at once.
 */
public class SetupActivity extends Activity {
    /** The pickers' answers: Forged Alliance's folder, or an archive of it. */
    private static final int CHOSE_FOLDER = 0;
    private static final int CHOSE_ARCHIVE = 1;

    private final AtomicBoolean cancelled = new AtomicBoolean();
    private boolean busy;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        if (ready()) {
            play();
            return;
        }
        setContentView(R.layout.setup);
        clearOfSystemBars();
        button(GameFiles.Kind.FA).setOnClickListener(
            view -> startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), CHOSE_FOLDER));
        // Any file: phones name archives' types in many ways, and libscfa_import says what it can't read.
        findViewById(R.id.fa_archive).setOnClickListener(view -> startActivityForResult(
            new Intent(Intent.ACTION_OPEN_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE).setType("*/*"), CHOSE_ARCHIVE));
        button(GameFiles.Kind.FAF).setOnClickListener(view -> download());
        for (GameFiles.Kind kind : GameFiles.Kind.values()) {
            boolean ready = GameFiles.ready(this, kind);
            say(kind, getText(ready ? R.string.ready : hint(kind)), ready ? R.color.good : R.color.muted);
        }
        findViewById(R.id.play).setOnClickListener(view -> {
            view.setEnabled(false); // once: a second tap would start the game again
            play();
        });
        update();
    }

    /**
     * Android draws the page under the status bar, the navigation bar and a cut-out: the bar's colour runs under them,
     * as the launcher's bar fills the top of the screen, and the bar's and the page's contents keep clear of them.
     */
    private void clearOfSystemBars() {
        View bar = findViewById(R.id.bar);
        View page = findViewById(R.id.page);
        findViewById(android.R.id.content).setOnApplyWindowInsetsListener((view, insets) -> {
            Insets clear = insets.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
            bar.setPadding(clear.left, clear.top, clear.right, 0);
            page.setPadding(clear.left, 0, clear.right, clear.bottom);
            return WindowInsets.CONSUMED;
        });
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        Uri chosen = data != null ? data.getData() : null;
        // A second picker opened by a quick second tap answers while the first one's copy runs.
        if (busy || resultCode != RESULT_OK || chosen == null) {
            return;
        }
        if (requestCode == CHOSE_ARCHIVE) {
            run(GameFiles.Kind.FA, R.string.unpacking, R.string.unpack_failed,
                progress -> GameFiles.unpack(this, chosen, progress, cancelled));
        } else {
            run(GameFiles.Kind.FA, R.string.copying, R.string.copy_failed,
                progress -> GameFiles.copy(this, chosen, progress, cancelled));
        }
    }

    /** FAF's newest game files, from FAF's servers. */
    private void download() {
        String version;
        try {
            version = getPackageManager().getPackageInfo(getPackageName(), 0).versionName;
        } catch (PackageManager.NameNotFoundException e) {
            throw new IllegalStateException(e);
        }
        FafFiles faf = new FafFiles(version);
        run(GameFiles.Kind.FAF, R.string.downloading, R.string.download_failed, progress -> {
            try {
                return faf.download(this, faf.newest(), progress, cancelled);
            } catch (IOException e) {
                return GameFiles.Result.failed(String.valueOf(e.getMessage()));
            }
        });
    }

    private interface Job {
        GameFiles.Result run(GameFiles.Progress progress);
    }

    /** Runs `job` on a thread of its own, its progress in `kind`'s row; `failed` says why it failed. */
    private void run(GameFiles.Kind kind, int working, int failed, Job job) {
        ProgressBar bar = progress(kind);
        TextView status = status(kind);
        busy = true;
        cancelled.set(false);
        bar.setIndeterminate(true); // until the job knows how much there is
        bar.setVisibility(ProgressBar.VISIBLE);
        say(kind, getString(working, 0), R.color.muted);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        KeepRunning.need(this, KeepRunning.Need.WORK);
        update();

        new Thread(() -> {
            long[] shown = {0};
            GameFiles.Result result = job.run((bytes, total) -> {
                long now = SystemClock.uptimeMillis();
                if (total > 0 && (now - shown[0] >= 200 || bytes == total)) {
                    shown[0] = now;
                    int permille = (int) Math.min(1000, bytes * 1000 / total);
                    runOnUiThread(() -> {
                        bar.setIndeterminate(false);
                        bar.setProgress(permille);
                        status.setText(getString(working, permille / 10));
                    });
                }
            });
            runOnUiThread(() -> done(kind, failed, result));
        }, "setup " + kind).start();
    }

    private void done(GameFiles.Kind kind, int failed, GameFiles.Result result) {
        busy = false;
        getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        KeepRunning.need(this, KeepRunning.Need.NOTHING);
        if (isDestroyed()) {
            return;
        }
        progress(kind).setVisibility(ProgressBar.INVISIBLE);
        switch (result.status) {
            case OK -> say(kind, getText(R.string.ready), R.color.good);
            case NOT_GAME_FOLDER -> say(kind, getText(R.string.not_fa), R.color.bad);
            case ENCRYPTED -> say(kind, getText(R.string.encrypted), R.color.bad);
            case NO_ROOM -> say(kind, getString(R.string.no_room, Formatter.formatShortFileSize(this, result.bytes)),
                R.color.bad);
            case FAILED -> say(kind, getString(failed, result.reason), R.color.bad);
            case CANCELLED -> say(kind, getText(hint(kind)), R.color.muted);
        }
        update();
    }

    /** `kind`'s row says `text`, in the launcher's colour for how it stands (ready, a problem, or neither). */
    private void say(GameFiles.Kind kind, CharSequence text, int color) {
        TextView status = status(kind);
        status.setText(text);
        status.setTextColor(getColor(color));
    }

    @Override
    protected void onResume() {
        super.onResume();
        KeepRunning.entered(this);
    }

    @Override
    protected void onPause() {
        super.onPause();
        KeepRunning.left(this);
    }

    @Override
    protected void onDestroy() {
        // A copy or download that was stopped goes on from where it was the next time.
        cancelled.set(true);
        super.onDestroy();
    }

    private void update() {
        for (GameFiles.Kind kind : GameFiles.Kind.values()) {
            button(kind).setEnabled(!busy);
        }
        findViewById(R.id.fa_archive).setEnabled(!busy);
        findViewById(R.id.play).setEnabled(!busy && ready());
    }

    /** Both kinds of game files are on the phone. */
    private boolean ready() {
        return GameFiles.ready(this, GameFiles.Kind.FA) && GameFiles.ready(this, GameFiles.Kind.FAF);
    }

    /** Into the game: the engine's own files in place first, then the game's activity in this task. */
    private void play() {
        new Thread(() -> {
            try {
                GameFiles.prepareEngine(this);
            } catch (IOException | PackageManager.NameNotFoundException e) {
                throw new IllegalStateException("the engine's files couldn't be put in place", e);
            }
            runOnUiThread(() -> {
                startActivity(new Intent(this, GameActivity.class));
                finish();
            });
        }, "engine files").start();
    }

    private int hint(GameFiles.Kind kind) {
        return kind == GameFiles.Kind.FA ? R.string.fa_hint : R.string.faf_hint;
    }

    private Button button(GameFiles.Kind kind) {
        return findViewById(kind == GameFiles.Kind.FA ? R.id.fa_choose : R.id.faf_download);
    }

    private TextView status(GameFiles.Kind kind) {
        return findViewById(kind == GameFiles.Kind.FA ? R.id.fa_status : R.id.faf_status);
    }

    private ProgressBar progress(GameFiles.Kind kind) {
        return findViewById(kind == GameFiles.Kind.FA ? R.id.fa_progress : R.id.faf_progress);
    }
}

package dev.draiget.scfare;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Bundle;
import android.os.SystemClock;
import android.text.format.Formatter;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.ProgressBar;
import android.widget.TextView;

import java.io.IOException;
import java.util.concurrent.atomic.AtomicBoolean;

/**
 * The app's first page. On the first start it asks for the game files: Forged Alliance's folder, copied onto the
 * phone, and FAF's game files, downloaded from FAF (GameFiles, FafFiles). Every start after that goes on into the game
 * at once.
 */
public class SetupActivity extends Activity {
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
        button(GameFiles.Kind.FA).setOnClickListener(
            view -> startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), 0));
        button(GameFiles.Kind.FAF).setOnClickListener(view -> download());
        for (GameFiles.Kind kind : GameFiles.Kind.values()) {
            status(kind).setText(GameFiles.ready(this, kind) ? R.string.ready : hint(kind));
        }
        findViewById(R.id.play).setOnClickListener(view -> {
            view.setEnabled(false); // once: a second tap would start the game again
            play();
        });
        update();
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        Uri tree = data != null ? data.getData() : null;
        // A second picker opened by a quick second tap answers while the first one's copy runs.
        if (busy || resultCode != RESULT_OK || tree == null) {
            return;
        }
        run(GameFiles.Kind.FA, R.string.copying, progress -> GameFiles.copy(this, tree, progress, cancelled));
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
        run(GameFiles.Kind.FAF, R.string.downloading, progress -> {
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

    /** Runs `job` on a thread of its own, its progress in `kind`'s row. */
    private void run(GameFiles.Kind kind, int working, Job job) {
        ProgressBar bar = progress(kind);
        TextView status = status(kind);
        busy = true;
        cancelled.set(false);
        bar.setIndeterminate(true); // until the job knows how much there is
        bar.setVisibility(ProgressBar.VISIBLE);
        status.setText(getString(working, 0));
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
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
            runOnUiThread(() -> done(kind, result));
        }, "setup " + kind).start();
    }

    private void done(GameFiles.Kind kind, GameFiles.Result result) {
        busy = false;
        getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (isDestroyed()) {
            return;
        }
        progress(kind).setVisibility(ProgressBar.INVISIBLE);
        TextView status = status(kind);
        switch (result.status) {
            case OK -> status.setText(R.string.ready);
            case NOT_GAME_FOLDER -> status.setText(R.string.not_fa);
            case NO_ROOM -> status.setText(getString(R.string.no_room,
                Formatter.formatShortFileSize(this, result.bytes)));
            case FAILED -> status.setText(getString(
                kind == GameFiles.Kind.FA ? R.string.copy_failed : R.string.download_failed, result.reason));
            case CANCELLED -> status.setText(hint(kind));
        }
        update();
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

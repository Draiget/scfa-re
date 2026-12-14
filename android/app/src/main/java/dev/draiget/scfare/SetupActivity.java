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
 * The app's first page. On the first start it asks for the game files: Forged Alliance's folder and FAF's data folder,
 * each copied onto the phone (GameFiles). Every start after that goes on into the game at once.
 */
public class SetupActivity extends Activity {
    private final AtomicBoolean cancelled = new AtomicBoolean();
    private boolean copying;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        if (GameFiles.ready(this, GameFiles.Kind.FA) && GameFiles.ready(this, GameFiles.Kind.FAF)) {
            play();
            return;
        }
        setContentView(R.layout.setup);
        for (GameFiles.Kind kind : GameFiles.Kind.values()) {
            button(kind).setOnClickListener(view -> startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), kind.ordinal()));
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
        if (copying || resultCode != RESULT_OK || tree == null || requestCode >= GameFiles.Kind.values().length) {
            return;
        }
        GameFiles.Kind kind = GameFiles.Kind.values()[requestCode];
        ProgressBar bar = progress(kind);
        TextView status = status(kind);
        copying = true;
        cancelled.set(false);
        bar.setProgress(0);
        bar.setVisibility(ProgressBar.VISIBLE);
        status.setText(getString(R.string.copying, 0));
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        update();

        new Thread(() -> {
            long[] shown = {0};
            GameFiles.Result result = GameFiles.copy(this, tree, kind, (bytes, total) -> {
                long now = SystemClock.uptimeMillis();
                if (now - shown[0] >= 200 || bytes == total) {
                    shown[0] = now;
                    int permille = total > 0 ? (int) (bytes * 1000 / total) : 1000;
                    runOnUiThread(() -> {
                        bar.setProgress(permille);
                        status.setText(getString(R.string.copying, permille / 10));
                    });
                }
            }, cancelled);
            runOnUiThread(() -> done(kind, result));
        }, "copy " + kind).start();
    }

    private void done(GameFiles.Kind kind, GameFiles.Result result) {
        copying = false;
        getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (isDestroyed()) {
            return;
        }
        progress(kind).setVisibility(ProgressBar.INVISIBLE);
        TextView status = status(kind);
        switch (result.status) {
            case OK -> status.setText(R.string.ready);
            case NOT_GAME_FOLDER -> status.setText(kind == GameFiles.Kind.FA ? R.string.not_fa : R.string.not_faf);
            case NO_ROOM -> status.setText(getString(R.string.no_room, Formatter.formatShortFileSize(this, result.bytes)));
            case FAILED -> status.setText(getString(R.string.copy_failed, result.reason));
            case CANCELLED -> status.setText(hint(kind));
        }
        update();
    }

    @Override
    protected void onDestroy() {
        // A copy that was stopped goes on from where it was when its folder is chosen again.
        cancelled.set(true);
        super.onDestroy();
    }

    private void update() {
        for (GameFiles.Kind kind : GameFiles.Kind.values()) {
            button(kind).setEnabled(!copying);
        }
        findViewById(R.id.play).setEnabled(!copying && GameFiles.ready(this, GameFiles.Kind.FA) && GameFiles.ready(this, GameFiles.Kind.FAF));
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
        return findViewById(kind == GameFiles.Kind.FA ? R.id.fa_choose : R.id.faf_choose);
    }

    private TextView status(GameFiles.Kind kind) {
        return findViewById(kind == GameFiles.Kind.FA ? R.id.fa_status : R.id.faf_status);
    }

    private ProgressBar progress(GameFiles.Kind kind) {
        return findViewById(kind == GameFiles.Kind.FA ? R.id.fa_progress : R.id.faf_progress);
    }
}

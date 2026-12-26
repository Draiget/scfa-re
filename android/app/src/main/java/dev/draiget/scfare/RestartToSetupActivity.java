package dev.draiget.scfare;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.os.Process;

import java.io.File;

/**
 * Trampoline activity running in a separate {@code :restart} process so the game process can exit completely (closing
 * all open .scd/.nx2 handles and native state) before {@link SetupActivity} opens in {@code ACTION_GAME_FILES} mode.
 */
public class RestartToSetupActivity extends Activity {
    static final String EXTRA_OLD_PID = "old_pid";

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        int oldPid = getIntent().getIntExtra(EXTRA_OLD_PID, -1);
        new Thread(() -> {
            if (oldPid > 0 && oldPid != Process.myPid()) {
                File proc = new File("/proc/" + oldPid);
                for (int waited = 0; waited < 1000 && proc.exists(); waited += 25) {
                    try {
                        Thread.sleep(25);
                    } catch (InterruptedException ignored) {
                        Thread.currentThread().interrupt();
                        break;
                    }
                }
                if (proc.exists()) {
                    Process.killProcess(oldPid);
                    try {
                        Thread.sleep(50);
                    } catch (InterruptedException ignored) {
                        Thread.currentThread().interrupt();
                    }
                }
            }
            runOnUiThread(() -> {
                if (isFinishing() || isDestroyed()) {
                    return;
                }
                startActivity(new Intent(SetupActivity.ACTION_GAME_FILES, null, this, SetupActivity.class)
                    .addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TASK
                        | Intent.FLAG_ACTIVITY_NO_ANIMATION));
                finish();
                overridePendingTransition(0, 0);
            });
        }, "restart to setup").start();
    }
}

package dev.draiget.scfare;

import android.Manifest;
import android.app.Activity;
import android.content.Context;
import android.content.pm.PackageManager;
import android.os.Build;

/**
 * The player's leave to reach other devices on the local network, which Android asks for since 17: a computer's share
 * (PcShare) and games with players on the same network need it. The internet works without.
 */
final class LocalNetwork {
    private static final String SETTINGS = "local_network";
    private static final String ASKED = "asked";

    private LocalNetwork() {
    }

    /** Whether the app may reach the local network. Before Android 17 every app may. */
    static boolean allowed(Context context) {
        return Build.VERSION.SDK_INT < Build.VERSION_CODES.CINNAMON_BUN
            || context.checkSelfPermission(Manifest.permission.ACCESS_LOCAL_NETWORK) == PackageManager.PERMISSION_GRANTED;
    }

    /** Whether the player was asked before, whatever the answer was: the way into the game asks only once. */
    static boolean asked(Context context) {
        return context.getSharedPreferences(SETTINGS, Context.MODE_PRIVATE).getBoolean(ASKED, false);
    }

    /** Has Android ask. The answer comes to the activity's onRequestPermissionsResult, at once when it asks no more. */
    static void ask(Activity activity, int requestCode) {
        activity.getSharedPreferences(SETTINGS, Context.MODE_PRIVATE).edit().putBoolean(ASKED, true).apply();
        activity.requestPermissions(new String[] {Manifest.permission.ACCESS_LOCAL_NETWORK}, requestCode);
    }
}

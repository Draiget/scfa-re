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
    private static final String ANSWERED = "answered";

    private LocalNetwork() {
    }

    /** Whether the app may reach the local network. Before Android 17 every app may. */
    static boolean allowed(Context context) {
        return Build.VERSION.SDK_INT < Build.VERSION_CODES.CINNAMON_BUN
            || context.checkSelfPermission(Manifest.permission.ACCESS_LOCAL_NETWORK) == PackageManager.PERMISSION_GRANTED;
    }

    /** Whether the player has answered before, whatever the answer was: the way into the game asks only until then. */
    static boolean answered(Context context) {
        return context.getSharedPreferences(SETTINGS, Context.MODE_PRIVATE).getBoolean(ANSWERED, false);
    }

    /** Has Android ask. The answer comes to the activity's onRequestPermissionsResult, at once when it asks no more. */
    static void ask(Activity activity, int requestCode) {
        activity.requestPermissions(new String[] {Manifest.permission.ACCESS_LOCAL_NETWORK}, requestCode);
    }

    /** Remembers that the player answered. Android gives no results when the question went away without an answer. */
    static void remember(Context context, int[] results) {
        if (results.length > 0) {
            context.getSharedPreferences(SETTINGS, Context.MODE_PRIVATE).edit().putBoolean(ANSWERED, true).apply();
        }
    }
}

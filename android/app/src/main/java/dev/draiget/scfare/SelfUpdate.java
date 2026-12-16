package dev.draiget.scfare;

import android.app.PendingIntent;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.content.pm.PackageInstaller;
import android.content.pm.PackageManager;
import android.content.pm.Signature;
import android.content.pm.SigningInfo;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import android.widget.Toast;

import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.concurrent.atomic.AtomicBoolean;

/**
 * The engine's updates (src/moho/app/LauncherUpdates.cpp): the engine downloads a release's APK, checks it against the
 * release's signed release.json and hands it here, where a computer would start the release's setup. The APK goes to
 * the system's installer in a session: the system asks the player to confirm it (the first time also to let this app
 * install apps), puts it in place and ends the app. The player starts it again, and GameFiles puts the new engine's
 * files in place, as after any update.
 */
final class SelfUpdate {
    private static final String TAG = "scfa";
    /** An APK on its way into a session: a second tap meanwhile would only bring a second dialog. */
    private static final AtomicBoolean handing = new AtomicBoolean();

    private SelfUpdate() {
    }

    /**
     * Checks that the APK at `path` is this app signed with its key, then writes it into a session of the system's
     * installer on a thread of its own: null when it took the APK (or the tap before still hands it over), else why not.
     * What the installer answers later shows as a toast (Result).
     */
    static String install(Context context, String path) {
        if (!handing.compareAndSet(false, true)) {
            return null; // the tap before is on its way with it
        }
        Context app = context.getApplicationContext();
        File apk = new File(path);
        String why = check(app, apk);
        if (why != null) {
            handing.set(false);
            return why;
        }
        new Thread(() -> {
            try {
                commit(app, apk);
            } catch (IOException | RuntimeException e) {
                Log.w(TAG, "updates: " + apk + " didn't reach the system's installer", e);
                toast(app, String.valueOf(e.getMessage()));
            } finally {
                handing.set(false);
            }
        }, "update").start();
        return null;
    }

    /** Why the APK at `apk` can't update this app, or null: it has to be this app, signed as this app is. */
    @SuppressWarnings("deprecation") // GET_SIGNATURES: Android 13 reads an APK file's certificates for it alone
    private static String check(Context context, File apk) {
        PackageManager packages = context.getPackageManager();
        PackageInfo update = packages.getPackageArchiveInfo(apk.getPath(), PackageManager.PackageInfoFlags.of(
            PackageManager.GET_SIGNING_CERTIFICATES | PackageManager.GET_SIGNATURES));
        if (update == null) {
            return "the system can't read the downloaded app " + apk;
        }
        if (!context.getPackageName().equals(update.packageName)) {
            return "the download is another app, " + update.packageName;
        }
        if (!signedAsInstalled(packages, context.getPackageName(), update.signingInfo)) {
            return "the download is signed with another key than this app, so the system's installer would refuse it";
        }
        return null;
    }

    /**
     * Whether `update` is signed as the system's installer wants an update of the installed app `name`: with its key, or
     * with a key whose rotation proof holds it. An app with several signers can't rotate them: each has to be the
     * installed app's.
     */
    private static boolean signedAsInstalled(PackageManager packages, String name, SigningInfo update) {
        if (update == null) {
            return false;
        }
        if (update.hasMultipleSigners()) {
            for (Signature key : update.getApkContentsSigners()) {
                if (!packages.hasSigningCertificate(name, key.toByteArray(), PackageManager.CERT_INPUT_RAW_X509)) {
                    return false;
                }
            }
            return true;
        }
        for (Signature key : update.getSigningCertificateHistory()) {
            if (packages.hasSigningCertificate(name, key.toByteArray(), PackageManager.CERT_INPUT_RAW_X509)) {
                return true;
            }
        }
        return false;
    }

    /** Writes the APK into a session of the system's installer and commits it; the installer answers Result. */
    private static void commit(Context context, File apk) throws IOException {
        PackageInstaller installer = context.getPackageManager().getPackageInstaller();
        // An earlier tap's session, whose dialog the player left without an answer, would bring a second dialog.
        for (PackageInstaller.SessionInfo earlier : installer.getMySessions()) {
            try {
                installer.abandonSession(earlier.getSessionId());
            } catch (RuntimeException e) {
                Log.w(TAG, "updates: an earlier session stays", e);
            }
        }
        PackageInstaller.SessionParams params =
            new PackageInstaller.SessionParams(PackageInstaller.SessionParams.MODE_FULL_INSTALL);
        params.setAppPackageName(context.getPackageName());
        params.setSize(apk.length());
        int id = installer.createSession(params);
        try (PackageInstaller.Session session = installer.openSession(id)) {
            try (InputStream in = new FileInputStream(apk);
                    OutputStream out = session.openWrite("base.apk", 0, apk.length())) {
                in.transferTo(out);
                session.fsync(out);
            }
            // Mutable: the installer adds its answer to the intent.
            Intent answer = new Intent(context, Result.class);
            session.commit(PendingIntent.getBroadcast(context, id, answer,
                PendingIntent.FLAG_UPDATE_CURRENT | PendingIntent.FLAG_MUTABLE).getIntentSender());
        } catch (IOException | RuntimeException e) {
            try {
                installer.abandonSession(id);
            } catch (RuntimeException abandoned) {
                e.addSuppressed(abandoned);
            }
            throw e;
        }
    }

    private static void toast(Context context, String why) {
        new Handler(Looper.getMainLooper()).post(() ->
            Toast.makeText(context, context.getString(R.string.update_failed, why), Toast.LENGTH_LONG).show());
    }

    /**
     * The installer's answers to a commit: its dialog to show, which asks the player, or why it didn't install. The
     * game is in front as the dialog starts (the player just tapped the update's notice), so the system lets it start.
     */
    public static final class Result extends BroadcastReceiver {
        @Override
        public void onReceive(Context context, Intent intent) {
            int status = intent.getIntExtra(PackageInstaller.EXTRA_STATUS, PackageInstaller.STATUS_FAILURE);
            Intent confirm = intent.getParcelableExtra(Intent.EXTRA_INTENT, Intent.class);
            if (status == PackageInstaller.STATUS_PENDING_USER_ACTION && confirm != null) {
                // CLEAR_TASK: a dialog the player left open asks for an earlier tap's session, which commit() abandoned,
                // and Android would bring that one to the front instead.
                context.startActivity(
                    confirm.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TASK));
                return;
            }
            // Installed (the app ends as it is replaced), or the player said no. A verifier's no (Play Protect) comes
            // with the same status: the message's first word tells them apart.
            String message = String.valueOf(intent.getStringExtra(PackageInstaller.EXTRA_STATUS_MESSAGE));
            if (status == PackageInstaller.STATUS_SUCCESS || (status == PackageInstaller.STATUS_FAILURE_ABORTED
                    && message.startsWith("INSTALL_FAILED_ABORTED"))) {
                return;
            }
            Log.w(TAG, "updates: the system's installer answered " + status + ": " + message);
            toast(context, message);
        }
    }
}

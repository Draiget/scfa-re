package dev.draiget.scfare;

import android.view.InputDevice;
import android.view.KeyEvent;

import org.libsdl.app.SDLActivity;

/**
 * The game: SDL's activity running the engine's client (libscfa_client.so, src/platform/posix/ClientMainPosix.cpp) on
 * the game files GameFiles put in place, as tools/release/linux/scfa-launch starts it on Linux. The client sets HOME to
 * the folder GameFiles.home names (SDL_GetAndroidExternalStoragePath, else the private one) itself.
 */
public class GameActivity extends SDLActivity {
    @Override
    protected String[] getLibraries() {
        // SDL is linked into the client; its JNI_OnLoad is there.
        return new String[] {"scfa_client"};
    }

    @Override
    protected String[] getArguments() {
        // SDL asks once, as it starts the engine: the run before keeps its log, for a crash's report (Logs).
        Logs.keepPrevious(this);
        // The program path first, which ClientMainPosix.cpp takes as the executable's, then the command line.
        return new String[] {GameFiles.program(this).getPath(), "/init", GameFiles.initFile(this).getPath(), "/log",
            Logs.current(this).getPath()};
    }

    /** The engine's ShareLogs (platform/Process.h, through JNI from its thread): the logs to the share sheet. */
    public boolean shareLogs() {
        Logs.share(this, null);
        return true;
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent event) {
        // Back is the game's Escape: it closes a dialog, goes back a page, opens the game's menu. A mouse's back
        // button stays SDL's.
        if (event.getKeyCode() == KeyEvent.KEYCODE_BACK && (event.getSource() & InputDevice.SOURCE_MOUSE) != InputDevice.SOURCE_MOUSE) {
            event = new KeyEvent(event.getDownTime(), event.getEventTime(), event.getAction(), KeyEvent.KEYCODE_ESCAPE,
                event.getRepeatCount(), event.getMetaState(), event.getDeviceId(), event.getScanCode(), event.getFlags(),
                event.getSource());
        }
        return super.dispatchKeyEvent(event);
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        // The engine runs once per process: after it has ended, the next start is a process of its own, not SDL's
        // second activity, which would only end the process then.
        if (mSDLMainFinished) {
            System.exit(0);
        }
    }
}

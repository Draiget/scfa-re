package dev.draiget.scfare;

import android.content.Context;
import android.view.MotionEvent;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.View;

import org.libsdl.app.SDLSurface;

/**
 * SDL's surface, which tells the engine's touch layer (src/platform/sdl/TouchSdl.h) two things SDL's touch events do not:
 * that a move's fingers have all arrived, as SDL gives each finger of a move as an event of its own, and that a lift is a
 * palm the system took back, which SDL gives as a plain lift.
 */
final class GameSurface extends SDLSurface {
    private float frameRate;

    GameSurface(Context context) {
        super(context);
    }

    /** Tells Android the frame rate the game keeps to, 0 for none. On the UI thread, as all of the surface's changes. */
    void wantFrameRate(float framesPerSecond) {
        frameRate = framesPerSecond;
        tellFrameRate(getHolder());
    }

    @Override
    public void surfaceCreated(SurfaceHolder holder) {
        super.surfaceCreated(holder);
        tellFrameRate(holder); // each time the player comes back the surface is a new one, which knows of no rate
    }

    private void tellFrameRate(SurfaceHolder holder) {
        Surface surface = holder.getSurface();
        if (surface != null && surface.isValid()) {
            surface.setFrameRate(frameRate, Surface.FRAME_RATE_COMPATIBILITY_DEFAULT);
        }
    }

    @Override
    public boolean onTouch(View view, MotionEvent event) {
        int action = event.getActionMasked();
        // Before SDL's lift, so the layer knows the lift for a palm when it comes.
        if (action == MotionEvent.ACTION_POINTER_UP && (event.getFlags() & MotionEvent.FLAG_CANCELED) != 0) {
            palm(event.getPointerId(event.getActionIndex()));
        }
        boolean taken = super.onTouch(view, event);
        if (action == MotionEvent.ACTION_MOVE) {
            moveDone();
        }
        return taken;
    }

    /** The move's fingers are all in SDL's queue (WindowSdlPosix.cpp). */
    private static native void moveDone();

    /** Android's pointer `pointerId` was a palm (WindowSdlPosix.cpp). */
    private static native void palm(int pointerId);
}

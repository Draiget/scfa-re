package dev.draiget.scfare;

import java.io.File;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;

/**
 * Forged Alliance's files from Steam, for a player whose Steam account owns the game: the sign-in (SteamSignIn), what
 * there is to download and the download. libscfa_import does the work (src/steampipe/SteamAndroid.cpp). The sign-in
 * lives in its memory alone and goes with this object. One thread calls everything but stop.
 */
final class SteamDownload implements SteamSignIn.Steam, AutoCloseable {
    /**
     * Why something with Steam didn't work, in the order of Failure.h's (src/steampipe), which gives its number.
     */
    enum Problem {
        NETWORK(R.string.steam_problem_network),
        PASSWORD(R.string.steam_problem_password),
        CODE(R.string.steam_problem_code),
        TOO_MANY(R.string.steam_problem_too_many),
        EXPIRED(R.string.steam_problem_expired),
        NOT_OWNED(R.string.steam_problem_not_owned),
        NO_ROOM(R.string.steam_problem_no_room),
        DISK(R.string.steam_problem_disk),
        /**
         * The player ended it, so there is nothing to tell.
         */
        STOPPED(0),
        REFUSED(R.string.steam_problem_refused),
        MALFORMED(R.string.steam_problem_malformed);

        /**
         * What the player reads.
         */
        final int text;

        Problem(int text) {
            this.text = text;
        }

        /**
         * The problem of an answer's `number`; one this app doesn't know makes no sense to it.
         */
        static Problem of(int number) {
            Problem[] all = values();
            return number >= 0 && number < all.length ? all[number] : MALFORMED;
        }
    }

    /**
     * The answers beside the problems' numbers: it worked, and Steam waits for the player.
     */
    static final int DONE = -1;
    static final int WAITING = -2;

    /**
     * How Steam wants a sign-in confirmed: by a code, one it sent by e-mail, or a tap in its app.
     */
    static final int GUARD_CODE = 1;
    static final int GUARD_MAIL = 2;
    static final int GUARD_APPROVAL = 4;

    /**
     * A download's progress, which says whether it goes on.
     */
    interface Fetching {
        /**
         * `checking`: still looking at what an earlier try left. False stops the download.
         */
        boolean fetched(long done, long total, boolean checking);
    }

    private long handle; // 0 once closed

    SteamDownload() {
        System.loadLibrary("scfa_import");
        handle = make();
    }

    @Override
    public int startQr() {
        return beginQr(handle);
    }

    /**
     * Overwrites `password` once it is used.
     */
    @Override
    public int startPassword(byte[] name, byte[] password) {
        try {
            return beginPassword(handle, name, password);
        } finally {
            Arrays.fill(password, (byte) 0);
        }
    }

    @Override
    public int giveCode(String code) {
        return sendCode(handle, code.getBytes(StandardCharsets.UTF_8));
    }

    @Override
    public int ask() {
        return askOnce(handle);
    }

    @Override
    public String qrLink() {
        return new String(link(handle), StandardCharsets.UTF_8);
    }

    @Override
    public int guard() {
        return guards(handle);
    }

    @Override
    public long pauseMs() {
        return pause(handle);
    }

    /**
     * Finds out what to download, with the texts and speech of `language`; the account is forgotten after it.
     */
    int plan(String language) {
        return makePlan(handle, language.getBytes(StandardCharsets.UTF_8));
    }

    /**
     * The bytes of all files of the plan.
     */
    long size() {
        return planned(handle);
    }

    /**
     * Fills `part` with the plan's files, going on from those that are there.
     */
    int download(File part, long kept, Fetching watch) {
        return fetch(handle, part.getPath().getBytes(StandardCharsets.UTF_8), kept, watch);
    }

    /**
     * The last failure in English, for the log: it names no account and holds no secret.
     */
    IOException why() {
        return new IOException(new String(whyFailed(handle), StandardCharsets.UTF_8));
    }

    /**
     * From any thread: ends what goes on. It can wait for the connection, so not on the page's own thread.
     */
    synchronized void stop() {
        if (handle != 0) {
            halt(handle);
        }
    }

    @Override
    public synchronized void close() {
        if (handle != 0) {
            free(handle);
            handle = 0;
        }
    }

    private static native long make();

    private static native void free(long handle);

    private static native void halt(long handle);

    private static native byte[] whyFailed(long handle);

    private static native int beginQr(long handle);

    private static native int beginPassword(long handle, byte[] name, byte[] password);

    private static native int sendCode(long handle, byte[] code);

    private static native int askOnce(long handle);

    private static native byte[] link(long handle);

    private static native int guards(long handle);

    private static native long pause(long handle);

    private static native int makePlan(long handle, byte[] language);

    private static native long planned(long handle);

    private static native int fetch(long handle, byte[] part, long kept, Fetching watch);
}

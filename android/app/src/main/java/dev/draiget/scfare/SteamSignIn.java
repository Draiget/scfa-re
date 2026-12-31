package dev.draiget.scfare;

import java.util.Arrays;
import java.util.concurrent.BlockingQueue;
import java.util.concurrent.LinkedBlockingQueue;
import java.util.concurrent.TimeUnit;

/**
 * The steps of a sign-in to Steam. It begins with a QR code; the player approves that in Steam's app, or gives the
 * account's name and password and confirms those as Steam asks. All that asks Steam runs on the thread that calls run;
 * the page's taps wait for it in a queue.
 */
final class SteamSignIn {
    /**
     * Steam's side (SteamDownload); each call gives DONE, WAITING or a Problem's number.
     */
    interface Steam {
        int startQr();

        int startPassword(byte[] name, byte[] password);

        int giveCode(String code);

        int ask();

        String qrLink();

        /**
         * The GUARD_ bits of a sign-in by password.
         */
        int guard();

        long pauseMs();
    }

    /**
     * What the player sees, told on the thread that runs the sign-in.
     */
    interface Page {
        /**
         * The QR code to show, beside the fields for name and password; null: it is no longer good.
         */
        void qr(String link);

        /**
         * The password was right: how to confirm the sign-in, as GUARD_ bits.
         */
        void confirm(int guard);

        void problem(SteamDownload.Problem problem);
    }

    /**
     * How often in a row Steam may not be reached before a sign-in ends: a phone changes its network meanwhile.
     */
    static final int MOST_MISSES = 5;

    private sealed interface Step {}

    private record NewQr() implements Step {}

    private record Password(byte[] name, byte[] password) implements Step {}

    private record Code(String code) implements Step {}

    private record End() implements Step {}

    private final Steam steam;
    private final Page page;
    private final BlockingQueue<Step> steps = new LinkedBlockingQueue<>();
    private volatile boolean ended;
    private boolean byQr;
    private boolean waiting; // Steam waits for the player
    private String shownLink;
    private int misses;

    SteamSignIn(Steam steam, Page page) {
        this.steam = steam;
        this.page = page;
    }

    /**
     * Begins again with a new QR code.
     */
    void newQr() {
        steps.add(new NewQr());
    }

    /**
     * Both as UTF-8; `password` is overwritten once Steam has it.
     */
    void password(byte[] name, byte[] password) {
        steps.add(new Password(name, password));
    }

    void code(String code) {
        steps.add(new Code(code));
    }

    /**
     * From any thread: run returns once what it asks Steam has an answer.
     */
    void end() {
        ended = true;
        steps.add(new End());
    }

    /**
     * Signs in; true once Steam approved it, false when it was ended before.
     */
    boolean run() {
        try {
            startQr();
            while (!ended) {
                Step step = waiting ? steps.poll(steam.pauseMs(), TimeUnit.MILLISECONDS) : steps.take();
                if (ended) {
                    break;
                }
                if (step == null) {
                    if (approved()) {
                        return true;
                    }
                } else if (step instanceof NewQr) {
                    startQr();
                } else if (step instanceof Password given) {
                    startPassword(given);
                } else if (step instanceof Code given && waiting && giveCode(given.code()) && approved()) {
                    return true;
                }
            }
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        } finally {
            forgetPasswords();
        }
        return false;
    }

    private void startQr() {
        byQr = true;
        misses = 0;
        int answer = steam.startQr();
        waiting = answer == SteamDownload.DONE;
        if (waiting) {
            showQr();
        } else {
            page.qr(null);
            page.problem(SteamDownload.Problem.of(answer));
        }
    }

    private void showQr() {
        shownLink = steam.qrLink();
        page.qr(shownLink);
    }

    private void startPassword(Password given) {
        misses = 0;
        int answer = steam.startPassword(given.name(), given.password());
        Arrays.fill(given.password(), (byte) 0);
        if (answer == SteamDownload.DONE) {
            byQr = false;
            waiting = true;
            page.confirm(steam.guard());
        } else {
            startOver(SteamDownload.Problem.of(answer));
        }
    }

    /**
     * Whether Steam took the code. After a wrong one the sign-in waits on for another.
     */
    private boolean giveCode(String code) {
        int answer = steam.giveCode(code);
        if (answer == SteamDownload.DONE) {
            return true;
        }
        SteamDownload.Problem problem = SteamDownload.Problem.of(answer);
        if (problem == SteamDownload.Problem.EXPIRED) {
            startOver(problem);
        } else {
            page.problem(problem);
        }
        return false;
    }

    private boolean approved() {
        int answer = steam.ask();
        if (answer == SteamDownload.DONE) {
            return true;
        }
        if (answer == SteamDownload.WAITING) {
            misses = 0;
            if (byQr && !steam.qrLink().equals(shownLink)) {
                showQr();
            }
            return false;
        }
        SteamDownload.Problem problem = SteamDownload.Problem.of(answer);
        if (problem == SteamDownload.Problem.NETWORK && ++misses < MOST_MISSES) {
            return false;
        }
        if (byQr) { // a page left open doesn't ask Steam for new codes for ever: the player does
            waiting = false;
            page.qr(null);
            page.problem(problem);
        } else {
            startOver(problem);
        }
        return false;
    }

    /**
     * Back to the QR code and the fields, with why.
     */
    private void startOver(SteamDownload.Problem problem) {
        startQr();
        page.problem(problem);
    }

    private void forgetPasswords() {
        for (Step step = steps.poll(); step != null; step = steps.poll()) {
            if (step instanceof Password given) {
                Arrays.fill(given.password(), (byte) 0);
            }
        }
    }
}

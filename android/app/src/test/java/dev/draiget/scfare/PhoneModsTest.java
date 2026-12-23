package dev.draiget.scfare;

import static org.junit.Assert.*;

import java.io.File;
import java.io.IOException;

import org.junit.Rule;
import org.junit.Test;
import org.junit.rules.TemporaryFolder;

public class PhoneModsTest {
    private static final String OWN = "Documents/My Games/Gas Powered Games/Supreme Commander Forged Alliance/mods";

    @Rule public final TemporaryFolder home = new TemporaryFolder();

    private void make(String folder) {
        assertTrue(new File(home.getRoot(), folder).mkdirs());
    }

    private void list() throws IOException {
        make("shared-mods");
        assertTrue(new File(home.getRoot(), "shared-mods/list.json").createNewFile());
    }

    @Test public void aModCountsWhereverItIs() {
        assertFalse(PhoneMods.any(home.getRoot()));
        make(OWN);
        assertFalse("the game makes the folder without a mod in it", PhoneMods.any(home.getRoot()));
        make(OWN + "/Hud");
        assertTrue(PhoneMods.any(home.getRoot()));
    }

    @Test public void theListOfATransferThatBrokeOffIsNoMod() throws IOException {
        list();
        assertFalse(PhoneMods.any(home.getRoot()));
        make("shared-mods/Hud");
        assertTrue(PhoneMods.any(home.getRoot()));
    }

    @Test public void thePlayersOwnLeftAsideCounts() {
        make("shared-mods.replaced/Hud");
        assertTrue(PhoneMods.any(home.getRoot()));
    }

    @Test public void waitingModsGiveWayOnlyToAModThatIsInWhole() throws IOException {
        // Nothing waits: the list alone goes in, so the launcher names what didn't come along.
        assertTrue(PhoneMods.replaces(home.getRoot(), false, false));
        assertFalse("the computer went away during the first mod", PhoneMods.replaces(home.getRoot(), false, true));
        list();
        make("shared-mods/Hud");
        assertFalse(PhoneMods.replaces(home.getRoot(), false, false));
        assertFalse(PhoneMods.replaces(home.getRoot(), false, true));
        assertTrue(PhoneMods.replaces(home.getRoot(), true, false));
        assertTrue("the ones before it are in", PhoneMods.replaces(home.getRoot(), true, true));
    }
}

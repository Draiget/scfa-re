package dev.draiget.scfare;

import static org.junit.Assert.*;

import java.io.File;
import java.io.IOException;

import org.junit.Rule;
import org.junit.Test;
import org.junit.rules.TemporaryFolder;

public class GameFilesStorageTest {
    @Rule public final TemporaryFolder folder = new TemporaryFolder();

    @Test public void resolvesPrimarySubfolders() {
        File primary = new File("/storage/emulated/0");
        File storage = new File("/storage");
        assertEquals(new File(primary, "Games/SCFA"),
            GameFiles.resolveDocumentId("primary:Games/SCFA", primary, storage));
        assertEquals(new File(primary, "Games/SCFA"),
            GameFiles.resolveDocumentId("primary:Games/SCFA/", primary, storage));
        assertEquals(new File(primary, "SCFA"),
            GameFiles.resolveDocumentId("PRIMARY:SCFA", primary, storage));
    }

    @Test public void rejectsRootAndTraversalAndMalformedIds() {
        File primary = new File("/storage/emulated/0");
        File storage = new File("/storage");
        assertNull(GameFiles.resolveDocumentId(null, primary, storage));
        assertNull(GameFiles.resolveDocumentId("", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary", primary, storage));
        assertNull(GameFiles.resolveDocumentId(":Games/SCFA", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary:", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary:/", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary:/Games/SCFA", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary:Games/../Other", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary:Games/./SCFA", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary:Games\\SCFA", primary, storage));
        assertNull(GameFiles.resolveDocumentId("primary:Games//SCFA", primary, storage));
        assertNull(GameFiles.resolveDocumentId("..:Games/SCFA", primary, storage));
        assertNull(GameFiles.resolveDocumentId("a/b:Games/SCFA", primary, storage));
    }

    @Test public void resolvesExistingSecondaryVolumeOnly() throws IOException {
        File primary = folder.newFolder("primary");
        File storage = folder.newFolder("storage");
        File sdCard = new File(storage, "1234-ABCD");
        assertTrue(sdCard.mkdir());

        assertEquals(new File(sdCard, "Games/SCFA"),
            GameFiles.resolveDocumentId("1234-ABCD:Games/SCFA", primary, storage));
        assertNull(GameFiles.resolveDocumentId("MISSING-VOL:Games/SCFA", primary, storage));
    }

    @Test public void parsesAndUpdatesStaleFaPath() {
        String content = "fa_path = \"/old/path/with \\\"quote\\\"/fa\"\r\n"
            + "GameType = \"faf\"\r\n"
            + "GameVersion = \"3840\"\r\n"
            + "ClientVersion = \"scfa-re-android dev\"\r\n";

        assertEquals("/old/path/with \"quote\"/fa", GameFiles.parseFaPath(content));
        assertNull(GameFiles.updatedFaPathContent(content, new File("/new/fa"), true));

        File newFa = new File("/storage/emulated/0/Games/SCFA/fa");
        String expectedFa = newFa.getPath().replace("\\", "\\\\").replace("\"", "\\\"");
        String updated = GameFiles.updatedFaPathContent(content, newFa, false);
        assertEquals("fa_path = \"" + expectedFa + "\"\r\n"
            + "GameType = \"faf\"\r\n"
            + "GameVersion = \"3840\"\r\n"
            + "ClientVersion = \"scfa-re-android dev\"\r\n", updated);
        assertNull(GameFiles.updatedFaPathContent(updated, newFa, newFa.getPath().equals(GameFiles.parseFaPath(updated))));
        assertNotNull(GameFiles.updatedFaPathContent(updated, new File("/other/fa"),
            new File("/other/fa").getPath().equals(GameFiles.parseFaPath(updated))));
        assertNull(GameFiles.parseFaPath("GameType = \"faf\"\n"));
        assertNull(GameFiles.updatedFaPathContent("GameType = \"faf\"\n", new File("/new/fa"), false));
    }

    @Test public void findsExistingSharedHome() throws IOException {
        assertNull(GameFiles.findExistingSharedHome(null));
        assertNull(GameFiles.findExistingSharedHome(new File(folder.getRoot(), "does-not-exist")));

        File emptyRoot = folder.newFolder("empty-root");
        assertNull(GameFiles.findExistingSharedHome(emptyRoot));
        assertTrue(new File(emptyRoot, "SCFA").mkdir());
        assertTrue(new File(emptyRoot, "Games/SCFA").mkdirs());
        assertNull(GameFiles.findExistingSharedHome(emptyRoot));

        File gamesFallback = folder.newFolder("games-fallback");
        assertTrue(new File(gamesFallback, "SCFA").mkdir());
        File gamesScfa = new File(gamesFallback, "Games/SCFA");
        assertTrue(new File(gamesScfa, "fa/gamedata").mkdirs());
        assertEquals(gamesScfa, GameFiles.findExistingSharedHome(gamesFallback));

        File directFaRoot = folder.newFolder("direct-fa");
        File directScfa = new File(directFaRoot, "SCFA");
        assertTrue(new File(directScfa, "fa/gamedata").mkdirs());
        assertTrue(new File(directFaRoot, "Games/SCFA/fa/gamedata").mkdirs());
        assertEquals(directScfa, GameFiles.findExistingSharedHome(directFaRoot));

        File directFafRoot = folder.newFolder("direct-faf");
        File directFafScfa = new File(directFafRoot, "SCFA");
        File initFaf = new File(directFafScfa, ".faforever/bin/init_faf.lua");
        assertTrue(initFaf.getParentFile().mkdirs());
        assertTrue(initFaf.createNewFile());
        assertEquals(directFafScfa, GameFiles.findExistingSharedHome(directFafRoot));
    }

    @Test public void inspectsFolderStates() throws IOException {
        assertEquals(GameFiles.FolderState.MISSING_OR_EMPTY, GameFiles.inspectFolder(null));
        assertEquals(GameFiles.FolderState.MISSING_OR_EMPTY,
            GameFiles.inspectFolder(new File(folder.getRoot(), "missing-folder")));

        File empty = folder.newFolder("empty-folder");
        assertEquals(GameFiles.FolderState.MISSING_OR_EMPTY, GameFiles.inspectFolder(empty));

        File other = folder.newFolder("other-folder");
        assertTrue(new File(other, "notes.txt").createNewFile());
        assertEquals(GameFiles.FolderState.NON_EMPTY_OTHER, GameFiles.inspectFolder(other));

        File withFa = folder.newFolder("with-fa");
        assertTrue(new File(withFa, "fa/gamedata").mkdirs());
        assertEquals(GameFiles.FolderState.HAS_GAME_FILES, GameFiles.inspectFolder(withFa));

        File withFaf = folder.newFolder("with-faf");
        File initFaf = new File(withFaf, ".faforever/bin/init_faf.lua");
        assertTrue(initFaf.getParentFile().mkdirs());
        assertTrue(initFaf.createNewFile());
        assertEquals(GameFiles.FolderState.HAS_GAME_FILES, GameFiles.inspectFolder(withFaf));
    }
}

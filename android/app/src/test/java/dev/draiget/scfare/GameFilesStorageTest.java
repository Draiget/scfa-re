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
        File initFaf = new File(withFaf, "faf/bin/init_faf.lua");
        assertTrue(initFaf.getParentFile().mkdirs());
        assertTrue(initFaf.createNewFile());
        assertEquals(GameFiles.FolderState.HAS_GAME_FILES, GameFiles.inspectFolder(withFaf));

        File withLegacyFaf = folder.newFolder("with-legacy-faf");
        File legacyInitFaf = new File(withLegacyFaf, ".faforever/bin/init_faf.lua");
        assertTrue(legacyInitFaf.getParentFile().mkdirs());
        assertTrue(legacyInitFaf.createNewFile());
        assertEquals(GameFiles.FolderState.HAS_GAME_FILES, GameFiles.inspectFolder(withLegacyFaf));
    }

    @Test public void migratesLegacyFafFolder() throws IOException {
        File home = folder.newFolder("migrate-home");
        File legacyInit = new File(home, ".faforever/bin/init_faf.lua");
        assertTrue(legacyInit.getParentFile().mkdirs());
        assertTrue(legacyInit.createNewFile());

        assertTrue(GameFiles.migrateLegacyFafFolder(home));
        assertFalse(new File(home, ".faforever").exists());
        assertTrue(new File(home, "faf/bin/init_faf.lua").isFile());

        // Does not overwrite an already-existing faf/ directory.
        File existingHome = folder.newFolder("migrate-skip");
        File modernInit = new File(existingHome, "faf/bin/init_faf.lua");
        File otherLegacy = new File(existingHome, ".faforever/bin/old.lua");
        assertTrue(modernInit.getParentFile().mkdirs());
        assertTrue(modernInit.createNewFile());
        assertTrue(otherLegacy.getParentFile().mkdirs());
        assertTrue(otherLegacy.createNewFile());

        assertFalse(GameFiles.migrateLegacyFafFolder(existingHome));
        assertTrue(modernInit.isFile());
        assertTrue(otherLegacy.isFile());
    }
}

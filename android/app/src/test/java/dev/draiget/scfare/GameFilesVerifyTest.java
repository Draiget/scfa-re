package dev.draiget.scfare;

import static org.junit.Assert.*;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.Collections;
import java.util.concurrent.atomic.AtomicBoolean;
import java.util.zip.CRC32;
import java.util.zip.ZipEntry;
import java.util.zip.ZipOutputStream;

import org.junit.Rule;
import org.junit.Test;
import org.junit.rules.TemporaryFolder;

public class GameFilesVerifyTest {
    @Rule public final TemporaryFolder folder = new TemporaryFolder();

    @Test public void isIntactFileAcceptsValidZipAndRejectsMismatchOrCorruption() throws IOException {
        File dir = folder.newFolder("intact");
        File validScd = new File(dir, "units.scd");
        writeZip(validScd, "a.lua", "return 1\n", ZipEntry.DEFLATED);
        assertTrue(GameFiles.isIntactFile(validScd, validScd.length()));
        assertFalse(GameFiles.isIntactFile(validScd, validScd.length() + 1));

        File corruptScd = new File(dir, "corrupt.scd");
        byte[] garbage = "not a zip archive at all".getBytes(StandardCharsets.UTF_8);
        Files.write(corruptScd.toPath(), garbage);
        assertFalse(GameFiles.isIntactFile(corruptScd, garbage.length));

        File plain = new File(dir, "sound.xwb");
        byte[] bytes = {1, 2, 3, 4, 5};
        Files.write(plain.toPath(), bytes);
        assertTrue(GameFiles.isIntactFile(plain, bytes.length));
        assertFalse(GameFiles.isIntactFile(plain, bytes.length - 1));
    }

    @Test public void verifyHomePassesOnValidInstallAndRepairsStaleFaPath() throws IOException {
        File home = folder.newFolder("home-ok");
        File faGamedata = new File(home, "fa/gamedata");
        File fafGamedata = new File(home, ".faforever/gamedata");
        File fafBin = new File(home, ".faforever/bin");
        assertTrue(faGamedata.mkdirs());
        assertTrue(fafGamedata.mkdirs());
        assertTrue(fafBin.mkdirs());

        File unitsScd = new File(faGamedata, "units.scd");
        try (ZipOutputStream out = new ZipOutputStream(new FileOutputStream(unitsScd))) {
            writeEntry(out, "deflated.lua", "local x = 1\n", ZipEntry.DEFLATED);
            writeEntry(out, "stored.lua", "local y = 2\n", ZipEntry.STORED);
        }
        writeZip(new File(fafGamedata, "lua.nx2"), "init.lua", "-- lua\n", ZipEntry.DEFLATED);
        writeZip(new File(fafGamedata, "units.nx2"), "unit.bp", "UnitBlueprint {}\n", ZipEntry.DEFLATED);
        Files.write(new File(fafBin, "init_faf.lua").toPath(), "-- init\n".getBytes(StandardCharsets.UTF_8));
        File faPathFile = new File(home, ".faforever/fa_path.lua");
        Files.write(faPathFile.toPath(), "fa_path = \"/stale/fa\"\nGameType = \"faf\"\n"
            .getBytes(StandardCharsets.UTF_8));

        GameFiles.VerifyResult result = GameFiles.verifyHome(home, null, new AtomicBoolean(false));
        assertTrue(result.isOk());
        assertEquals(3, result.archivesChecked);
        assertTrue(result.bytesChecked > 0);
        assertTrue(result.repairedFaPath);
        String updated = new String(Files.readAllBytes(faPathFile.toPath()), StandardCharsets.UTF_8);
        assertEquals(new File(home, "fa").getPath(), GameFiles.parseFaPath(updated));
    }

    @Test public void verifyHomeDetectsCrcBitFlipInStoredEntry() throws IOException {
        File home = folder.newFolder("home-crc");
        File faGamedata = new File(home, "fa/gamedata");
        File fafGamedata = new File(home, ".faforever/gamedata");
        File fafBin = new File(home, ".faforever/bin");
        assertTrue(faGamedata.mkdirs());
        assertTrue(fafGamedata.mkdirs());
        assertTrue(fafBin.mkdirs());

        byte[] payload = "ABCDEFGHIJKLMNOPQRSTUVWX".getBytes(StandardCharsets.UTF_8);
        File brokenScd = new File(faGamedata, "units.scd");
        try (ZipOutputStream out = new ZipOutputStream(new FileOutputStream(brokenScd))) {
            ZipEntry entry = new ZipEntry("stored.bin");
            entry.setMethod(ZipEntry.STORED);
            entry.setSize(payload.length);
            entry.setCompressedSize(payload.length);
            CRC32 crc = new CRC32();
            crc.update(payload);
            entry.setCrc(crc.getValue());
            out.putNextEntry(entry);
            out.write(payload);
            out.closeEntry();
        }
        // Flip one byte inside the stored payload while leaving ZIP headers and file length intact.
        byte[] archiveBytes = Files.readAllBytes(brokenScd.toPath());
        int idx = indexOf(archiveBytes, payload);
        assertTrue("payload not found in stored zip", idx >= 0);
        archiveBytes[idx + 5] ^= 0xFF;
        Files.write(brokenScd.toPath(), archiveBytes);
        assertTrue("header still parses", GameFiles.isValidZipHeader(brokenScd));

        File intactNx2 = new File(fafGamedata, "lua.nx2");
        writeZip(intactNx2, "init.lua", "-- ok\n", ZipEntry.DEFLATED);
        writeZip(new File(fafGamedata, "units.nx2"), "u.bp", "UnitBlueprint {}\n", ZipEntry.DEFLATED);
        Files.write(new File(fafBin, "init_faf.lua").toPath(), "-- init\n".getBytes(StandardCharsets.UTF_8));
        Files.write(new File(home, ".faforever/fa_path.lua").toPath(),
            ("fa_path = \"" + new File(home, "fa").getPath().replace("\\", "\\\\") + "\"\n")
                .getBytes(StandardCharsets.UTF_8));

        GameFiles.VerifyResult result = GameFiles.verifyHome(home, null, new AtomicBoolean(false));
        assertFalse(result.isOk());
        assertEquals(Collections.singletonList("fa/gamedata/units.scd"), result.brokenPaths);
        assertTrue(result.missingItems.isEmpty());

        int deleted = GameFiles.deleteFiles(home, result.brokenFiles);
        assertEquals(1, deleted);
        assertFalse(brokenScd.exists());
        assertTrue(intactNx2.exists());
    }

    @Test public void verifyHomeDetectsTruncatedArchiveAndMissingRequiredFiles() throws IOException {
        File home = folder.newFolder("home-missing");
        File faGamedata = new File(home, "fa/gamedata");
        File fafGamedata = new File(home, ".faforever/gamedata");
        assertTrue(faGamedata.mkdirs());
        assertTrue(fafGamedata.mkdirs());

        writeZip(new File(faGamedata, "units.scd"), "u.lua", "return {}\n", ZipEntry.DEFLATED);
        File luaNx2 = new File(fafGamedata, "lua.nx2");
        writeZip(luaNx2, "init.lua", "some content to truncate\n", ZipEntry.DEFLATED);
        byte[] all = Files.readAllBytes(luaNx2.toPath());
        byte[] truncated = new byte[all.length / 2];
        System.arraycopy(all, 0, truncated, 0, truncated.length);
        Files.write(luaNx2.toPath(), truncated);

        GameFiles.VerifyResult result = GameFiles.verifyHome(home, null, new AtomicBoolean(false));
        assertFalse(result.isOk());
        assertTrue(result.brokenPaths.contains(".faforever/gamedata/lua.nx2"));
        assertTrue(result.missingItems.contains(".faforever/gamedata/units.nx2"));
        assertTrue(result.missingItems.contains(".faforever/bin/init_faf.lua"));
        assertTrue(result.missingItems.contains(".faforever/fa_path.lua"));
    }

    @Test public void verifyHomeDetectsCorruptedFaPathFile() throws IOException {
        File home = folder.newFolder("home-bad-fapath");
        File faGamedata = new File(home, "fa/gamedata");
        File fafGamedata = new File(home, ".faforever/gamedata");
        File fafBin = new File(home, ".faforever/bin");
        assertTrue(faGamedata.mkdirs());
        assertTrue(fafGamedata.mkdirs());
        assertTrue(fafBin.mkdirs());

        writeZip(new File(faGamedata, "units.scd"), "u.lua", "return {}\n", ZipEntry.DEFLATED);
        writeZip(new File(fafGamedata, "lua.nx2"), "init.lua", "-- ok\n", ZipEntry.DEFLATED);
        writeZip(new File(fafGamedata, "units.nx2"), "u.bp", "UnitBlueprint {}\n", ZipEntry.DEFLATED);
        Files.write(new File(fafBin, "init_faf.lua").toPath(), "-- init\n".getBytes(StandardCharsets.UTF_8));
        File faPathFile = new File(home, ".faforever/fa_path.lua");
        Files.write(faPathFile.toPath(), "corrupted garbage\n".getBytes(StandardCharsets.UTF_8));

        GameFiles.VerifyResult result = GameFiles.verifyHome(home, null, new AtomicBoolean(false));
        assertFalse(result.isOk());
        assertEquals(Collections.singletonList(".faforever/fa_path.lua"), result.brokenPaths);
        assertTrue(result.missingItems.isEmpty());

        assertEquals(1, GameFiles.deleteFiles(home, result.brokenFiles));
        assertFalse(faPathFile.exists());
    }

    @Test public void verifyHomeHandlesZeroByteAndDeepNestedDirectoriesSafely() throws IOException {
        File home = folder.newFolder("home-edge");
        File faGamedata = new File(home, "fa/gamedata");
        File fafGamedata = new File(home, ".faforever/gamedata");
        File fafBin = new File(home, ".faforever/bin");
        assertTrue(faGamedata.mkdirs());
        assertTrue(fafGamedata.mkdirs());
        assertTrue(fafBin.mkdirs());

        File emptyScd = new File(faGamedata, "empty.scd");
        assertTrue(emptyScd.createNewFile());
        writeZip(new File(fafGamedata, "lua.nx2"), "init.lua", "-- ok\n", ZipEntry.DEFLATED);
        writeZip(new File(fafGamedata, "units.nx2"), "u.bp", "UnitBlueprint {}\n", ZipEntry.DEFLATED);
        Files.write(new File(fafBin, "init_faf.lua").toPath(), "-- init\n".getBytes(StandardCharsets.UTF_8));
        Files.write(new File(home, ".faforever/fa_path.lua").toPath(),
            ("fa_path = \"" + new File(home, "fa").getPath().replace("\\", "\\\\") + "\"\n")
                .getBytes(StandardCharsets.UTF_8));

        File deep = faGamedata;
        for (int i = 0; i < 20; i++) {
            deep = new File(deep, "d" + i);
        }
        assertTrue(deep.mkdirs());
        writeZip(new File(deep, "too_deep.scd"), "x.lua", "return 0\n", ZipEntry.DEFLATED);

        GameFiles.VerifyResult result = GameFiles.verifyHome(home, null, new AtomicBoolean(false));
        assertFalse(result.isOk());
        assertEquals(Collections.singletonList("fa/gamedata/empty.scd"), result.brokenPaths);
        assertTrue(result.missingItems.isEmpty());
    }

    @Test public void installRepairedFilesReplacesOnlyTargetAndPreservesSiblings() throws IOException {
        File fa = folder.newFolder("fa");
        File faGamedata = new File(fa, "gamedata");
        File part = folder.newFolder("fa.part");
        File partGamedata = new File(part, "gamedata");
        assertTrue(faGamedata.mkdirs());
        assertTrue(partGamedata.mkdirs());

        File keep = new File(faGamedata, "keep.scd");
        File target = new File(faGamedata, "fix.scd");
        File replacement = new File(partGamedata, "fix.scd");
        Files.write(keep.toPath(), "intact".getBytes(StandardCharsets.UTF_8));
        Files.write(target.toPath(), "broken".getBytes(StandardCharsets.UTF_8));
        Files.write(replacement.toPath(), "repaired".getBytes(StandardCharsets.UTF_8));

        GameFiles.installRepairedFiles(part, fa, Collections.singletonList("gamedata/fix.scd"),
            new AtomicBoolean(false));

        assertEquals("intact", new String(Files.readAllBytes(keep.toPath()), StandardCharsets.UTF_8));
        assertEquals("repaired", new String(Files.readAllBytes(target.toPath()), StandardCharsets.UTF_8));
        assertFalse(replacement.exists());
    }

    private static void writeZip(File file, String entryName, String content, int method) throws IOException {
        try (ZipOutputStream out = new ZipOutputStream(new FileOutputStream(file))) {
            writeEntry(out, entryName, content, method);
        }
    }

    private static void writeEntry(ZipOutputStream out, String entryName, String content, int method)
        throws IOException {
        byte[] bytes = content.getBytes(StandardCharsets.UTF_8);
        ZipEntry entry = new ZipEntry(entryName);
        entry.setMethod(method);
        if (method == ZipEntry.STORED) {
            entry.setSize(bytes.length);
            entry.setCompressedSize(bytes.length);
            CRC32 crc = new CRC32();
            crc.update(bytes);
            entry.setCrc(crc.getValue());
        }
        out.putNextEntry(entry);
        out.write(bytes);
        out.closeEntry();
    }

    private static int indexOf(byte[] haystack, byte[] needle) {
        outer:
        for (int i = 0; i <= haystack.length - needle.length; i++) {
            for (int j = 0; j < needle.length; j++) {
                if (haystack[i + j] != needle[j]) {
                    continue outer;
                }
            }
            return i;
        }
        return -1;
    }
}

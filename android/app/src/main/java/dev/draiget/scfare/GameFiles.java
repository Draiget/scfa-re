package dev.draiget.scfare;

import android.content.ContentResolver;
import android.content.Context;
import android.content.pm.PackageManager;
import android.content.res.AssetManager;
import android.database.Cursor;
import android.net.Uri;
import android.os.StatFs;
import android.provider.DocumentsContract;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.atomic.AtomicBoolean;

/**
 * The game's files on the phone, laid out as tools/release/linux/scfa-launch lays them out on Linux. The engine finds
 * the user's folders under HOME (platform/posix/Win32Shim.cpp; FAF's data folder is ~/.faforever,
 * moho/app/LauncherPaths.h), which the game sets to the app's external files folder: Forged Alliance's files, copied
 * from the folder the player chooses, go into fa/ there, FAF's, downloaded from FAF (FafFiles), into .faforever/, with
 * a fa_path.lua naming fa/. The engine's own files (the scfa folder, scfa-lua.nx2), which it finds next to its
 * executable, come from the app's assets into engine/ of the app's private files, beside the program path the game
 * names.
 */
final class GameFiles {
    /** Forged Alliance's folders the game reads (FAF's init_faf.lua mounts them from fa_path); its bin is Windows'. */
    private static final String[] FA_FOLDERS = {"gamedata", "fonts", "sounds", "movies", "maps"};

    enum Kind { FA, FAF }

    /** How a copy ended: OK, or why not. */
    static final class Result {
        enum Status { OK, NOT_GAME_FOLDER, NO_ROOM, FAILED, CANCELLED }

        final Status status;
        /** NO_ROOM: the bytes still needed; FAILED: the reason. */
        final long bytes;
        final String reason;

        private Result(Status status, long bytes, String reason) {
            this.status = status;
            this.bytes = bytes;
            this.reason = reason;
        }

        static Result of(Status status) {
            return new Result(status, 0, "");
        }

        static Result noRoom(long bytes) {
            return new Result(Status.NO_ROOM, bytes, "");
        }

        static Result failed(String reason) {
            return new Result(Status.FAILED, 0, reason);
        }
    }

    /** A copy's or a download's progress, from 0 to `total` bytes (-1: the total isn't known). */
    interface Progress {
        void copied(long bytes, long total);
    }

    private GameFiles() {}

    static File home(Context context) {
        File external = context.getExternalFilesDir(null);
        return external != null ? external : context.getFilesDir();
    }

    static File fa(Context context) {
        return new File(home(context), "fa");
    }

    static File faf(Context context) {
        return new File(home(context), ".faforever");
    }

    /** The program path the game names: no file is there, its folder holds the engine's own files. */
    static File program(Context context) {
        return new File(new File(context.getFilesDir(), "engine"), "ForgedAlliance");
    }

    static File initFile(Context context) {
        return new File(new File(faf(context), "bin"), "init_faf.lua");
    }

    static boolean ready(Context context, Kind kind) {
        if (kind == Kind.FA) {
            return new File(fa(context), "gamedata").isDirectory();
        }
        return initFile(context).isFile() && new File(faf(context), "fa_path.lua").isFile();
    }

    /**
     * The engine's own files from the assets, again whenever the app was installed or updated since. One call at a
     * time: a page made again while the first call runs starts the game too, and finds the files in place then.
     */
    static synchronized void prepareEngine(Context context) throws IOException, PackageManager.NameNotFoundException {
        File folder = program(context).getParentFile();
        long installed = context.getPackageManager().getPackageInfo(context.getPackageName(), 0).lastUpdateTime;
        File stamp = new File(folder, ".installed");
        if (stamp.isFile() && readText(stamp).equals(Long.toString(installed))) {
            return;
        }
        deleteTree(folder);
        copyAssets(context.getAssets(), "engine", folder);
        writeText(stamp, Long.toString(installed));
    }

    /**
     * Copies Forged Alliance's files from `tree`, the folder the player chose, into place: into a ".part" folder first,
     * which a copy that was stopped goes on from (a file there with the source's size is kept), renamed when
     * everything is in.
     */
    static Result copy(Context context, Uri tree, Progress progress, AtomicBoolean cancelled) {
        ContentResolver resolver = context.getContentResolver();
        File target = fa(context);
        File part = new File(target.getPath() + ".part");
        try {
            Entry root = new Entry(DocumentsContract.getTreeDocumentId(tree), "", true, 0);
            List<Entry> files = new ArrayList<>();
            List<Entry> top = children(resolver, tree, root);
            if (find(top, "gamedata", true) == null) {
                return Result.of(Result.Status.NOT_GAME_FOLDER);
            }
            for (String name : FA_FOLDERS) {
                Entry folder = find(top, name, true);
                if (folder != null) {
                    collect(resolver, tree, folder, name, files);
                }
            }

            long total = 0;
            long needed = 0;
            for (Entry file : files) {
                total += file.size;
                needed += copied(new File(part, file.path), file) ? 0 : file.size;
            }
            long room = new StatFs(home(context).getPath()).getAvailableBytes() - 256L * 1024 * 1024;
            if (needed > room) {
                return Result.noRoom(needed - Math.max(room, 0));
            }

            long done = 0;
            byte[] buffer = new byte[1 << 20];
            for (Entry file : files) {
                File out = new File(part, file.path);
                if (!copied(out, file)) {
                    copyFile(resolver, DocumentsContract.buildDocumentUriUsingTree(tree, file.id), out, buffer,
                        done, total, progress, cancelled);
                }
                done += file.size;
                progress.copied(done, total);
            }
            deleteTree(target);
            if (!part.renameTo(target)) {
                throw new IOException("couldn't rename " + part + " to " + target);
            }
            return Result.of(Result.Status.OK);
        } catch (Cancelled e) {
            return Result.of(Result.Status.CANCELLED);
        } catch (IOException | RuntimeException e) {
            return Result.failed(String.valueOf(e.getMessage()));
        }
    }

    /**
     * fa_path.lua, which FAF's init file reads, as scfa-re-setup writes it (tools/cmd/scfa-re-setup/gamefiles.go): the
     * phone's copy of Forged Alliance, and the featured mod and version of FAF's files. The game's default vault is the
     * player's Documents folder.
     */
    static void writeFaPath(File file, File fa, int version, String client) throws IOException {
        writeText(file, "fa_path = " + luaQuote(fa.getPath()) + "\nGameType = \"faf\"\nGameVersion = \"" + version
            + "\"\nClientVersion = " + luaQuote(client) + "\n");
    }

    private static String luaQuote(String text) {
        return "\"" + text.replace("\\", "\\\\").replace("\"", "\\\"") + "\"";
    }

    /** One document of the chosen tree, with its path under the target. */
    private static final class Entry {
        final String id;
        final String name;
        final boolean folder;
        final long size;
        String path;

        Entry(String id, String name, boolean folder, long size) {
            this.id = id;
            this.name = name;
            this.folder = folder;
            this.size = size;
            this.path = name;
        }

        Entry at(String path) {
            this.path = path;
            return this;
        }
    }

    private static final class Cancelled extends IOException {
        Cancelled() {
            super("cancelled");
        }
    }

    private static List<Entry> children(ContentResolver resolver, Uri tree, Entry folder) throws IOException {
        Uri uri = DocumentsContract.buildChildDocumentsUriUsingTree(tree, folder.id);
        String[] columns = {
            DocumentsContract.Document.COLUMN_DOCUMENT_ID,
            DocumentsContract.Document.COLUMN_DISPLAY_NAME,
            DocumentsContract.Document.COLUMN_MIME_TYPE,
            DocumentsContract.Document.COLUMN_SIZE,
        };
        List<Entry> entries = new ArrayList<>();
        try (Cursor cursor = resolver.query(uri, columns, null, null, null)) {
            if (cursor == null) {
                throw new IOException("can't list " + folder.path);
            }
            while (cursor.moveToNext()) {
                boolean isFolder = DocumentsContract.Document.MIME_TYPE_DIR.equals(cursor.getString(2));
                entries.add(new Entry(cursor.getString(0), cursor.getString(1), isFolder, cursor.isNull(3) ? 0 : cursor.getLong(3)));
            }
        }
        return entries;
    }

    /** Whether an earlier copy that was stopped got `file` in already. */
    private static boolean copied(File out, Entry file) {
        return out.isFile() && out.length() == file.size;
    }

    /** The entry named `name` in any case (Windows' names), a folder or a file as asked. */
    private static Entry find(List<Entry> entries, String name, boolean folder) {
        for (Entry entry : entries) {
            if (entry.folder == folder && entry.name.equalsIgnoreCase(name)) {
                return entry;
            }
        }
        return null;
    }

    /** The files below `folder`, at any depth, under `path` (the folder's name in lower case). */
    private static void collect(ContentResolver resolver, Uri tree, Entry folder, String path, List<Entry> files) throws IOException {
        for (Entry entry : children(resolver, tree, folder)) {
            String below = path + "/" + entry.name;
            if (entry.folder) {
                collect(resolver, tree, entry, below, files);
            } else {
                files.add(entry.at(below));
            }
        }
    }

    private static void copyFile(ContentResolver resolver, Uri source, File out, byte[] buffer, long done, long total,
                                 Progress progress, AtomicBoolean cancelled) throws IOException {
        File folder = out.getParentFile();
        if (folder != null && !folder.isDirectory() && !folder.mkdirs()) {
            throw new IOException("can't make " + folder);
        }
        try (InputStream in = resolver.openInputStream(source); OutputStream to = new FileOutputStream(out)) {
            if (in == null) {
                throw new IOException("can't read " + out.getName());
            }
            long copied = 0;
            for (int read; (read = in.read(buffer)) > 0; ) {
                if (cancelled.get()) {
                    throw new Cancelled();
                }
                to.write(buffer, 0, read);
                copied += read;
                progress.copied(done + copied, total);
            }
        } catch (IOException e) {
            // A file cut short would count as copied the next time if its size came out right; it can't, but one
            // that failed is removed all the same.
            if (!out.delete() && out.exists()) {
                e.addSuppressed(new IOException("couldn't remove " + out));
            }
            throw e;
        }
    }

    private static void copyAssets(AssetManager assets, String path, File to) throws IOException {
        String[] names = assets.list(path);
        if (names == null || names.length == 0) {
            try (InputStream in = assets.open(path); OutputStream out = new FileOutputStream(to)) {
                byte[] buffer = new byte[64 * 1024];
                for (int read; (read = in.read(buffer)) > 0; ) {
                    out.write(buffer, 0, read);
                }
            }
            return;
        }
        if (!to.isDirectory() && !to.mkdirs()) {
            throw new IOException("can't make " + to);
        }
        for (String name : names) {
            copyAssets(assets, path + "/" + name, new File(to, name));
        }
    }

    static void deleteTree(File file) {
        File[] children = file.listFiles();
        if (children != null) {
            for (File child : children) {
                deleteTree(child);
            }
        }
        // A folder still holding what couldn't go stays; its rename over it then fails and says so.
        file.delete();
    }

    private static String readText(File file) throws IOException {
        try (InputStream in = new java.io.FileInputStream(file)) {
            return readAll(in);
        }
    }

    /** The file's text, empty when there is no such file or it can't be read. */
    static String readTextOrEmpty(File file) {
        try {
            return file.isFile() ? readText(file) : "";
        } catch (IOException e) {
            return "";
        }
    }

    private static String readAll(InputStream in) throws IOException {
        StringBuilder text = new StringBuilder();
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(in, StandardCharsets.UTF_8))) {
            for (String line; (line = reader.readLine()) != null; ) {
                text.append(line).append('\n');
            }
        }
        return text.toString().trim();
    }

    static void writeText(File file, String text) throws IOException {
        writeBytes(file, text.getBytes(StandardCharsets.UTF_8));
    }

    static void writeBytes(File file, byte[] bytes) throws IOException {
        try (OutputStream out = new FileOutputStream(file)) {
            out.write(bytes);
        }
    }

    static void makeFolder(File folder) throws IOException {
        if (!folder.isDirectory() && !folder.mkdirs()) {
            throw new IOException("can't make " + folder);
        }
    }
}

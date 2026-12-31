package io.github.visions85.megamannesremix;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.ActivityNotFoundException;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.res.AssetManager;
import android.database.Cursor;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.provider.OpenableColumns;
import android.util.Log;
import android.view.View;
import android.view.ViewGroup;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.widget.RelativeLayout;
import android.widget.TextView;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import org.libsdl.app.SDLActivity;

/** SDL's activity with the app's folder set up and Android's file pickers (docs/ANDROID.md). */
public class GameActivity extends SDLActivity {
    private static final String TAG = "MegaManNESRemix";
    private static final int PICK = 0x6d6d;
    private static final int DEPTH = 6;                       // as deep as the game itself looks (mm6_versions.c)
    private static final long MOST = 1L << 30;                // a folder larger than this is not one of the games
    private static final int MOST_FILES = 20000;

    private final Object lock = new Object();
    private boolean waiting;
    private Uri answer;
    private TextView sign;

    /** Everything the game reads and writes: the app's folder on the shared storage, which a computer can see over USB. */
    static File base(Context c) {
        File f = c.getExternalFilesDir(null);
        return f != null ? f : c.getFilesDir();
    }

    @Override
    protected String[] getLibraries() {
        return new String[] {"SDL2", "main"};
    }

    private boolean debug() { return (getApplicationInfo().flags & ApplicationInfo.FLAG_DEBUGGABLE) != 0; }

    /** A debug build takes the program's options, and environment variables: adb shell am start -n .../.GameActivity --esa args "--tcp,4400" --esa env "A=1,B=2" */
    @Override
    protected String[] getArguments() {
        String[] args = debug() ? getIntent().getStringArrayExtra("args") : null;
        return args != null ? args : new String[0];
    }

    @Override
    protected void onCreate(Bundle saved) {
        File base = base(this);
        try {
            unpack(base);
        } catch (Exception e) {
            Log.e(TAG, "the app's files could not be unpacked", e);
        }
        super.onCreate(saved);
        if (!mBrokenLibraries) {
            // By SDL's own call: where ARM code is translated, Java's environment is not the program's. The program starts later.
            nativeSetenv("MM6_BASE_DIR", base.getAbsolutePath());
            nativeSetenv("TMPDIR", getCacheDir().getAbsolutePath());
            nativeSetenv("HOME", base.getAbsolutePath());
            String[] more = debug() ? getIntent().getStringArrayExtra("env") : null;
            if (more != null) for (String e : more) nativeSetenv(e.substring(0, e.indexOf('=')), e.substring(e.indexOf('=') + 1));
        }
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (mLayout != null) {
            sign = new TextView(this);
            sign.setText(R.string.loading);
            sign.setTextColor(0xFFB8B8B8);
            sign.setTextSize(20);
            RelativeLayout.LayoutParams p = new RelativeLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
            p.addRule(RelativeLayout.CENTER_IN_PARENT);
            mLayout.addView(sign, p);
        }
    }

    /** The engine says when there is nothing to see (cyc_sdl.c android_loading). */
    @Override
    protected boolean onUnhandledMessage(int command, Object param) {
        if (command != COMMAND_USER + 1) return super.onUnhandledMessage(command, param);
        if (sign != null) sign.setVisibility(((Integer) param) != 0 ? View.VISIBLE : View.GONE);
        return true;
    }

    /** A dialog or another app brings the system's bars back: away with them again. */
    @Override
    public void onWindowFocusChanged(boolean has) {
        super.onWindowFocusChanged(has);
        if (!has) return;
        if (Build.VERSION.SDK_INT >= 30) {
            WindowInsetsController c = getWindow().getInsetsController();
            if (c == null) return;
            c.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
            c.hide(WindowInsets.Type.systemBars());
        } else {
            getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
        }
    }

    /** The program starts once per process: its state is not made to be used twice. */
    @Override
    protected void onDestroy() {
        synchronized (lock) { waiting = false; lock.notifyAll(); }
        super.onDestroy();
        System.exit(0);
    }

    // ---- the files that come with the app ----

    private void unpack(File base) throws Exception {
        PackageInfo info = getPackageManager().getPackageInfo(getPackageName(), 0);
        String now = info.versionCode + " " + info.lastUpdateTime;
        File stamp = new File(getFilesDir(), "unpacked");
        if (now.equals(read(stamp)) && new File(base, "assets").isDirectory()) return;
        remove(new File(base, "assets"));
        remove(new File(base, "mods/packages"));
        copyAssets(getAssets(), "data", base);
        for (String dir : new String[] {"roms", "saves"}) new File(base, dir).mkdirs();
        try (FileOutputStream out = new FileOutputStream(stamp)) { out.write(now.getBytes("UTF-8")); }
    }

    private static String read(File f) {
        try (InputStream in = new FileInputStream(f)) {
            byte[] b = new byte[200];
            int n = in.read(b);
            return n > 0 ? new String(b, 0, n, "UTF-8") : "";
        } catch (IOException e) {
            return "";
        }
    }

    private static void copyAssets(AssetManager am, String from, File to) throws IOException {
        String[] names = am.list(from);
        if (names == null || names.length == 0) {
            try (InputStream in = am.open(from)) { copy(in, to); }
            return;
        }
        if (!to.isDirectory() && !to.mkdirs()) throw new IOException("cannot create " + to);
        for (String name : names) copyAssets(am, from + "/" + name, new File(to, name));
    }

    private static long copy(InputStream in, File to) throws IOException {
        long all = 0;
        try (OutputStream out = new FileOutputStream(to)) {
            byte[] b = new byte[1 << 16];
            for (int n; (n = in.read(b)) > 0; all += n) out.write(b, 0, n);
        }
        return all;
    }

    static void remove(File f) {
        File[] in = f.listFiles();
        if (in != null) for (File x : in) remove(x);
        f.delete();
    }

    // ---- the network (mm6_android.c, for mm6_update.c and mm6_bug_post.c) ----

    /** Called on a thread of the program that may wait: what an https address answers, at most 64 KB of it, or null. */
    public String fetch(String url) {
        HttpURLConnection c = null;
        try {
            c = (HttpURLConnection) new URL(url).openConnection();
            c.setConnectTimeout(10000);
            c.setReadTimeout(10000);
            c.setRequestProperty("User-Agent", TAG);          // Android's own names the phone
            if (c.getResponseCode() != 200) return null;
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] part = new byte[8192];
            try (InputStream in = c.getInputStream()) {
                for (int n; out.size() < 1 << 16 && (n = in.read(part)) > 0; ) out.write(part, 0, n);
            }
            return out.toString("UTF-8");
        } catch (Exception e) {                               // no network, mostly
            Log.i(TAG, "no answer from " + url + ": " + e);
            return null;
        } finally {
            if (c != null) c.disconnect();
        }
    }

    private HttpURLConnection load;
    private InputStream loadIn;
    private OutputStream loadOut;

    /** Called on a thread of the program that may wait, piece by piece: (url, path) begins, (null, null) goes on, (null, "") gives up.
     *  1: more to come, 0: all there, -404: the server has no such file, -1: no luck. */
    public int download(String url, String path) {
        int r = -1;
        try {
            if (url != null) {
                load = (HttpURLConnection) new URL(url).openConnection();   // (follows GitHub's redirect, https to https)
                load.setConnectTimeout(20000);
                load.setReadTimeout(30000);
                load.setRequestProperty("User-Agent", TAG);
                int status = load.getResponseCode();
                if (status == 200) {
                    loadIn = load.getInputStream();
                    loadOut = new FileOutputStream(path);
                    return 1;
                }
                r = status == 404 ? -404 : -1;
            } else if (path == null) {
                byte[] b = new byte[1 << 16];
                int n = loadIn.read(b);
                if (n >= 0) { loadOut.write(b, 0, n); return 1; }
                loadOut.close();
                r = 0;
            }
        } catch (Exception e) {
            Log.i(TAG, "the download ended: " + e);
        }
        try { if (loadOut != null) loadOut.close(); } catch (IOException e) { r = -1; }
        if (load != null) load.disconnect();
        load = null; loadIn = null; loadOut = null;
        return r;
    }

    /** Android's own installer for an .apk below the app's folder. It asks the player, compares the keys, and offers to open the new version. */
    public int install(String path, String unused) {
        try {
            File f = new File(path).getCanonicalFile();
            String id = f.getPath().substring(base(this).getCanonicalPath().length());
            Intent i = new Intent(Intent.ACTION_VIEW);
            i.setDataAndType(DocumentsContract.buildDocumentUri(getPackageName() + ".files", id), "application/vnd.android.package-archive");
            i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_ACTIVITY_NEW_TASK);
            startActivity(i);
            return 0;
        } catch (Exception e) {
            Log.e(TAG, "the installer did not open", e);
            return -1;
        }
    }

    /** Called on a thread of the program that may wait: posts a ZIP. "200 " and the answer's first line, or null without an answer. */
    public String post(String url, String zip) {
        HttpURLConnection c = null;
        try {
            File from = new File(zip);
            c = (HttpURLConnection) new URL(url).openConnection();
            c.setConnectTimeout(20000);
            c.setReadTimeout(60000);
            c.setInstanceFollowRedirects(false);
            c.setRequestMethod("POST");
            c.setDoOutput(true);
            c.setFixedLengthStreamingMode(from.length());
            c.setRequestProperty("Content-Type", "application/zip");
            c.setRequestProperty("User-Agent", TAG);          // Android's own names the phone
            try (InputStream in = new FileInputStream(from); OutputStream out = c.getOutputStream()) {
                byte[] b = new byte[1 << 16];
                for (int n; (n = in.read(b)) > 0; ) out.write(b, 0, n);
            }
            int status = c.getResponseCode();
            if (status != 200) return String.valueOf(status);
            byte[] text = new byte[100];
            int all = 0;
            try (InputStream in = c.getInputStream()) {
                for (int n; all < text.length && (n = in.read(text, all, text.length - all)) > 0; ) all += n;
            }
            return status + " " + new String(text, 0, all, "UTF-8").trim();
        } catch (Exception e) {                               // no network, mostly
            Log.i(TAG, "nothing sent to " + url + ": " + e);
            return null;
        } finally {
            if (c != null) c.disconnect();
        }
    }

    // ---- the pickers (mm6_android.c) ----

    /** Called on the game's thread, which waits: the path of a copy of what the player picked, or null. */
    public String pick(final boolean folder, String title) {
        synchronized (lock) { waiting = true; answer = null; }
        runOnUiThread(new Runnable() {
            @Override public void run() {
                Intent i = new Intent(folder ? Intent.ACTION_OPEN_DOCUMENT_TREE : Intent.ACTION_OPEN_DOCUMENT);
                if (!folder) i.addCategory(Intent.CATEGORY_OPENABLE).setType("*/*");
                try {
                    startActivityForResult(i, PICK);
                } catch (ActivityNotFoundException e) {
                    tell("This device has no app to pick files with. Install one, such as Files by Google.");
                    done(null);
                }
            }
        });
        Uri uri;
        synchronized (lock) {
            while (waiting) try { lock.wait(); } catch (InterruptedException e) { return null; }
            uri = answer;
        }
        if (uri == null) return null;
        final AlertDialog[] wait = new AlertDialog[1];
        runOnUiThread(new Runnable() {
            @Override public void run() {
                if (!isFinishing()) wait[0] = new AlertDialog.Builder(GameActivity.this).setMessage("Copying the game\u2026").setCancelable(false).show();
            }
        });
        try {
            File picked = new File(base(this), "picked");
            remove(picked);
            if (!picked.mkdirs()) throw new IOException("cannot create " + picked);
            if (!folder) {
                File to = new File(picked, clean(nameOf(uri)));
                try (InputStream in = getContentResolver().openInputStream(uri)) { copy(in, to); }
                return to.getAbsolutePath();
            }
            File to = new File(picked, "game");
            copyTree(uri, DocumentsContract.getTreeDocumentId(uri), to, 0, new long[2]);
            return to.getAbsolutePath();
        } catch (Exception e) {
            Log.e(TAG, "copy failed", e);
            tell("Copying failed: " + (e.getMessage() != null ? e.getMessage() : e.toString()));
            return null;
        } finally {
            runOnUiThread(new Runnable() {
                @Override public void run() { if (wait[0] != null) wait[0].dismiss(); }
            });
        }
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        if (request == PICK) done(result == Activity.RESULT_OK && data != null ? data.getData() : null);
        else super.onActivityResult(request, result, data);
    }

    private void done(Uri uri) {
        synchronized (lock) { answer = uri; waiting = false; lock.notifyAll(); }
    }

    private void tell(final String text) {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                if (!isFinishing()) new AlertDialog.Builder(GameActivity.this).setMessage(text).setPositiveButton(android.R.string.ok, null).show();
            }
        });
    }

    private String nameOf(Uri uri) {
        try (Cursor c = getContentResolver().query(uri, new String[] {OpenableColumns.DISPLAY_NAME}, null, null, null)) {
            if (c != null && c.moveToFirst() && c.getString(0) != null) return c.getString(0);
        } catch (Exception e) {
            Log.w(TAG, "no name for " + uri, e);
        }
        return "game.nes";
    }

    private static String clean(String name) {
        String s = name.replaceAll("[/\\\\:*?\"<>|\\p{Cntrl}]", "_");
        return s.isEmpty() || s.equals(".") || s.equals("..") ? "_" : s;
    }

    /** sum: bytes and files so far. */
    private void copyTree(Uri tree, String id, File to, int depth, long[] sum) throws IOException {
        if (!to.isDirectory() && !to.mkdirs()) throw new IOException("cannot create " + to.getName());
        String[] want = {Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE, Document.COLUMN_SIZE};
        try (Cursor c = getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree, id), want, null, null, null)) {
            while (c != null && c.moveToNext()) {
                String child = c.getString(0);
                File at = new File(to, clean(c.getString(1) != null ? c.getString(1) : "file" + sum[1]));
                if (Document.MIME_TYPE_DIR.equals(c.getString(2))) {
                    if (depth < DEPTH) copyTree(tree, child, at, depth + 1, sum);
                    continue;
                }
                if (sum[0] + c.getLong(3) > MOST || ++sum[1] > MOST_FILES)
                    throw new IOException("this folder holds too much. Pick the folder of the game itself.");
                try (InputStream in = getContentResolver().openInputStream(DocumentsContract.buildDocumentUriUsingTree(tree, child))) {
                    sum[0] += copy(in, at);
                }
            }
        }
    }
}

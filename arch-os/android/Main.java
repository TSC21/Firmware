package org.px4.archos;

import android.app.Activity;
import android.content.res.AssetManager;
import android.os.Bundle;
import android.util.Log;
import java.io.*;
import java.nio.file.Files;

/** The simulation is this app: its native code owns a px4, which the app brings along as libpx4.so */
public class Main extends Activity {
	static { System.loadLibrary("simulation"); }
	static native int fly(String px4, String etc, String folder, String path, String output, int seconds);

	/** An app has its files in the package. px4 wants a folder */
	private static void unpack(AssetManager assets, String name, File to) throws IOException {
		String[] children = assets.list(name);
		if (children.length > 0) { to.mkdirs(); for (String child : children) { unpack(assets, name + "/" + child, new File(to, child)); } }
		else { try (InputStream in = assets.open(name)) { Files.copy(in, to.toPath(), java.nio.file.StandardCopyOption.REPLACE_EXISTING); } }
	}

	@Override protected void onCreate(Bundle state) {
		super.onCreate(state);
		new Thread(() -> {
			try {
				File files = getFilesDir();
				unpack(getAssets(), "etc", new File(files, "etc")); unpack(getAssets(), "bin", new File(files, "bin"));
				String px4 = getApplicationInfo().nativeLibraryDir + "/libpx4.so"; File output = new File(files, "output");
				Log.i("px4app", "px4 is " + px4);
				// What the rules of Android 10 forbid: the same program from a folder that the app can write to
				File copy = new File(files, "px4-copy"); Files.copy(new File(px4).toPath(), copy.toPath(), java.nio.file.StandardCopyOption.REPLACE_EXISTING); copy.setExecutable(true);
				Log.i("px4app", "RESULT copy in the app's folder: " + fly(copy.getPath(), files + "/etc", files + "/work-copy", files + "/bin", output.getPath(), 0)); log(output);
				for (int i = 0; i < 3; i++) { long t = System.currentTimeMillis(); Log.i("px4app", "RESULT flight " + i + ": " + fly(px4, files + "/etc", files + "/work", files + "/bin", output.getPath(), 0) + ", " + (System.currentTimeMillis() - t) + " ms"); log(output); logErrors(new File(files, "work/px4.log")); }
				Log.i("px4app", "RESULT waiting"); fly(px4, files + "/etc", files + "/work", files + "/bin", output.getPath(), 600);
			} catch (Exception e) { Log.e("px4app", "RESULT exception", e); }
		}).start();
	}

	private static void logErrors(File file) throws IOException { for (String line : Files.readAllLines(file.toPath())) { if (line.contains("ERROR")) { Log.i("px4app", "px4: " + line); } } }
	private static void log(File file) throws IOException { for (String line : Files.readAllLines(file.toPath())) { Log.i("px4app", line); } }
}

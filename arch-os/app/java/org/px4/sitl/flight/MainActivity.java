package org.px4.sitl.flight;

import android.app.Activity;
import android.content.Context;
import android.content.res.AssetManager;
import android.graphics.*;
import android.os.Bundle;
import android.util.Log;
import android.view.*;
import android.widget.*;
import java.io.*;
import java.nio.file.*;

public class MainActivity extends Activity {
	static { System.loadLibrary("flight"); }
	static native void start(String px4, String etc, String folder, String bin);
	static native void stop();
	static native void takeOff();
	static native void land();
	static native void goTo(float north, float east);
	static native String text();
	static native void state(float[] to);

	private final float[] state = new float[16];
	private TextView status;
	private Button takeOff, land;
	private String logged = "";

	@Override protected void onCreate(Bundle saved) {
		super.onCreate(saved);
		FrameLayout all = new FrameLayout(this);
		all.addView(new Side(this));
		LinearLayout column = new LinearLayout(this); column.setOrientation(LinearLayout.VERTICAL); column.setPadding(48, 120, 48, 90);
		status = new TextView(this); status.setTextSize(20); status.setTextColor(Color.DKGRAY); column.addView(status);
		column.addView(new View(this), new LinearLayout.LayoutParams(1, 0, 1));
		LinearLayout row = new LinearLayout(this); LinearLayout.LayoutParams half = new LinearLayout.LayoutParams(0, -2, 1);
		takeOff = new Button(this); takeOff.setText("Take off"); takeOff.setOnClickListener(v -> takeOff()); row.addView(takeOff, half);
		land = new Button(this); land.setText("Land"); land.setOnClickListener(v -> land()); row.addView(land, half);
		column.addView(row); all.addView(column); setContentView(all);
		new Thread(() -> {
			try {
				File files = getFilesDir(), done = new File(files, "unpacked");
				if (!done.exists()) { unpack(getAssets(), "etc", new File(files, "etc")); unpack(getAssets(), "bin", new File(files, "bin")); done.createNewFile(); }
				start(getApplicationInfo().nativeLibraryDir + "/libpx4.so", files + "/etc", files + "/vehicle", files + "/bin");
			} catch (IOException e) { Log.e("flight", "unpack", e); }
		}).start();
		update();
	}

	@Override protected void onDestroy() { super.onDestroy(); stop(); }

	private void update() {
		state(state);
		String text = text(), line = text + String.format("\n%.1f m   %.1f s   %.1fx", state[11], state[12], state[13]);
		status.setText(line); takeOff.setEnabled(state[14] > 0); land.setEnabled(state[15] > 0);
		if (!text.equals(logged)) { logged = text; Log.i("flight", String.format("%.1f s: %s", state[12], text)); }
		status.postDelayed(this::update, 100);
	}

	private static void unpack(AssetManager assets, String name, File to) throws IOException {
		String[] children = assets.list(name);
		if (children.length > 0) { to.mkdirs(); for (String child : children) { unpack(assets, name + "/" + child, new File(to, child)); } }
		else { try (InputStream in = assets.open(name)) { Files.copy(in, to.toPath(), StandardCopyOption.REPLACE_EXISTING); } }
	}

	/** From the side, for the first recording only */
	private class Side extends View {
		private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
		Side(Context context) { super(context); }
		@Override protected void onDraw(Canvas canvas) {
			float w = getWidth(), h = getHeight(), m = w / 6, ground = h * 0.7f; canvas.drawColor(0xffdfe9f1);
			paint.setColor(0xffc9d3da); canvas.drawRect(0, ground, w, h, paint);
			canvas.translate(w / 2 + state[1] * m, ground + state[2] * m - 0.1f * m); canvas.rotate((float) Math.toDegrees(2 * state[4]));
			paint.setColor(0xff2b3440); paint.setStrokeWidth(0.05f * m); canvas.drawLine(-0.3f * m, 0, 0.3f * m, 0, paint);
			paint.setColor(0xfff0643c); canvas.drawLine(0.12f * m, -0.06f * m, 0.38f * m, -0.06f * m, paint); canvas.drawLine(-0.38f * m, -0.06f * m, -0.12f * m, -0.06f * m, paint);
			postInvalidateOnAnimation();
		}
		@Override public boolean onTouchEvent(MotionEvent e) { if (e.getAction() == MotionEvent.ACTION_UP) { goTo(0, (e.getX() - getWidth() / 2f) / (getWidth() / 6f)); } return true; }
	}
}

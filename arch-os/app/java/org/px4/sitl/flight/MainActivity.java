package org.px4.sitl.flight;

import android.app.Activity;
import android.content.res.AssetManager;
import android.content.res.ColorStateList;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.RippleDrawable;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.util.Log;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowInsets;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;
import java.util.Locale;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

import javax.microedition.khronos.egl.EGL10;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.egl.EGLDisplay;
import javax.microedition.khronos.opengles.GL10;

/** The picture of the flight, PX4's status above it, and two buttons. PX4 and the simulation are native code */
public class MainActivity extends Activity {
	static { System.loadLibrary("flight"); }

	static native void start(String px4, String etc, String folder, String bin);
	static native void stop();
	static native void takeOff();
	static native void land();
	static native String status(float[] numbers);
	static native void sceneBegins();
	static native void sceneChanges(int width, int height);
	static native void sceneDraws();
	static native void sceneTapped(float x, float y);

	private static final int INK = 0xff1f2b37, FAINT = 0xff5d6f7d, TEAL = 0xff0b8a8c;

	private final float[] numbers = new float[7];
	private GLSurfaceView scene;
	private View curtain; // before the scene, until it has a picture
	private ScheduledExecutorService clock;
	private TextView mode, height, time, hint, takeOff, land;
	private String logged = "";
	private boolean flown;
	private volatile int pictures;
	private long counted = System.nanoTime();

	@Override protected void onCreate(Bundle saved) {
		super.onCreate(saved);
		scene = makeScene();
		curtain = new View(this);
		curtain.setBackgroundColor(getColor(R.color.sky));
		LinearLayout above = column();
		TextView where = text(13.5f, 600, TEAL, "PX4 runs inside this app");
		mode = text(29, 600, INK, "");
		height = text(21, 500, INK, "");
		time = text(21, 500, INK, "");
		height.setFontFeatureSettings("tnum");
		time.setFontFeatureSettings("tnum");
		LinearLayout values = new LinearLayout(this);
		values.addView(value("Height", height), new LinearLayout.LayoutParams(dp(112), -2));
		values.addView(value("Simulated time", time));
		above.addView(where);
		above.addView(mode, spaced(2));
		above.addView(values, spaced(8));

		hint = text(14.5f, 500, FAINT, "");
		hint.setGravity(Gravity.CENTER);
		takeOff = button("Take off", TEAL, 0xffffffff, v -> takeOff());
		land = button("Land", 0xfff7f9fa, INK, v -> land());
		LinearLayout buttons = new LinearLayout(this);
		LinearLayout.LayoutParams left = new LinearLayout.LayoutParams(0, dp(56), 1), right = new LinearLayout.LayoutParams(0, dp(56), 1);
		right.leftMargin = dp(14);
		buttons.addView(takeOff, left);
		buttons.addView(land, right);

		LinearLayout all = column();
		all.setClipToPadding(false);
		buttons.setClipToPadding(false);
		buttons.setClipChildren(false);
		all.addView(above);
		all.addView(new View(this), new LinearLayout.LayoutParams(1, 0, 1));
		all.addView(hint, new LinearLayout.LayoutParams(-1, -2));
		all.addView(buttons, spaced(12));
		all.setOnApplyWindowInsetsListener((view, insets) -> {
			android.graphics.Insets bars = insets.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
			view.setPadding(dp(24) + bars.left, dp(14) + bars.top, dp(24) + bars.right, dp(18) + bars.bottom);
			return insets;
		});

		FrameLayout both = new FrameLayout(this);
		both.addView(scene);
		both.addView(curtain);
		both.addView(all);
		setContentView(both);
		update();
		buttons.postDelayed(() -> { where(takeOff); where(land); }, 500);
	}

	@Override protected void onResume() { super.onResume(); scene.onResume(); }
	@Override protected void onPause() { super.onPause(); scene.onPause(); }
	@Override protected void onDestroy() {
		super.onDestroy();
		if (clock != null) { clock.shutdownNow(); }
		stop();
	}
	@Override public void onBackPressed() { finish(); } // and with it the flight

	/** px4 is a program in the app's package, and its scripts have to be files */
	private synchronized void startFlight() {
		File files = getFilesDir(), unpacked = new File(files, "unpacked");
		try {
			if (!unpacked.exists()) {
				unpack(getAssets(), "etc", new File(files, "etc"));
				unpack(getAssets(), "bin", new File(files, "bin"));
				unpacked.createNewFile();
			}
			start(getApplicationInfo().nativeLibraryDir + "/libpx4.so", files + "/etc", files + "/vehicle", files + "/bin");
		} catch (IOException error) {
			Log.e("flight", "PX4's files", error);
		}
	}

	private static void unpack(AssetManager assets, String name, File to) throws IOException {
		String[] children = assets.list(name);
		if (children.length == 0) {
			try (InputStream in = assets.open(name)) { Files.copy(in, to.toPath(), StandardCopyOption.REPLACE_EXISTING); }
			return;
		}
		to.mkdirs();
		for (String child : children) { unpack(assets, name + "/" + child, new File(to, child)); }
	}

	private void update() {
		String text = status(numbers);
		boolean canTakeOff = numbers[3] > 0, inTheAir = numbers[4] > 0, canGo = numbers[5] > 0;
		mode.setText(text);
		height.setText(String.format(Locale.US, "%.1f m", Math.max(numbers[0], 0)));
		time.setText(String.format(Locale.US, "%.1f s", numbers[1]));
		flown |= inTheAir;
		if (canGo) {
			hint.setText("Tap the ground to fly there");
		} else if (canTakeOff && !flown) {
			hint.setText(String.format(Locale.US, "PX4 was ready %.1f s after its start", numbers[2]));
		} else {
			hint.setText(numbers[1] > 0 && numbers[2] == 0 ? "Faster than reality until PX4 is ready" : "");
		}
		enable(takeOff, canTakeOff);
		enable(land, inTheAir);
		if (!text.equals(logged)) {
			logged = text;
			Log.i("flight", String.format(Locale.US, "%.1f s: %s, ready after %.2f s", numbers[1], text, numbers[2]));
		}
		double seconds = (System.nanoTime() - counted) * 1e-9;
		if (seconds > 2) {
			Log.i("flight", String.format(Locale.US, "%.1f pictures per second, the simulation runs at %.2f of reality", pictures / seconds, numbers[6]));
			counted = System.nanoTime();
			pictures = 0;
		}
		mode.postDelayed(this::update, 80);
	}

	private GLSurfaceView makeScene() {
		GLSurfaceView view = new GLSurfaceView(this) {
			@Override public boolean onTouchEvent(MotionEvent event) {
				float x = event.getX(), y = event.getY();
				if (event.getAction() == MotionEvent.ACTION_DOWN) { queueEvent(() -> sceneTapped(x, y)); }
				return true;
			}
		};
		view.setEGLContextClientVersion(3);
		view.setEGLConfigChooser(this::smooth);
		view.setRenderer(new GLSurfaceView.Renderer() {
			@Override public void onSurfaceCreated(GL10 gl, EGLConfig config) { sceneBegins(); }
			@Override public void onSurfaceChanged(GL10 gl, int width, int height) { sceneChanges(width, height); }
			@Override public void onDrawFrame(GL10 gl) {
				sceneDraws();
				if (!drawn) { runOnUiThread(MainActivity.this::sceneIsThere); }
				drawn = true;
				pictures++;
			}
			private boolean drawn;
		});
		int each = getResources().getInteger(R.integer.picture_ms);
		if (each > 0) {
			view.setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);
			clock = Executors.newSingleThreadScheduledExecutor();
			clock.scheduleAtFixedRate(view::requestRender, 0, each, TimeUnit.MILLISECONDS);
		}
		return view;
	}

	private void sceneIsThere() {
		curtain.animate().alpha(0f).setDuration(300).withEndAction(() -> curtain.setVisibility(View.GONE));
		new Thread(this::startFlight).start();
	}

	/** Several samples for each pixel, for smooth edges, where the graphics has that */
	private EGLConfig smooth(EGL10 egl, EGLDisplay display) {
		for (int samples : new int[] {getResources().getInteger(R.integer.samples), 0}) {
			int[] wanted = {EGL10.EGL_RED_SIZE, 8, EGL10.EGL_GREEN_SIZE, 8, EGL10.EGL_BLUE_SIZE, 8, EGL10.EGL_DEPTH_SIZE, 24, EGL10.EGL_RENDERABLE_TYPE, 0x40, EGL10.EGL_SAMPLES, samples, EGL10.EGL_NONE};
			EGLConfig[] found = new EGLConfig[1];
			int[] count = new int[1];
			if (egl.eglChooseConfig(display, wanted, found, 1, count) && count[0] > 0) { return found[0]; }
		}
		throw new IllegalStateException("no OpenGL ES 3");
	}

	/** For a test that taps: the middle of a button on the display */
	private static void where(TextView button) {
		int[] corner = new int[2];
		button.getLocationOnScreen(corner);
		Log.i("flight", String.format(Locale.US, "button %s at %d %d", button.getText(), corner[0] + button.getWidth() / 2, corner[1] + button.getHeight() / 2));
	}

	private int dp(float value) { return Math.round(value * getResources().getDisplayMetrics().density); }

	private LinearLayout column() {
		LinearLayout column = new LinearLayout(this);
		column.setOrientation(LinearLayout.VERTICAL);
		return column;
	}

	private LinearLayout.LayoutParams spaced(int above) {
		LinearLayout.LayoutParams layout = new LinearLayout.LayoutParams(-1, -2);
		layout.topMargin = dp(above);
		return layout;
	}

	private TextView text(float size, int weight, int colour, String text) {
		TextView view = new TextView(this);
		view.setTextSize(size);
		view.setTypeface(Typeface.create(Typeface.DEFAULT, weight, false));
		view.setTextColor(colour);
		view.setText(text);
		return view;
	}

	private LinearLayout value(String name, TextView value) {
		LinearLayout column = column();
		column.addView(text(13.5f, 500, FAINT, name));
		column.addView(value);
		return column;
	}

	private TextView button(String label, int colour, int ink, View.OnClickListener action) {
		TextView button = text(18, 600, ink, label);
		GradientDrawable shape = new GradientDrawable();
		shape.setColor(colour);
		shape.setCornerRadius(dp(28));
		button.setBackground(new RippleDrawable(ColorStateList.valueOf(ink & 0x40ffffff), shape, null));
		button.setGravity(Gravity.CENTER);
		button.setElevation(dp(3));
		button.setOnClickListener(action);
		return button;
	}

	private static void enable(TextView button, boolean enabled) {
		if (button.isEnabled() == enabled && button.getAlpha() == (enabled ? 1f : 0.45f)) { return; }
		button.setEnabled(enabled);
		button.setAlpha(enabled ? 1f : 0.45f);
	}
}

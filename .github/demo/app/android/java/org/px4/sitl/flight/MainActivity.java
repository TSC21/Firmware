package org.px4.sitl.flight;

import android.app.Activity;
import android.content.ComponentName;
import android.content.Intent;
import android.content.ServiceConnection;
import android.content.res.AssetManager;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.opengl.GLSurfaceView;
import android.os.Build;
import android.os.Bundle;
import android.os.IBinder;
import android.os.Parcel;
import android.os.ParcelFileDescriptor;
import android.os.RemoteException;
import android.util.Log;
import android.util.TypedValue;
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

/** The simulator: the picture of the flight and what PX4 says about it. PX4 runs in Px4Service, and a ground station commands it */
public class MainActivity extends Activity {
	static { System.loadLibrary("flight"); }

	static native int start();
	static native void stop();
	static native String status(float[] numbers);
	static native void sceneBegins();
	static native void sceneChanges(int width, int height);
	static native void sceneDraws();

	private static final int INK = 0xffffffff, FAINT = 0xffeeeeee, GREEN = 0xff81c341;

	private final float[] numbers = new float[3];
	private GLSurfaceView scene;
	private View curtain; // before the scene, until it has a picture
	private ScheduledExecutorService clock;
	private TextView mode, height, time;
	private String logged = "";
	private boolean bound;
	private volatile int pictures;
	private long counted = System.nanoTime();

	@Override protected void onCreate(Bundle saved) {
		super.onCreate(saved);
		scene = makeScene();
		curtain = new View(this);
		curtain.setBackgroundColor(getColor(R.color.sky));
		LinearLayout panel = column();
		GradientDrawable surface = new GradientDrawable(GradientDrawable.Orientation.TL_BR,
			new int[] {0xfb2e3138, 0xfc282624});
		surface.setCornerRadius(dp(22));
		surface.setStroke(dp(1), 0x66ffffff);
		panel.setBackground(surface);
		panel.setPadding(dp(19), dp(16), dp(19), dp(17));

		TextView where = text(22, 600, GREEN, "Android " + Build.VERSION.RELEASE + "  ·  PX4 service");
		where.setSingleLine(true);
		where.setTypeface(getResources().getFont(R.font.robotocondensed_bold));
		mode = text(40, 700, INK, "");
		mode.setTypeface(getResources().getFont(R.font.robotocondensed_bold));
		mode.setMaxLines(1);
		mode.setAutoSizeTextTypeUniformWithConfiguration(23, 40, 1, TypedValue.COMPLEX_UNIT_SP);
		height = text(31, 600, INK, "");
		time = text(31, 600, INK, "");
		Typeface figures = getResources().getFont(R.font.ptmono_regular);
		height.setTypeface(figures);
		time.setTypeface(figures);
		LinearLayout values = new LinearLayout(this);
		values.addView(value("Height", height), new LinearLayout.LayoutParams(dp(143), -2));
		values.addView(value("Sim time", time));

		panel.addView(where);
		panel.addView(mode, new LinearLayout.LayoutParams(-1, dp(53)));
		View divider = new View(this);
		divider.setBackgroundColor(0x55ffffff);
		panel.addView(divider, new LinearLayout.LayoutParams(-1, dp(1)));
		panel.addView(values, spaced(11));

		FrameLayout both = new FrameLayout(this);
		both.addView(scene);
		both.addView(curtain);
		FrameLayout.LayoutParams card = new FrameLayout.LayoutParams(dp(343), -2);
		card.setMargins(dp(32), dp(23), 0, 0);
		both.addView(panel, card);
		setContentView(both);
		getWindow().getInsetsController().hide(WindowInsets.Type.systemBars());
		update();
	}

	@Override protected void onResume() { super.onResume(); scene.onResume(); }
	@Override protected void onPause() { super.onPause(); scene.onPause(); }
	@Override protected void onDestroy() {
		super.onDestroy();
		if (clock != null) { clock.shutdownNow(); }
		if (bound) { unbindService(px4); }
		stop();
	}
	@Override public void onBackPressed() { finish(); } // and with it the flight

	/** PX4's startup scripts have to be files */
	private void startPx4() {
		File files = getFilesDir(), unpacked = new File(files, "unpacked");
		try {
			if (!unpacked.exists()) {
				unpack(getAssets(), "etc", new File(files, "etc"));
				unpack(getAssets(), "bin", new File(files, "bin"));
				unpacked.createNewFile();
			}
			bound = bindService(new Intent(this, Px4Service.class), px4, BIND_AUTO_CREATE);
		} catch (IOException error) {
			Log.e("flight", "PX4's files", error);
		}
	}

	/** The service gets one end of a pair of sockets, the simulation has the other one */
	private final ServiceConnection px4 = new ServiceConnection() {
		@Override public void onServiceConnected(ComponentName name, IBinder service) {
			Parcel data = Parcel.obtain();
			try (ParcelFileDescriptor connection = ParcelFileDescriptor.adoptFd(start())) {
				connection.writeToParcel(data, 0);
				service.transact(IBinder.FIRST_CALL_TRANSACTION, data, null, IBinder.FLAG_ONEWAY);
			} catch (IOException | RemoteException error) {
				Log.e("flight", "PX4's service", error);
			} finally {
				data.recycle();
			}
		}
		@Override public void onServiceDisconnected(ComponentName name) { Log.i("flight", "PX4 has ended"); }
	};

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
		mode.setText(text);
		height.setText(String.format(Locale.US, "%.1f m", Math.max(numbers[0], 0)));
		time.setText(String.format(Locale.US, "%.1f s", numbers[1]));
		if (!text.equals(logged)) {
			logged = text;
			Log.i("flight", String.format(Locale.US, "%.1f s: %s", numbers[1], text));
		}
		double seconds = (System.nanoTime() - counted) * 1e-9;
		if (seconds > 2) {
			Log.i("flight", String.format(Locale.US, "%.1f pictures per second, the simulation runs at %.2f of reality", pictures / seconds, numbers[2]));
			counted = System.nanoTime();
			pictures = 0;
		}
		mode.postDelayed(this::update, 80);
	}

	private GLSurfaceView makeScene() {
		GLSurfaceView view = new GLSurfaceView(this);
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
		new Thread(this::startPx4).start();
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
		view.setIncludeFontPadding(false);
		view.setTypeface(Typeface.create(Typeface.DEFAULT, weight, false));
		view.setTextColor(colour);
		view.setText(text);
		return view;
	}

	private LinearLayout value(String name, TextView value) {
		LinearLayout column = column();
		column.addView(text(22, 500, FAINT, name));
		column.addView(value);
		return column;
	}
}

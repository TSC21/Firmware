package org.px4.sitl.wallpaper;

import android.app.Activity;
import android.app.WallpaperManager;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.LinearGradient;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Shader;
import android.os.Bundle;
import android.util.Log;

/** A sky and three rows of hills, in the colours of the app. No picture of anybody else */
public class Wallpaper extends Activity {
	@Override protected void onCreate(Bundle saved) {
		super.onCreate(saved);
		int width = 1000, height = 2222;
		Bitmap picture = Bitmap.createBitmap(width, height, Bitmap.Config.ARGB_8888);
		Canvas canvas = new Canvas(picture);
		Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
		paint.setShader(new LinearGradient(0, 0, 0, height * 0.75f, new int[] {0xff35647f, 0xff7ea6b9, 0xffe9dcc6}, new float[] {0f, 0.55f, 1f}, Shader.TileMode.CLAMP));
		canvas.drawRect(0, 0, width, height, paint);
		paint.setShader(null);
		int[] colours = {0xff9dbac6, 0xff5f8a9b, 0xff2c5468};
		for (int row = 0; row < 3; row++) {
			Path hills = new Path();
			hills.moveTo(0, height);
			for (int x = 0; x <= width; x += 5) {
				double a = x * 0.0045 * (1 + 0.25 * row) + row * 2.1;
				hills.lineTo(x, (float) (height * (0.61 + 0.09 * row) - 55 * Math.sin(a) - 26 * Math.sin(2.3 * a + 1) - 9 * Math.sin(5.1 * a)));
			}
			hills.lineTo(width, height);
			paint.setColor(colours[row]);
			canvas.drawPath(hills, paint);
		}
		try { WallpaperManager.getInstance(this).setBitmap(picture); } catch (java.io.IOException error) { Log.e("wallpaper", "not set", error); }
		finish();
	}
}

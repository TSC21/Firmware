package org.px4.sitl.flight;

import android.app.Service;
import android.content.Intent;
import android.os.Binder;
import android.os.IBinder;
import android.os.Parcel;
import android.os.ParcelFileDescriptor;

/** A process of its own for PX4, which ends with the connection to the app */
public class Px4Service extends Service {
	static { System.loadLibrary("service"); }

	static native void run(int connection, String files);

	@Override public IBinder onBind(Intent intent) {
		return new Binder() {
			@Override protected boolean onTransact(int code, Parcel data, Parcel reply, int flags) {
				ParcelFileDescriptor connection = ParcelFileDescriptor.CREATOR.createFromParcel(data);
				new Thread(() -> run(connection.detachFd(), getFilesDir().getPath()), "px4").start();
				return true;
			}
		};
	}
}

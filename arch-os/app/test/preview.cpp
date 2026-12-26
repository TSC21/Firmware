/** The pictures of the app without the app, on Linux: preview STATES WIDTH HEIGHT PICTURES_PER_SECOND FROM_S TO_S > pictures as RGB */
#include "../cpp/scene.hpp"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <vector>

int main(int argc, char **argv)
{
	if (argc < 7) { return 64; }

	const int width = atoi(argv[2]), height = atoi(argv[3]);
	const float step_s = 1.f / static_cast<float>(atof(argv[4])), from_s = static_cast<float>(atof(argv[5])),
		    to_s = static_cast<float>(atof(argv[6]));
	const EGLDisplay display = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
	const EGLint wanted[] {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_NONE}, version[] {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
	EGLConfig config;
	EGLint count = 0;

	if (!eglInitialize(display, nullptr, nullptr) || !eglChooseConfig(display, wanted, &config, 1, &count) || count == 0) { fprintf(stderr, "no EGL\n"); return 1; }

	eglBindAPI(EGL_OPENGL_ES_API);
	eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, eglCreateContext(display, config, EGL_NO_CONTEXT, version));
	fprintf(stderr, "%s\n", glGetString(GL_RENDERER));

	const int samples = getenv("SAMPLES") ? atoi(getenv("SAMPLES")) : 4;
	GLuint frame[2], buffer[3];
	glGenFramebuffers(2, frame);
	glGenRenderbuffers(3, buffer);

	for (int i = 0; i < 3; i++) { // 0 and 1: with four samples for each pixel. 2: the picture
		glBindRenderbuffer(GL_RENDERBUFFER, buffer[i]);
		glRenderbufferStorageMultisample(GL_RENDERBUFFER, i < 2 ? samples : 0, i == 1 ? GL_DEPTH_COMPONENT24 : GL_RGBA8, width, height);
		glBindFramebuffer(GL_FRAMEBUFFER, frame[i / 2]);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, i == 1 ? GL_DEPTH_ATTACHMENT : GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, buffer[i]);
	}

	Scene scene;
	scene.resize(width, height);
	std::vector<unsigned char> pixels(static_cast<size_t>(width) * height * 4), row(static_cast<size_t>(width) * 3);
	FILE *states = fopen(argv[1], "r");
	char line[400];
	float next_s = 0.f;
	double drawing_s = 0.;
	int pictures = 0;

	while (states && fgets(line, sizeof(line), states)) {
		float north, east, now_s, value[13];
		int in_the_air;

		if (sscanf(line, "target %f %f", &north, &east) == 2) { scene.show_target(north, east); }

		if (sscanf(line, "state %f %d %f %f %f %f %f %f %f %f %f %f %f %f %f", &now_s, &in_the_air, &value[0], &value[1], &value[2], &value[3],
			   &value[4], &value[5], &value[6], &value[7], &value[8], &value[9],
			   &value[10], &value[11], &value[12]) != 15 || now_s < next_s) { continue; }

		if (now_s > to_s) { break; }

		next_s = now_s + step_s * 0.5f;
		next_s = static_cast<float>(static_cast<int>(now_s / step_s) + 1) * step_s;
		Scene::Vehicle vehicle;
		vehicle.in_the_air = in_the_air;

		if (!in_the_air) { scene.hide_target(); }

		for (int i = 0; i < 3; i++) { vehicle.position_ned_m[i] = value[2 + i]; }

		for (int i = 0; i < 4; i++) { vehicle.attitude[i] = value[5 + i]; vehicle.motors[i] = value[9 + i]; }

		glBindFramebuffer(GL_FRAMEBUFFER, frame[0]);
		const auto begin = std::chrono::steady_clock::now();
		scene.draw(vehicle, step_s);
		glFinish();
		drawing_s += std::chrono::duration<double>(std::chrono::steady_clock::now() - begin).count();
		pictures++;

		if (now_s < from_s) { continue; }

		if (argc > 8 && now_s < from_s + step_s) { // which point of the ground is under this pixel?
			const bool ground = scene.ground_at(static_cast<float>(atof(argv[7])), static_cast<float>(atof(argv[8])), north, east);
			fprintf(stderr, "%s: north %.2f, east %.2f\n", ground ? "ground" : "sky", ground ? north : 0.f, ground ? east : 0.f);
		}

		glBindFramebuffer(GL_READ_FRAMEBUFFER, frame[0]);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, frame[1]);
		glBlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
		glBindFramebuffer(GL_FRAMEBUFFER, frame[1]);
		glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());

		for (int y = height - 1; y >= 0; y--) {
			for (int x = 0; x < width; x++) { memcpy(&row[x * 3], &pixels[(static_cast<size_t>(y) * width + x) * 4], 3); }

			fwrite(row.data(), 1, row.size(), stdout);
		}
	}

	fprintf(stderr, "%.1f ms for a picture, error of OpenGL: %x\n", 1e3 * drawing_s / std::max(pictures, 1), glGetError());
	return 0;
}

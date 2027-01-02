/**
 * @file scene.cpp
 *
 * World of the picture: x to the east, y up, z to the south, in metres. The camera looks to the north.
 */
#include "scene.hpp"

#ifdef __APPLE__
#include "../ios/gl_on_metal.hpp"
#else
#include <GLES3/gl3.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <string>

namespace
{
constexpr float PI = 3.14159265f;
constexpr float MOTOR[4][2] {{0.15f, 0.25f}, {-0.15f, -0.19f}, {0.15f, -0.25f}, {-0.15f, 0.19f}}; // forward, right
constexpr float ROTOR_UP = 0.064f, ROTOR_RADIUS = 0.127f, FOOT_DOWN = 0.13f;
constexpr float SHADOW_X = 0.05f, SHADOW_Z = 0.03f; // how far the shadow goes aside for each metre of height

constexpr const char *COMMON = R"(#version 300 es
precision highp float;
const vec3 ZENITH = vec3(0.021, 0.047, 0.152);
const vec3 HORIZON = vec3(0.112, 0.447, 0.579);
const vec3 HAZE = vec3(0.047, 0.195, 0.229);
const vec3 GROUND = vec3(0.021, 0.081, 0.132);
const vec3 LINE = vec3(0.144, 0.430, 0.446);
const vec3 TEAL = vec3(0.155, 0.854, 0.990);
const vec3 LIME = vec3(0.743, 1.0, 0.296);
)";

// ------------------------------------------------------------------ mathematics

using Matrix = std::array<float, 16>; // in columns, as OpenGL has it
struct Place { float x, y, z; };

Place operator+(Place a, Place b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Place operator-(Place a, Place b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Place operator*(Place a, float k) { return {a.x * k, a.y * k, a.z * k}; }
Place cross(Place a, Place b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
float dot(Place a, Place b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
Place unit(Place a) { return a * (1.f / std::max(std::sqrt(dot(a, a)), 1e-9f)); }

Matrix multiply(const Matrix &a, const Matrix &b)
{
	Matrix c{};

	for (int column = 0; column < 4; column++) {
		for (int row = 0; row < 4; row++) {
			for (int i = 0; i < 4; i++) { c[column * 4 + row] += a[i * 4 + row] * b[column * 4 + i]; }
		}
	}

	return c;
}

Place transform(const Matrix &m, Place p, float w)
{
	const auto row = [&](int i) { return m[i] * p.x + m[4 + i] * p.y + m[8 + i] * p.z + m[12 + i] * w; };
	const float divisor = w == 0.f ? 1.f : row(3);
	return {row(0) / divisor, row(1) / divisor, row(2) / divisor};
}

/** Moves a value to its goal without a jolt at the beginning or at the end */
void glide(float &value, float &speed, float goal, float time_s, float seconds)
{
	const float omega = 2.f / time_s, x = omega * seconds, decay = 1.f / (1.f + x + 0.48f * x * x + 0.235f * x * x * x);
	const float change = value - goal, step = (speed + omega * change) * seconds;
	speed = (speed - omega * step) * decay;
	value = goal + (change + step) * decay;
}

/** From the body (right, up, back) to the world of the picture */
Matrix model_of(const Scene::Vehicle &vehicle)
{
	const float w = vehicle.attitude[0], x = vehicle.attitude[1], y = vehicle.attitude[2], z = vehicle.attitude[3];
	const float forward[3] {1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y)}; // the axes of the body: north, east, down
	const float right[3] {2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x)};
	const float down[3] {2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y)};
	const std::array<float, 3> &p = vehicle.position_ned_m;
	return {right[1], -right[2], -right[0], 0.f, -down[1], down[2], down[0], 0.f, -forward[1], forward[2], forward[0], 0.f, p[1], -p[2], -p[0], 1.f};
}

// ------------------------------------------------------------------ OpenGL

GLuint compile(GLenum kind, const std::string &text)
{
	const GLuint shader = glCreateShader(kind);
	const char *source = text.c_str();
	glShaderSource(shader, 1, &source, nullptr);
	glCompileShader(shader);
	GLint good = 0;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &good);

	if (!good) {
		char log[1000] {};
		glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
		fprintf(stderr, "shader: %s\n", log);
	}

	return shader;
}

GLuint program_of(const char *vertex, const char *fragment)
{
	const GLuint program = glCreateProgram();
	glAttachShader(program, compile(GL_VERTEX_SHADER, std::string(COMMON) + vertex));
	glAttachShader(program, compile(GL_FRAGMENT_SHADER, std::string(COMMON) + fragment));
	glLinkProgram(program);
	GLint good = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &good);

	if (!good) {
		char log[1000] {};
		glGetProgramInfoLog(program, sizeof(log), nullptr, log);
		fprintf(stderr, "program: %s\n", log);
	}

	return program;
}

GLint at(GLuint program, const char *name) { return glGetUniformLocation(program, name); }
void set(GLuint program, const char *name, const Matrix &m) { glUniformMatrix4fv(at(program, name), 1, GL_FALSE, m.data()); }

// ------------------------------------------------------------------ the shape of the quadrotor

struct Colour { float r, g, b, shine; };

constexpr Colour SHELL{0.93f, 0.94f, 0.95f, 0.45f}, DARK{0.20f, 0.295f, 0.36f, 0.46f}, CORAL{0.94f, 0.36f, 0.20f, 0.35f}, METAL{0.42f, 0.46f, 0.51f, 0.8f},
	  GLASS{0.04f, 0.06f, 0.08f, 1.f};

/** Triangles with position, normal, colour and shine at each corner. x to the right, y up, z to the back */
class Shape
{
public:
	std::vector<float> vertices;

	/** A ball, or with a roundness under 1 a rounded box. from and to: the part between its south pole (-1) and its north pole (1) */
	void ball(Place centre, Place half, float roundness, const Colour &colour, float from = -1.f, float to = 1.f)
	{
		const auto power = [](float base, float exponent) { return std::copysign(std::pow(std::fabs(base), exponent), base); };
		const auto point = [&](int i, int j) {
			const float a = 2.f * PI * i / AROUND, e = (from + (to - from) * j / UP) * PI / 2.f, ce = std::max(std::cos(e), 0.f), se = std::sin(e);
			const Place p{half.x * power(ce, roundness) * power(std::cos(a), roundness), half.y * power(se, roundness), half.z * power(ce, roundness) * power(std::sin(a), roundness)};
			const Place n{power(ce, 2.f - roundness) * power(std::cos(a), 2.f - roundness) / half.x, power(se, 2.f - roundness) / half.y, power(ce, 2.f - roundness) * power(std::sin(a), 2.f - roundness) / half.z};
			return Corner{centre + p, unit(n)};
		};

		for (int j = 0; j < UP; j++) {
			for (int i = 0; i < AROUND; i++) { square(point(i, j), point(i, j + 1), point(i + 1, j + 1), point(i + 1, j), colour); }
		}
	}

	/** A tube that may become thinner, closed at its end. flat: its height for a width of 1 */
	void tube(Place a, Place b, float radius_a, float radius_b, const Colour &colour, float flat = 1.f)
	{
		const Place along = unit(b - a), side = unit(cross(along, std::fabs(along.y) > 0.9f ? Place{0.f, 0.f, 1.f} : Place{0.f, 1.f, 0.f})), up = cross(side, along);
		const auto round = [&](int i) { const float angle = 2.f * PI * i / AROUND; return Place{std::cos(angle), std::sin(angle), 0.f}; };

		for (int i = 0; i < AROUND; i++) {
			const Place c0 = round(i), c1 = round(i + 1), r0 = side * c0.x + up * (c0.y * flat), r1 = side * c1.x + up * (c1.y * flat);
			const Place n0 = unit(side * (c0.x * flat) + up * c0.y), n1 = unit(side * (c1.x * flat) + up * c1.y);
			square({a + r0 * radius_a, n0}, {b + r0 * radius_b, n0}, {b + r1 * radius_b, n1}, {a + r1 * radius_a, n1}, colour);
			corner({b, along}, colour);
			corner({b + r1 * radius_b, along}, colour);
			corner({b + r0 * radius_b, along}, colour);
		}
	}

private:
	struct Corner { Place position, normal; };
	static constexpr int AROUND = 28, UP = 12; // more than eyes can tell at this size

	void corner(const Corner &c, const Colour &colour)
	{
		vertices.insert(vertices.end(), {c.position.x, c.position.y, c.position.z, c.normal.x, c.normal.y, c.normal.z, colour.r, colour.g, colour.b, colour.shine});
	}

	void square(const Corner &a, const Corner &b, const Corner &c, const Corner &d, const Colour &colour)
	{
		for (const Corner *each : {&a, &b, &c, &a, &c, &d}) { corner(*each, colour); }
	}
};
} // namespace

Scene::Mesh Scene::make_quadrotor()
{
	Shape s;
	s.ball({0.f, 0.f, 0.f}, {0.074f, 0.030f, 0.118f}, 0.6f, DARK);
	s.ball({0.f, 0.014f, 0.004f}, {0.067f, 0.042f, 0.106f}, 0.75f, SHELL, 0.f, 1.f);
	s.ball({0.f, 0.020f, -0.082f}, {0.040f, 0.017f, 0.030f}, 0.8f, GLASS);         // a window at the front
	s.tube({0.f, 0.050f, 0.045f}, {0.f, 0.088f, 0.045f}, 0.0040f, 0.0040f, DARK);  // the antenna for satellites
	s.tube({0.f, 0.086f, 0.045f}, {0.f, 0.097f, 0.045f}, 0.0230f, 0.0215f, SHELL);
	s.ball({0.f, -0.036f, -0.086f}, {0.021f, 0.021f, 0.021f}, 1.f, GLASS);         // the camera
	s.tube({0.f, -0.010f, -0.080f}, {0.f, -0.030f, -0.084f}, 0.012f, 0.010f, METAL);

	for (const float *motor : MOTOR) {
		const float side = motor[1] > 0.f ? 1.f : -1.f, back = motor[0] > 0.f ? -1.f : 1.f, x = motor[1], z = -motor[0];
		const Colour &arm = motor[0] > 0.f ? CORAL : DARK;
		s.tube({side * 0.040f, 0.004f, back * 0.070f}, {x, 0.010f, z}, 0.0165f, 0.0120f, arm, 0.75f);
		s.tube({x, -0.010f, z}, {x, 0.026f, z}, 0.0215f, 0.0215f, arm);
		s.tube({x, 0.026f, z}, {x, 0.052f, z}, 0.0195f, 0.0180f, METAL);
		s.tube({x, 0.052f, z}, {x, 0.072f, z}, 0.0080f, 0.0040f, DARK);
		s.tube({side * 0.045f, -0.012f, back * 0.060f}, {side * 0.13f, -FOOT_DOWN + 0.008f, back * 0.13f}, 0.0080f, 0.0055f, DARK);
		s.ball({side * 0.13f, -FOOT_DOWN + 0.009f, back * 0.13f}, {0.010f, 0.009f, 0.010f}, 1.f, DARK);
	}

	return upload(s.vertices, {3, 3, 4});
}

/** Puts triangles into the memory of the graphics. sizes: how many numbers each input of the shader has */
Scene::Mesh Scene::upload(const std::vector<float> &vertices, const std::vector<int> &sizes)
{
	Mesh mesh;
	int stride = 0, offset = 0;

	for (int size : sizes) { stride += size; }

	glGenVertexArrays(1, &mesh.array);
	glBindVertexArray(mesh.array);
	glGenBuffers(1, &mesh.buffer);
	glBindBuffer(GL_ARRAY_BUFFER, mesh.buffer);
	glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(float)), vertices.data(), GL_STATIC_DRAW);

	for (size_t i = 0; i < sizes.size(); i++) {
		glEnableVertexAttribArray(static_cast<GLuint>(i));
		glVertexAttribPointer(static_cast<GLuint>(i), sizes[i], GL_FLOAT, GL_FALSE, stride * static_cast<int>(sizeof(float)), reinterpret_cast<void *>(offset * sizeof(float)));
		offset += sizes[i];
	}

	mesh.vertices = static_cast<int>(vertices.size()) / stride;
	return mesh;
}

Scene::Scene()
{
	_sky = program_of(R"(
layout(location = 0) in vec2 corner;
uniform mat4 from_screen;
out vec3 far_away;
void main()
{
	vec4 p = from_screen * vec4(corner, 1.0, 1.0);
	far_away = p.xyz / p.w;
	gl_Position = vec4(corner, 1.0, 1.0);
}
)", R"(
in vec3 far_away;
uniform vec3 eye;
out vec4 colour;
void main()
{
	vec3 view = far_away - eye;
	float e = view.y / max(length(view.xz), 0.01), pixel = fwidth(e);
	float a = atan(view.x, -view.z);
	vec3 sky = mix(HORIZON, ZENITH, smoothstep(0.025, 0.225, e));

	// Fixed celestial coordinates keep the moon and stars at infinity while the camera moves.
	vec2 celestial = vec2(a, e);
	float moon = length(celestial - vec2(0.108, 0.129));
	sky += vec3(0.12, 0.30, 0.35) * exp(-moon * 32.0);
	sky = mix(sky, vec3(0.86, 0.99, 0.96), 1.0 - smoothstep(0.017 - pixel, 0.017 + pixel, moon));
	vec2 cell = floor(celestial * 33.0);
	float seed = fract(sin(dot(cell, vec2(41.79, 3.17))) * 234.5);
	vec2 offset = 0.15 + 0.70 * fract(vec2(seed * 9.37, seed * 3.79));
	float star = length(fract(celestial * 33.0) - offset);
	sky += vec3(0.75, 0.92, 1.0) * smoothstep(0.36, 1.0, seed) * (1.0 - smoothstep(0.01, 0.08, star));

	float hills = 0.069 + 0.017 * sin(a * 5.3 + 0.4) + 0.012 * sin(a * 11.7 + 1.9) + 0.004 * sin(a * 24.1 + 0.7) + 0.002 * sin(a * 51.0);
	hills += 0.0045 * abs(sin(a * 115.0 + sin(a * 41.0))) + 0.002 * sin(a * 230.0);
	float woods = 0.033 + 0.010 * sin(a * 7.1 + 2.2) + 0.006 * sin(a * 16.3 + 0.5) + 0.0020 * sin(a * 43.0 + 1.0);
	woods += 0.004 * abs(sin(a * 410.0));
	vec3 ridge = mix(vec3(0.085, 0.274, 0.341), vec3(0.021, 0.106, 0.199), smoothstep(0.0, hills, e));
	sky = mix(ridge, sky, smoothstep(hills - pixel, hills + pixel, e));
	sky = mix(vec3(0.027, 0.103, 0.136), sky, smoothstep(woods - pixel, woods + pixel, e));
	sky = mix(HAZE, sky, smoothstep(0.0, 0.022, e));
	float town = fract(sin(floor(a * 119.0) * 23.1) * 999.0);
	float windows = length(vec2(fract(a * 119.0) - 0.5, 119.0 * (e - 0.008 - 0.009 * town)));
	sky += vec3(0.97, 0.69, 0.29) * smoothstep(0.45, 0.95, town) * (1.0 - smoothstep(0.02, 0.38, windows));

	colour = vec4(sky, 1.0);
}
)");

	_ground = program_of(R"(
layout(location = 0) in vec2 corner;
uniform mat4 view_projection;
uniform vec3 eye;
out vec2 place;
void main()
{
	place = corner * 160.0 + eye.xz;
	gl_Position = view_projection * vec4(place.x, 0.0, place.y, 1.0);
}
)", R"(
in vec2 place;
uniform vec3 eye;
uniform vec4 rotor[4]; // of the shadow: x, z, radius, how dark
uniform vec4 hull;     // x, z, how soft, how dark
uniform vec4 target;   // x, z, age in seconds, how visible
out vec4 colour;

// Lines that become fainter and not thinner when they are thinner than a pixel
float lines(vec2 p, vec2 pixel, float width)
{
	vec2 wide = max(vec2(width), pixel), near = 1.0 - abs(fract(p) * 2.0 - 1.0);
	vec2 line = clamp((wide - near) / (pixel * 2.0) + 0.5, 0.0, 1.0) * (width / wide);
	return max(line.x, line.y);
}

float ring(float r, float radius, float half_width, float pixel) { return 1.0 - smoothstep(half_width - pixel * 0.5, half_width + pixel, abs(r - radius)); }

float bar(vec2 p, vec2 a, vec2 b) { vec2 ab = b - a; return length(p - a - ab * clamp(dot(p - a, ab) / dot(ab, ab), 0.0, 1.0)); }

void main()
{
	vec2 pixel = fwidth(place), aside = place - eye.xz;
	float wide = max(pixel.x, pixel.y), r2 = dot(place, place), far = dot(aside, aside) / 1100.0;
	vec3 c = GROUND + vec3(0.012, 0.058, 0.070) * exp(-dot(aside, aside) * 0.08);

	if (far < 3.0) {
		c = mix(c, LINE, lines(place, pixel, 0.018) * 0.42);
		c = mix(c, LINE, lines(place * 0.2, pixel * 0.2, 0.0065) * 0.78);
	}

	// The grid stays visible in the pool of light outside the landing pad.
	if (r2 < 3.2) {
		float r = sqrt(r2);
		c += vec3(0.085, 0.25, 0.02) * exp(-abs(r - 0.62) * 4.6);
		vec3 pad = mix(vec3(0.026, 0.085, 0.088), vec3(0.104, 0.235, 0.124), smoothstep(0.10, 0.60, r));
		c = mix(c, pad, 1.0 - smoothstep(0.61 - wide, 0.61 + wide, r));
		c += LIME * (0.43 * exp(-abs(r - 0.60) * 23.0) + 0.085 * exp(-r * 3.0));
		c = mix(c, LIME, ring(r, 0.60, 0.014, wide));
		c = mix(c, LIME, 0.6 * ring(r, 0.51, 0.004, wide));

		// Eight flush edge lights and the painted H, both defined on the ground plane.
		vec2 q = abs(place);
		float segment = min(min(q.x, q.y), abs(q.x - q.y) * 0.7071);
		c = mix(c, vec3(0.94, 1.0, 0.8), ring(r, 0.655, 0.015, wide) * (1.0 - smoothstep(0.055, 0.06 + wide, segment)));
		float h = min(max(abs(q.x - 0.145) - 0.034, q.y - 0.235), max(q.x - 0.145, q.y - 0.031));
		c = mix(c, vec3(0.76, 0.99, 0.40), 1.0 - smoothstep(-wide, wide, h));
	}

	float d = length(place - target.xy);

	if (target.w > 0.0 && d < 0.80) {
		float grow = 1.0 - exp(-target.z * 7.0), wave = fract(target.z * 0.55);
		c = mix(c, TEAL, target.w * 0.16 * (1.0 - smoothstep(0.33 * grow, 0.34 * grow + 0.0001, d)));
		c = mix(c, TEAL, target.w * ring(d, 0.34 * grow, 0.020, wide));
		c = mix(c, TEAL, target.w * (1.0 - smoothstep(0.110 - wide, 0.110 + wide, d)) * grow);
		c = mix(c, TEAL, target.w * ring(d, 0.34 + 0.42 * wave, 0.012, wide) * (1.0 - wave) * 0.65);
	}

	float below = length(place - hull.xy), soft = hull.z;

	if (below < 0.48 + soft) {
		float shade = 0.0;

		for (int i = 0; i < 4; i++) {
			shade += rotor[i].w * (1.0 - smoothstep(rotor[i].z - soft, rotor[i].z + soft, length(place - rotor[i].xy))) * rotor[i].z / (rotor[i].z + soft * 0.5);
			shade = max(shade, 0.85 * (1.0 - smoothstep(0.0, 0.012 + soft, bar(place, hull.xy, rotor[i].xy))) * 0.03 / (0.03 + soft * 0.6));
		}

		shade = max(shade, (1.0 - smoothstep(0.060 - soft * 0.5, 0.075 + soft, below)) * 0.10 / (0.10 + soft * 0.5));
		c = mix(c, vec3(0.00, 0.009, 0.017), min(shade, 1.0) * hull.w);
	}

	colour = vec4(mix(c, HAZE, far * far / (0.25 + far * far)), 1.0);
}
)");

	_body = program_of(R"(
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec4 paint;
uniform mat4 view_projection, model;
out vec3 place, up;
out vec4 look;
void main()
{
	vec4 p = model * vec4(position, 1.0);
	place = p.xyz;
	up = mat3(model) * normal;
	look = paint;
	gl_Position = view_projection * p;
}
)", R"(
in vec3 place, up;
in vec4 look;
uniform vec3 eye;
out vec4 colour;
void main()
{
	vec3 n = normalize(up), view = normalize(eye - place), light = normalize(vec3(0.45, 0.72, 0.53));
	float sky = 0.5 + 0.5 * n.y, sun = max(dot(n, light), 0.0);
	vec3 c = look.rgb * (mix(vec3(0.25, 0.41, 0.45), vec3(0.78, 0.91, 1.04), sky) * 0.72 + vec3(0.89, 0.97, 1.0) * sun * 0.74);
	c += look.a * (vec3(1.0, 0.98, 0.95) * pow(max(dot(n, normalize(light + view)), 0.0), 48.0) * 0.55 + vec3(0.70, 0.80, 0.90) * pow(1.0 - max(dot(n, view), 0.0), 4.0) * 0.45);
	// Moonlight outlines the hull. The light from the pad falls off with altitude.
	float edge = 1.0 - clamp(dot(n, view), 0.0, 1.0);
	c += vec3(0.33, 0.62, 0.70) * edge * edge;
	c += vec3(0.22, 0.40, 0.06) * max(-n.y, 0.0) / (1.0 + 3.0 * dot(place, place));
	colour = vec4(c, 1.0);
}
)");

	_rotor = program_of(R"(
layout(location = 0) in vec2 corner;
uniform mat4 view_projection, model;
uniform vec4 centre; // x, y, z, radius
out vec2 place;
void main()
{
	place = corner * 1.04;
	gl_Position = view_projection * model * vec4(centre.x + place.x * centre.w, centre.y, centre.z + place.y * centre.w, 1.0);
}
)", R"(
in vec2 place;
uniform vec4 turn; // cosine and sine of the angle, how fast from 0 to 1, direction
uniform vec3 paint;
out vec4 colour;
void main()
{
	float r = length(place), pixel = max(fwidth(r), 0.001);
	vec2 q = vec2(turn.x * place.x + turn.y * place.y, turn.x * place.y - turn.y * place.x);
	float chord = 0.085 * smoothstep(0.0, 0.25, abs(q.x)) * (1.25 - 0.65 * abs(q.x));
	float blade = (1.0 - smoothstep(chord - pixel, chord + pixel, abs(q.y))) * (1.0 - smoothstep(1.0 - pixel * 2.0, 1.0, r));
	float behind = fract(atan(q.y, q.x) * turn.w / 3.14159265);              // 0 at a blade, 1 where the next one comes
	float swept = exp(-behind * 2.6) * smoothstep(0.0, 0.05, 1.0 - behind);   // the blade while the shutter is open
	float disc = (0.13 + 0.42 * swept) * (1.0 - smoothstep(1.0 - pixel * 2.0, 1.0, r)) * smoothstep(0.08, 0.30, r);
	disc += 0.30 * (1.0 - smoothstep(0.045 - pixel, 0.045 + pixel, abs(r - 0.965)));
	colour = vec4(paint, mix(blade * 0.95, disc, smoothstep(0.08, 0.45, turn.z)));
}
)");

	_path = program_of(R"(
layout(location = 0) in vec3 position;
layout(location = 1) in float strength;
uniform mat4 view_projection;
out float visible;
void main()
{
	visible = strength;
	gl_Position = view_projection * vec4(position, 1.0);
}
)", R"(
in float visible;
out vec4 colour;
void main() { colour = vec4(0.42, 0.96, 1.0, visible); }
)");

	const std::vector<float> square{-1.f, -1.f, 1.f, -1.f, 1.f, 1.f, -1.f, -1.f, 1.f, 1.f, -1.f, 1.f};
	_full = upload(square, {2});
	_quadrotor = make_quadrotor();
	_ribbon = upload({0.f, 0.f, 0.f, 0.f}, {3, 1});
}

void Scene::resize(int width, int height)
{
	_width = std::max(width, 1);
	_height = std::max(height, 1);
}

void Scene::show_target(float north_m, float east_m)
{
	_target = true;
	_target_north = north_m;
	_target_east = east_m;
	_target_age_s = 0.f;
	_target_strength = 1.f;
}

void Scene::hide_target() { _target = false; }

bool Scene::ground_at(float x, float y, float &north_m, float &east_m) const
{
	const float across = 2.f * x / _width - 1.f, up = 1.f - 2.f * y / _height;
	const Place near = transform(_from_screen, {across, up, -1.f}, 1.f), far = transform(_from_screen, {across, up, 1.f}, 1.f), ray = unit(far - near);

	if (ray.y > -0.05f) { return false; }

	const Place point = near + ray * (-near.y / ray.y);
	north_m = -point.z;
	east_m = point.x;
	return true;
}

/** The camera stays south of the vehicle and glides after it. It keeps the target in the picture, and comes nearer on the ground */
void Scene::follow(const Vehicle &vehicle, float seconds)
{
	const std::array<float, 3> &p = vehicle.position_ned_m;
	const float height = std::max(-p[2], 0.f), air = std::min(std::max((height - 0.13f) / 1.2f, 0.f), 1.f), portrait = std::min(static_cast<float>(_height) / _width, 2.3f);
	const float to_east = _target ? _target_east - p[1] : 0.f, to_north = _target ? _target_north - p[0] : 0.f, away = std::min(std::hypot(to_east, to_north), 4.f);
	const bool wide = portrait < 1.f; // then the text is on the left, and the vehicle stays beside it, closer to the camera
	const float ahead = wide ? 0.10f : 0.40f, slow = wide ? 0.28f : 0.70f;
	glide(_focus.x, _focus_speed.x, p[1] + ahead * to_east, slow, seconds);
	glide(_focus.y, _focus_speed.y, height * (wide ? 0.97f : 0.90f) + 0.04f - (wide ? 0.38f : 0.30f) * air, wide ? 0.20f : 0.45f, seconds);
	glide(_focus.z, _focus_speed.z, -p[0] - ahead * to_north, slow, seconds);
	glide(_distance_m, _distance_speed, wide ? 1.35f + 0.95f * air + 0.12f * away : 2.05f + 1.95f * air + 0.22f * away, 1.1f, seconds);

	const float turn = 0.30f, down = 0.27f + 0.02f * air; // so low that the hills stay below the text at the top
	const Place eye{_focus.x + _distance_m * std::sin(turn) * std::cos(down), _focus.y + _distance_m * std::sin(down), _focus.z + _distance_m * std::cos(turn) * std::cos(down)};
	_eye = {eye.x, eye.y, eye.z};

	const Place back = unit(eye - Place{_focus.x, _focus.y, _focus.z}), right = unit(cross({0.f, 1.f, 0.f}, back)), up = cross(back, right);
	const Matrix view{right.x, up.x, back.x, 0.f, right.y, up.y, back.y, 0.f, right.z, up.z, back.z, 0.f, -dot(right, eye), -dot(up, eye), -dot(back, eye), 1.f};
	const float aside = wide ? -0.24f : 0.f, opening = wide ? 0.47f : 0.56f, scale = 1.f / std::tan(opening), near = 0.05f, far = 400.f; // half of the angle from top to bottom
	const Matrix projection{scale * _height / _width, 0.f, 0.f, 0.f, 0.f, scale, 0.f, 0.f, aside, 0.f, (far + near) / (near - far), -1.f, 0.f, 0.f, 2.f * far * near / (near - far), 0.f};
	_view_projection = multiply(projection, view);

	// Back from the screen: first the projection, then the camera
	const Matrix from_projection{_width / (scale * _height), 0.f, 0.f, 0.f, 0.f, 1.f / scale, 0.f, 0.f, 0.f, 0.f, 0.f, (near - far) / (2.f * far * near), aside * _width / (scale * _height), 0.f, -1.f, (far + near) / (2.f * far * near)};
	const Matrix from_view{right.x, right.y, right.z, 0.f, up.x, up.y, up.z, 0.f, back.x, back.y, back.z, 0.f, eye.x, eye.y, eye.z, 1.f};
	_from_screen = multiply(from_view, from_projection);
}

/** Where the vehicle was in the last seconds, and a fine line to the ground below it */
void Scene::draw_path(const Vehicle &vehicle)
{
	static constexpr float LASTS_S = 5.f;
	const Place eye{_eye.x, _eye.y, _eye.z}, now{vehicle.position_ned_m[1], -vehicle.position_ned_m[2], -vehicle.position_ned_m[0]};
	std::vector<float> strip;
	const auto add = [&](Place a, Place side, float strength) {
		for (float sign : {-1.f, 1.f}) {
			const Place p = a + side * sign;
			strip.insert(strip.end(), {p.x, p.y, p.z, strength});
		}
	};

	for (size_t i = 0; i + 1 < _points.size(); i++) {
		const Place a{_points[i][0], _points[i][1], _points[i][2]}, b{_points[i + 1][0], _points[i + 1][1], _points[i + 1][2]};
		const Place side = unit(cross(b - a, eye - a)) * 0.011f;
		add(a, side, 0.85f * std::max(1.f - _points[i][3] / LASTS_S, 0.f) * std::min(1.f, std::max(std::sqrt(dot(now - a, now - a)) - 0.15f, 0.f) / 0.25f));
	}

	const int path = static_cast<int>(strip.size() / 4);
	const Place foot{now.x, 0.f, now.z}, across = unit(cross(now - foot, eye - now)) * 0.0045f;
	add(foot, across, 0.68f);
	add({now.x, std::max(now.y - 0.10f, 0.f), now.z}, across, 0.68f);

	glUseProgram(_path);
	set(_path, "view_projection", _view_projection);
	glBindVertexArray(_ribbon.array);
	glBindBuffer(GL_ARRAY_BUFFER, _ribbon.buffer);
	glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(strip.size() * sizeof(float)), strip.data(), GL_STREAM_DRAW);

	if (path > 2) { glDrawArrays(GL_TRIANGLE_STRIP, 0, path); }

	if (vehicle.in_the_air) { glDrawArrays(GL_TRIANGLE_STRIP, path, 4); }
}

void Scene::draw(const Vehicle &vehicle, float seconds)
{
	seconds = std::min(std::max(seconds, 0.f), 0.2f);
	follow(vehicle, seconds);

	const Matrix model = model_of(vehicle);
	const std::array<float, 3> &p = vehicle.position_ned_m;

	for (std::array<float, 4> &point : _points) { point[3] += seconds; }

	while (!_points.empty() && _points.front()[3] > 5.f) { _points.pop_front(); }

	if (vehicle.in_the_air) { _points.push_back({p[1], -p[2], -p[0], 0.f}); }

	if (_target_age_s >= 0.f) { _target_age_s += seconds; }

	_target_strength += ((_target ? 1.f : 0.f) - _target_strength) * std::min(seconds * 5.f, 1.f);

	glViewport(0, 0, _width, _height);
	glDisable(GL_BLEND);
	glDisable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glClear(GL_DEPTH_BUFFER_BIT);

	glUseProgram(_ground);
	set(_ground, "view_projection", _view_projection);
	glUniform3f(at(_ground, "eye"), _eye.x, _eye.y, _eye.z);
	const float height = std::max(-p[2] - FOOT_DOWN, 0.f), soft = 0.018f + 0.055f * height;
	std::array<float, 16> rotors{};

	for (int i = 0; i < 4; i++) {
		const Place rotor = transform(model, {MOTOR[i][1], ROTOR_UP, -MOTOR[i][0]}, 1.f);
		rotors[i * 4] = rotor.x - SHADOW_X * rotor.y;
		rotors[i * 4 + 1] = rotor.z - SHADOW_Z * rotor.y;
		rotors[i * 4 + 2] = ROTOR_RADIUS;
		rotors[i * 4 + 3] = 0.30f * std::min(_spin[i] * 2.5f, 1.f); // a propeller that stands still has hardly any
	}

	glUniform4fv(at(_ground, "rotor"), 4, rotors.data());
	glUniform4f(at(_ground, "hull"), p[1] + SHADOW_X * p[2], -p[0] + SHADOW_Z * p[2], soft, 0.62f / (1.f + 0.16f * height));
	glUniform4f(at(_ground, "target"), _target_east, -_target_north, std::max(_target_age_s, 0.f), _target_strength > 0.02f ? _target_strength : 0.f);
	glBindVertexArray(_full.array);
	glDrawArrays(GL_TRIANGLES, 0, 6);

	glUseProgram(_sky);
	set(_sky, "from_screen", _from_screen);
	glUniform3f(at(_sky, "eye"), _eye.x, _eye.y, _eye.z);
	glDrawArrays(GL_TRIANGLES, 0, 6);

	glUseProgram(_body);
	set(_body, "view_projection", _view_projection);
	set(_body, "model", model);
	glUniform3f(at(_body, "eye"), _eye.x, _eye.y, _eye.z);
	glBindVertexArray(_quadrotor.array);
	glDrawArrays(GL_TRIANGLES, 0, _quadrotor.vertices);

	// What one can look through comes last
	glEnable(GL_BLEND);
	glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE);
	glDepthMask(GL_FALSE);
	draw_path(vehicle);

	glUseProgram(_rotor);
	set(_rotor, "view_projection", _view_projection);
	set(_rotor, "model", model);
	glBindVertexArray(_full.array);

	for (int i = 0; i < 4; i++) {
		// The speed of a propeller goes with the root of its thrust. Drawn at a fortieth of it, so that eyes and films can follow
		const float speed = std::sqrt(std::max(vehicle.motors[i], 0.f)), direction = i < 2 ? 1.f : -1.f; // seen from above the first two turn to the left
		_spin[i] += (speed - _spin[i]) * std::min(seconds * 9.f, 1.f);
		_angle[i] = std::fmod(_angle[i] + 20.f * _spin[i] * seconds, 2.f * PI);
		glUniform4f(at(_rotor, "centre"), MOTOR[i][1], ROTOR_UP, -MOTOR[i][0], ROTOR_RADIUS);
		glUniform4f(at(_rotor, "turn"), std::cos(_angle[i] * direction + 0.6f), -std::sin(_angle[i] * direction + 0.6f), _spin[i], direction);

		if (MOTOR[i][0] > 0.f) { glUniform3f(at(_rotor, "paint"), 1.0f, 0.48f, 0.20f); }

		else { glUniform3f(at(_rotor, "paint"), 0.48f, 0.94f, 0.89f); }

		glDrawArrays(GL_TRIANGLES, 0, 6);
	}

	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
}

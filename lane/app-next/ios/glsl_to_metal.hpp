/**
 * @file glsl_to_metal.hpp
 *
 * Wraps a pair of shaders of scene.cpp for Metal. Their text stays as it is: for Metal, which is C++, each becomes a class whose members
 * are its inputs, its outputs and its settings.
 */
#pragma once

#include <algorithm>
#include <map>
#include <regex>
#include <string>
#include <vector>

struct MetalShaders {
	std::string text;                 ///< with the functions vertex_main and fragment_main
	std::map<std::string, int> slots; ///< of the settings, in units of four floats
	int size{0};                      ///< of all settings
};

inline MetalShaders glsl_to_metal(const std::string &vertex, const std::string &fragment)
{
	struct Variable { std::string kind, type, name; int count; };
	const auto variables_of = [](const std::string &glsl) {
		std::vector<Variable> found;
		const std::regex line{R"((?:layout\(location = \d\) )?\b(in|out|uniform) (\w+) ([^;(){}]+);)"}, name{R"((\w+)(?:\[(\d+)\])?)"};

		for (std::sregex_iterator i{glsl.begin(), glsl.end(), line}, end; i != end; ++i) {
			const std::string names = (*i)[3];

			for (std::sregex_iterator n{names.begin(), names.end(), name}; n != end; ++n) { found.push_back({(*i)[1], (*i)[2], (*n)[1], (*n)[2].length() ? std::stoi((*n)[2]) : 0}); }
		}

		return found;
	};
	const auto floats_in = [](const std::string &type) { return type == "float" ? 1 : type[3] - '0'; };
	const std::string parts[] {"", ".x", ".xy", ".xyz", ""};
	MetalShaders result;

	// Both begin with the same constants, behind "#version" and "precision"
	const auto end_of_constants = [](const std::string &glsl) { return glsl.find(";\n", glsl.rfind("const vec3")) + 2; };
	const size_t begin = vertex.find("const vec3"), end = end_of_constants(vertex);
	std::string constants = vertex.substr(begin, end - begin);

	for (size_t at = 0; (at = constants.find("const ", at)) != std::string::npos; at += 9) { constants.replace(at, 6, "constant "); }

	const auto settings_of = [&](const std::string &glsl) {
		std::string text;

		for (const Variable &v : variables_of(glsl)) {
			if (v.kind != "uniform") { continue; }

			if (result.slots.count(v.name) == 0) {
				result.slots[v.name] = result.size;
				result.size += v.type == "mat4" ? 4 : std::max(v.count, 1);
			}

			const auto slot = [&](int i) { return "u[" + std::to_string(result.slots[v.name] + i) + "]"; };

			if (v.type == "mat4") { text += "	s." + v.name + " = float4x4(" + slot(0) + ", " + slot(1) + ", " + slot(2) + ", " + slot(3) + ");\n"; }

			else {
				for (int i = 0; i < std::max(v.count, 1); i++) { text += "	s." + v.name + (v.count > 0 ? "[" + std::to_string(i) + "]" : "") + " = " + slot(i) + parts[floats_in(v.type)] + ";\n"; }
			}
		}

		return text;
	};
	std::string between, inputs, from_vertex, to_fragment;
	int stride = 0, offset = 0;

	for (const Variable &v : variables_of(vertex)) { if (v.kind == "in") { stride += floats_in(v.type); } }

	for (const Variable &v : variables_of(vertex)) {
		if (v.kind == "in") {
			for (int i = 0; i < floats_in(v.type); i++) {
				inputs += "	s." + v.name + (floats_in(v.type) > 1 ? "[" + std::to_string(i) + "]" : "") + " = v[id * " + std::to_string(stride) + " + " + std::to_string(offset++) + "];\n";
			}

		} else if (v.kind == "out") {
			between += "	" + v.type + " " + v.name + ";\n";
			from_vertex += "	b." + v.name + " = s." + v.name + ";\n";
			to_fragment += "	s." + v.name + " = b." + v.name + ";\n";
		}
	}

	result.text = R"(#include <metal_stdlib>
using namespace metal;
typedef float2 vec2;
typedef float3 vec3;
typedef float4 vec4;
typedef float4x4 mat4;
inline float3x3 rotation_of(float4x4 m) { return float3x3(m[0].xyz, m[1].xyz, m[2].xyz); }
// also from a large a to a small b
inline float blend(float a, float b, float x) { float t = clamp((x - a) / (b - a), 0.0f, 1.0f); return t * t * (3.0f - 2.0f * t); }
#define mat3(m) rotation_of(m)
#define smoothstep(a, b, x) blend(a, b, x)
#define atan(y, x) atan2(y, x)
#define layout(x)
#define uniform
#define in
#define out
#define main shade
)" + constants + "struct Vertex {\n" + vertex.substr(end) + "vec4 gl_Position;\n};\nstruct Fragment {\n" + fragment.substr(end_of_constants(fragment)) + "};\n#undef in\n#undef out\nstruct Between {\n	vec4 position [[position]];\n" + between + R"(};
vertex Between vertex_main(uint id [[vertex_id]], constant float *v [[buffer(0)]], constant vec4 *u [[buffer(1)]])
{
	Vertex s;
)" + inputs + settings_of(vertex) + R"(	s.shade();
	Between b;
	b.position = s.gl_Position;
	b.position.z = 0.5f * (b.position.z + b.position.w); // OpenGL's depth goes from -1 to 1, that of Metal from 0 to 1
)" + from_vertex + R"(	return b;
}
fragment vec4 fragment_main(Between b [[stage_in]], constant vec4 *u [[buffer(1)]])
{
	Fragment s;
)" + to_fragment + settings_of(fragment) + "	s.shade();\n	return s.colour;\n}\n";
	return result;
}

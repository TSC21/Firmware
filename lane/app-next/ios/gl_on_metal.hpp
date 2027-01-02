/**
 * @file gl_on_metal.hpp
 *
 * The few calls of OpenGL ES that scene.cpp needs, on top of Metal. The iOS simulator has OpenGL ES only in software: it takes 0.3 s for a
 * picture of this scene, and hides the ground behind the sky.
 */
#pragma once

#include "glsl_to_metal.hpp"

#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

#include <array>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

using GLuint = uint32_t;
using GLint = int32_t;
using GLenum = uint32_t;
using GLsizeiptr = intptr_t;

enum : GLenum {
	GL_FALSE, GL_TRUE, GL_VERTEX_SHADER, GL_FRAGMENT_SHADER, GL_COMPILE_STATUS, GL_LINK_STATUS, GL_ARRAY_BUFFER, GL_STATIC_DRAW, GL_STREAM_DRAW, GL_FLOAT,
	GL_BLEND, GL_CULL_FACE, GL_DEPTH_TEST, GL_LEQUAL, GL_DEPTH_BUFFER_BIT, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_TRIANGLES, GL_TRIANGLE_STRIP
};

namespace gl
{

constexpr MTLPixelFormat COLOUR = MTLPixelFormatBGRA8Unorm, DEPTH = MTLPixelFormatDepth32Float;
constexpr NSUInteger SAMPLES = 4; // for each pixel

struct Program {
	std::string vertex, fragment;
	MetalShaders shaders;
	id<MTLRenderPipelineState> solid, transparent;
	std::vector<std::array<float, 4>> settings;
};

inline id<MTLDevice> device;
inline id<MTLRenderCommandEncoder> encoder; // of the picture that is being drawn
inline id<MTLDepthStencilState> hides, shows_through;
inline std::vector<std::string> texts{""};
inline std::vector<Program> programs{Program{}};
inline std::vector<id<MTLBuffer>> buffers{nil};
inline std::vector<GLuint> arrays{0}; // the buffer of each
inline GLuint program, array, buffer;
inline bool blends, writes_depth = true;

/** The picture before it becomes smooth, and its depth */
class Canvas
{
public:
	Canvas(id<MTLDevice> of, int width, int height)
	{
		device = of;
		_queue = [device newCommandQueue];
		_colour = texture(COLOUR, width, height);
		_depth = texture(DEPTH, width, height);
	}

	/** @param draw calls OpenGL */
	template<typename Draw>
	id<MTLCommandBuffer> draw_into(id<MTLTexture> target, Draw draw)
	{
		id<MTLCommandBuffer> commands = [_queue commandBuffer];
		MTLRenderPassDescriptor *const pass = [MTLRenderPassDescriptor renderPassDescriptor];
		pass.colorAttachments[0].texture = _colour;
		pass.colorAttachments[0].resolveTexture = target;
		pass.colorAttachments[0].loadAction = MTLLoadActionClear;
		pass.colorAttachments[0].storeAction = MTLStoreActionMultisampleResolve;
		pass.depthAttachment.texture = _depth;
		pass.depthAttachment.loadAction = MTLLoadActionClear;
		pass.depthAttachment.clearDepth = 1.;
		encoder = [commands renderCommandEncoderWithDescriptor:pass];
		draw();
		[encoder endEncoding];
		encoder = nil;
		return commands;
	}

private:
	static id<MTLTexture> texture(MTLPixelFormat format, int width, int height)
	{
		MTLTextureDescriptor *const wanted = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:width height:height mipmapped:NO];
		wanted.textureType = MTLTextureType2DMultisample;
		wanted.sampleCount = SAMPLES;
		wanted.storageMode = MTLStorageModePrivate;
		wanted.usage = MTLTextureUsageRenderTarget;
		return [device newTextureWithDescriptor:wanted];
	}

	id<MTLCommandQueue> _queue;
	id<MTLTexture> _colour, _depth;
};

inline id<MTLRenderPipelineState> pipeline(id<MTLLibrary> library, bool transparent)
{
	MTLRenderPipelineDescriptor *const wanted = [MTLRenderPipelineDescriptor new];
	wanted.vertexFunction = [library newFunctionWithName:@"vertex_main"];
	wanted.fragmentFunction = [library newFunctionWithName:@"fragment_main"];
	wanted.rasterSampleCount = SAMPLES;
	wanted.depthAttachmentPixelFormat = DEPTH;
	MTLRenderPipelineColorAttachmentDescriptor *const colour = wanted.colorAttachments[0];
	colour.pixelFormat = COLOUR;
	colour.blendingEnabled = transparent;
	colour.sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
	colour.destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
	colour.sourceAlphaBlendFactor = colour.destinationAlphaBlendFactor = MTLBlendFactorOne;
	NSError *error = nil;
	id<MTLRenderPipelineState> made = [device newRenderPipelineStateWithDescriptor:wanted error:&error];

	if (made == nil) { fprintf(stderr, "pipeline: %s\n", error.localizedDescription.UTF8String); }

	return made;
}

inline id<MTLDepthStencilState> depth(bool writes)
{
	MTLDepthStencilDescriptor *const wanted = [MTLDepthStencilDescriptor new];
	wanted.depthCompareFunction = MTLCompareFunctionLessEqual;
	wanted.depthWriteEnabled = writes;
	return [device newDepthStencilStateWithDescriptor:wanted];
}

inline void set(GLint slot, const float *values, int count)
{
	for (int i = 0; slot >= 0 && i < count; i++) { programs[program].settings[static_cast<size_t>(slot + i / 4)][static_cast<size_t>(i % 4)] = values[i]; }
}

} // namespace gl

// ------------------------------------------------------------------ shaders

inline GLuint glCreateShader(GLenum) { gl::texts.emplace_back(); return static_cast<GLuint>(gl::texts.size() - 1); }
inline void glShaderSource(GLuint shader, int, const char *const *text, const GLint *) { gl::texts[shader] = *text; }
inline void glCompileShader(GLuint) {}
inline void glGetShaderiv(GLuint, GLenum, GLint *good) { *good = 1; }
inline void glGetShaderInfoLog(GLuint, int, int *, char *) {}
inline GLuint glCreateProgram() { gl::programs.emplace_back(); return static_cast<GLuint>(gl::programs.size() - 1); }

/** scene.cpp brings the vertex shader first */
inline void glAttachShader(GLuint program, GLuint shader) { gl::Program &p = gl::programs[program]; (p.vertex.empty() ? p.vertex : p.fragment) = gl::texts[shader]; }

inline void glLinkProgram(GLuint program)
{
	gl::Program &p = gl::programs[program];
	p.shaders = glsl_to_metal(p.vertex, p.fragment);
	p.settings.resize(static_cast<size_t>(p.shaders.size));
	NSError *error = nil;
	id<MTLLibrary> library = [gl::device newLibraryWithSource:@(p.shaders.text.c_str()) options:nil error:&error];

	if (library == nil) { fprintf(stderr, "shaders %u: %s\n", program, error.localizedDescription.UTF8String); return; }

	p.solid = gl::pipeline(library, false);
	p.transparent = gl::pipeline(library, true);
	gl::hides = gl::depth(true);
	gl::shows_through = gl::depth(false);
}

inline void glGetProgramiv(GLuint program, GLenum, GLint *good) { *good = gl::programs[program].solid != nil; }
inline void glGetProgramInfoLog(GLuint, int, int *, char *) {}
inline void glUseProgram(GLuint program) { gl::program = program; }

inline GLint glGetUniformLocation(GLuint program, const char *name)
{
	const auto &slots = gl::programs[program].shaders.slots;
	const auto found = slots.find(name);
	return found == slots.end() ? -1 : found->second;
}

inline void glUniform3f(GLint slot, float x, float y, float z) { const float v[] {x, y, z}; gl::set(slot, v, 3); }
inline void glUniform4f(GLint slot, float x, float y, float z, float w) { const float v[] {x, y, z, w}; gl::set(slot, v, 4); }
inline void glUniform4fv(GLint slot, int count, const float *v) { gl::set(slot, v, 4 * count); }
inline void glUniformMatrix4fv(GLint slot, int, GLenum, const float *v) { gl::set(slot, v, 16); }

// ------------------------------------------------------------------ triangles

inline void glGenVertexArrays(int, GLuint *array) { gl::arrays.push_back(0); *array = static_cast<GLuint>(gl::arrays.size() - 1); }
inline void glBindVertexArray(GLuint array) { gl::array = array; }
inline void glGenBuffers(int, GLuint *buffer) { gl::buffers.push_back(nil); *buffer = static_cast<GLuint>(gl::buffers.size() - 1); }
inline void glBindBuffer(GLenum, GLuint buffer) { gl::buffer = buffer; }
inline void glBufferData(GLenum, GLsizeiptr size, const void *data, GLenum) { gl::buffers[gl::buffer] = [gl::device newBufferWithBytes:data length:static_cast<NSUInteger>(size) options:MTLResourceStorageModeShared]; }
inline void glEnableVertexAttribArray(GLuint) {}
inline void glVertexAttribPointer(GLuint, int, GLenum, GLenum, int, const void *) { gl::arrays[gl::array] = gl::buffer; } // the shaders know the rest

// ------------------------------------------------------------------ drawing

inline void glViewport(int, int, int, int) {}
inline void glClear(GLenum) {}
inline void glDepthFunc(GLenum) {}
inline void glBlendFuncSeparate(GLenum, GLenum, GLenum, GLenum) {}
inline void glEnable(GLenum what) { if (what == GL_BLEND) { gl::blends = true; } }
inline void glDisable(GLenum what) { if (what == GL_BLEND) { gl::blends = false; } }
inline void glDepthMask(GLenum writes) { gl::writes_depth = writes; }

inline void glDrawArrays(GLenum kind, int first, int count)
{
	gl::Program &p = gl::programs[gl::program];

	if (p.solid == nil) { return; }

	[gl::encoder setRenderPipelineState:(gl::blends ? p.transparent : p.solid)];
	[gl::encoder setDepthStencilState:(gl::writes_depth ? gl::hides : gl::shows_through)];
	[gl::encoder setVertexBuffer:gl::buffers[gl::arrays[gl::array]] offset:0 atIndex:0];
	[gl::encoder setVertexBytes:p.settings.data() length:p.settings.size() * sizeof(p.settings[0]) atIndex:1];
	[gl::encoder setFragmentBytes:p.settings.data() length:p.settings.size() * sizeof(p.settings[0]) atIndex:1];
	[gl::encoder drawPrimitives:(kind == GL_TRIANGLES ? MTLPrimitiveTypeTriangle : MTLPrimitiveTypeTriangleStrip) vertexStart:static_cast<NSUInteger>(first) vertexCount:static_cast<NSUInteger>(count)];
}

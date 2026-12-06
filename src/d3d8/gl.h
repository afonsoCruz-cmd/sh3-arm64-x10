/* OpenGL 4.5 core entry points, loaded through SDL (the same on Linux and on the Switch's mesa). */
#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>

/* GLES 3.x functions not in desktop GL headers - declare their function pointer types manually */
typedef void (APIENTRYP PFNGLCLEARDEPTHFPROC)(GLfloat depth);
typedef void (APIENTRYP PFNGLDEPTHRANGEFPROC)(GLfloat n, GLfloat f);
typedef void (APIENTRYP PFNGLTEXSTORAGE2DPROC)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);

/* GL_EXT_clip_control - not in GLES 3.2 core, but available as extension */
typedef void (APIENTRYP PFNGLCLIPCONTROLEXTPROC)(GLenum origin, GLenum depth);

/* GL_EXT_depth_clamp - enum not in GLES 3.2 core */
#ifndef GL_DEPTH_CLAMP
#define GL_DEPTH_CLAMP 0x864F
#endif

/* GL 1.x entry points are typed from SDL_opengl.h's prototypes and loaded like the rest: the Switch
 * has no libGL to link them from. */
#define GL_FUNCS(X) \
    X(__typeof__(&glBindTexture), glBindTexture) \
    X(__typeof__(&glClear), glClear) \
    X(__typeof__(&glClearColor), glClearColor) \
    X(PFNGLCLEARDEPTHFPROC, glClearDepthf) \
    X(__typeof__(&glClearStencil), glClearStencil) \
    X(__typeof__(&glColorMask), glColorMask) \
    X(__typeof__(&glCullFace), glCullFace) \
    X(__typeof__(&glDeleteTextures), glDeleteTextures) \
    X(__typeof__(&glDepthFunc), glDepthFunc) \
    X(__typeof__(&glDepthMask), glDepthMask) \
    X(PFNGLDEPTHRANGEFPROC, glDepthRangef) \
    X(__typeof__(&glDisable), glDisable) \
    X(__typeof__(&glDrawArrays), glDrawArrays) \
    X(__typeof__(&glDrawElements), glDrawElements) \
    X(__typeof__(&glEnable), glEnable) \
    X(__typeof__(&glFrontFace), glFrontFace) \
    X(__typeof__(&glGenTextures), glGenTextures) \
    X(__typeof__(&glGetError), glGetError) \
    X(__typeof__(&glGetString), glGetString) \
    X(__typeof__(&glGetIntegerv), glGetIntegerv) \
    X(PFNGLGETSTRINGIPROC, glGetStringi) \
    X(__typeof__(&glPixelStorei), glPixelStorei) \
    X(__typeof__(&glPolygonOffset), glPolygonOffset) \
    X(__typeof__(&glReadPixels), glReadPixels) \
    X(__typeof__(&glScissor), glScissor) \
    X(__typeof__(&glStencilFunc), glStencilFunc) \
    X(__typeof__(&glStencilMask), glStencilMask) \
    X(__typeof__(&glTexImage2D), glTexImage2D) \
    X(__typeof__(&glTexParameteri), glTexParameteri) \
    X(__typeof__(&glTexParameteriv), glTexParameteriv) \
    X(__typeof__(&glTexSubImage2D), glTexSubImage2D) \
    X(PFNGLTEXSTORAGE2DPROC, glTexStorage2D) \
    X(__typeof__(&glViewport), glViewport) \
    X(PFNGLCLIPCONTROLPROC, glClipControl) \
    X(PFNGLCLIPCONTROLEXTPROC, glClipControlEXT) \
    X(PFNGLGENBUFFERSPROC, glGenBuffers) \
    X(PFNGLBINDBUFFERPROC, glBindBuffer) \
    X(PFNGLBUFFERDATAPROC, glBufferData) \
    X(PFNGLBUFFERSUBDATAPROC, glBufferSubData) \
    X(PFNGLDELETEBUFFERSPROC, glDeleteBuffers) \
    X(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays) \
    X(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray) \
    X(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer) \
    X(PFNGLVERTEXATTRIBIPOINTERPROC, glVertexAttribIPointer) \
    X(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray) \
    X(PFNGLDISABLEVERTEXATTRIBARRAYPROC, glDisableVertexAttribArray) \
    X(PFNGLVERTEXATTRIB4FPROC, glVertexAttrib4f) \
    X(PFNGLCREATESHADERPROC, glCreateShader) \
    X(PFNGLSHADERSOURCEPROC, glShaderSource) \
    X(PFNGLCOMPILESHADERPROC, glCompileShader) \
    X(PFNGLGETSHADERIVPROC, glGetShaderiv) \
    X(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog) \
    X(PFNGLCREATEPROGRAMPROC, glCreateProgram) \
    X(PFNGLATTACHSHADERPROC, glAttachShader) \
    X(PFNGLBINDATTRIBLOCATIONPROC, glBindAttribLocation) \
    X(PFNGLLINKPROGRAMPROC, glLinkProgram) \
    X(PFNGLGETPROGRAMIVPROC, glGetProgramiv) \
    X(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog) \
    X(PFNGLUSEPROGRAMPROC, glUseProgram) \
    X(PFNGLDELETESHADERPROC, glDeleteShader) \
    X(PFNGLDELETEPROGRAMPROC, glDeleteProgram) \
    X(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays) \
    X(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation) \
    X(PFNGLUNIFORM1IPROC, glUniform1i) \
    X(PFNGLUNIFORM1FPROC, glUniform1f) \
    X(PFNGLUNIFORM2FPROC, glUniform2f) \
    X(PFNGLUNIFORM4FVPROC, glUniform4fv) \
    X(PFNGLUNIFORM1IVPROC, glUniform1iv) \
    X(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv) \
    X(PFNGLUNIFORMMATRIX3FVPROC, glUniformMatrix3fv) \
    X(PFNGLACTIVETEXTUREPROC, glActiveTexture) \
    X(PFNGLCOMPRESSEDTEXIMAGE2DPROC, glCompressedTexImage2D) \
    X(PFNGLCOMPRESSEDTEXSUBIMAGE2DPROC, glCompressedTexSubImage2D) \
    X(PFNGLGENERATEMIPMAPPROC, glGenerateMipmap) \
    X(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers) \
    X(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer) \
    X(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D) \
    X(PFNGLCHECKFRAMEBUFFERSTATUSPROC, glCheckFramebufferStatus) \
    X(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers) \
    X(PFNGLBLITFRAMEBUFFERPROC, glBlitFramebuffer) \
    X(PFNGLBLENDFUNCSEPARATEPROC, glBlendFuncSeparate) \
    X(PFNGLBLENDEQUATIONPROC, glBlendEquation) \
    X(PFNGLBLENDCOLORPROC, glBlendColor) \
    X(PFNGLSTENCILOPSEPARATEPROC, glStencilOpSeparate) \
    X(PFNGLDRAWELEMENTSBASEVERTEXPROC, glDrawElementsBaseVertex) \
    X(PFNGLGENSAMPLERSPROC, glGenSamplers) \
    X(PFNGLBINDSAMPLERPROC, glBindSampler) \
    X(PFNGLSAMPLERPARAMETERIPROC, glSamplerParameteri) \
    X(PFNGLSAMPLERPARAMETERFPROC, glSamplerParameterf) \
    X(PFNGLSAMPLERPARAMETERFVPROC, glSamplerParameterfv)

/* glPolygonMode is not available in OpenGL ES 3.2; provide a no-op stub. */
static inline void glPolygonMode_noop(GLenum face, GLenum mode) { (void)face; (void)mode; }

/* glClipControl is not in GLES 3.2 core; provide a no-op stub if neither core nor extension is available. */
static inline void glClipControl_noop(GLenum origin, GLenum depth) { (void)origin; (void)depth; }

#define GL_DECLARE(type, name) extern type p_##name;
GL_FUNCS(GL_DECLARE)
#undef GL_DECLARE
#ifndef GL_LOADER_IMPL
#define glBindTexture p_glBindTexture
#define glClear p_glClear
#define glClearColor p_glClearColor
#define glClearDepthf p_glClearDepthf
#define glClearStencil p_glClearStencil
#define glColorMask p_glColorMask
#define glCullFace p_glCullFace
#define glDeleteTextures p_glDeleteTextures
#define glDepthFunc p_glDepthFunc
#define glDepthMask p_glDepthMask
#define glDepthRangef p_glDepthRangef
#define glDisable p_glDisable
#define glDrawArrays p_glDrawArrays
#define glDrawElements p_glDrawElements
#define glEnable p_glEnable
#define glFrontFace p_glFrontFace
#define glGenTextures p_glGenTextures
#define glGetString p_glGetString
#define glGetIntegerv p_glGetIntegerv
#define glGetError p_glGetError
#define glGetStringi p_glGetStringi
#define glPixelStorei p_glPixelStorei
#define glPolygonMode glPolygonMode_noop
#define glPolygonOffset p_glPolygonOffset
#define glReadPixels p_glReadPixels
#define glScissor p_glScissor
#define glStencilFunc p_glStencilFunc
#define glStencilMask p_glStencilMask
#define glTexImage2D p_glTexImage2D
#define glTexParameteri p_glTexParameteri
#define glTexParameteriv p_glTexParameteriv
#define glTexSubImage2D p_glTexSubImage2D
#define glTexStorage2D p_glTexStorage2D
#define glViewport p_glViewport
/* glClipControl: prefer core, fall back to extension, else no-op */
#define glClipControl (p_glClipControl ? p_glClipControl : (p_glClipControlEXT ? p_glClipControlEXT : glClipControl_noop))
#define glGenBuffers p_glGenBuffers
#define glBindBuffer p_glBindBuffer
#define glBufferData p_glBufferData
#define glBufferSubData p_glBufferSubData
#define glDeleteBuffers p_glDeleteBuffers
#define glGenVertexArrays p_glGenVertexArrays
#define glBindVertexArray p_glBindVertexArray
#define glVertexAttribPointer p_glVertexAttribPointer
#define glVertexAttribIPointer p_glVertexAttribIPointer
#define glEnableVertexAttribArray p_glEnableVertexAttribArray
#define glDisableVertexAttribArray p_glDisableVertexAttribArray
#define glVertexAttrib4f p_glVertexAttrib4f
#define glCreateShader p_glCreateShader
#define glShaderSource p_glShaderSource
#define glCompileShader p_glCompileShader
#define glGetShaderiv p_glGetShaderiv
#define glGetShaderInfoLog p_glGetShaderInfoLog
#define glCreateProgram p_glCreateProgram
#define glAttachShader p_glAttachShader
#define glBindAttribLocation p_glBindAttribLocation
#define glLinkProgram p_glLinkProgram
#define glGetProgramiv p_glGetProgramiv
#define glGetProgramInfoLog p_glGetProgramInfoLog
#define glUseProgram p_glUseProgram
#define glDeleteShader p_glDeleteShader
#define glDeleteProgram p_glDeleteProgram
#define glDeleteVertexArrays p_glDeleteVertexArrays
#define glGetUniformLocation p_glGetUniformLocation
#define glUniform1i p_glUniform1i
#define glUniform1f p_glUniform1f
#define glUniform2f p_glUniform2f
#define glUniform4fv p_glUniform4fv
#define glUniform1iv p_glUniform1iv
#define glUniformMatrix4fv p_glUniformMatrix4fv
#define glUniformMatrix3fv p_glUniformMatrix3fv
#define glActiveTexture p_glActiveTexture
#define glCompressedTexImage2D p_glCompressedTexImage2D
#define glCompressedTexSubImage2D p_glCompressedTexSubImage2D
#define glGenerateMipmap p_glGenerateMipmap
#define glGenFramebuffers p_glGenFramebuffers
#define glBindFramebuffer p_glBindFramebuffer
#define glFramebufferTexture2D p_glFramebufferTexture2D
#define glCheckFramebufferStatus p_glCheckFramebufferStatus
#define glDeleteFramebuffers p_glDeleteFramebuffers
#define glBlitFramebuffer p_glBlitFramebuffer
#define glBlendFuncSeparate p_glBlendFuncSeparate
#define glBlendEquation p_glBlendEquation
#define glBlendColor p_glBlendColor
#define glStencilOpSeparate p_glStencilOpSeparate
#define glDrawElementsBaseVertex p_glDrawElementsBaseVertex
#define glGenSamplers p_glGenSamplers
#define glBindSampler p_glBindSampler
#define glSamplerParameteri p_glSamplerParameteri
#define glSamplerParameterf p_glSamplerParameterf
#define glSamplerParameterfv p_glSamplerParameterfv
#endif

void gl_load(void);

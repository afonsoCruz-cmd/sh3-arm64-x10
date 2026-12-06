#define GL_LOADER_IMPL
#include "gl.h"
#include "../runtime/rt.h"

#define GL_DEFINE(type, name) type p_##name;
GL_FUNCS(GL_DEFINE)

void gl_load(void) {
#define GL_LOAD_FN(type, name) p_##name = (type)SDL_GL_GetProcAddress(#name);
    GL_FUNCS(GL_LOAD_FN)
    /* glClipControl is not in GLES 3.2 core; fall back to EXT extension.
     * If neither is available, the no-op stub in gl.h will be used. */
    if (!p_glClipControl) p_glClipControl = (PFNGLCLIPCONTROLPROC)SDL_GL_GetProcAddress("glClipControlEXT");
    /* Log missing non-critical functions for debugging. */
    if (!p_glClipControl) rt_log("GL: glClipControl not available (no core or EXT), using no-op");
    if (!p_glClipControlEXT) rt_log("GL: glClipControlEXT not available");
}

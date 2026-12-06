/* Optional, targeted diagnostics for the embedded 128x128 P8 cursor atlas.
 * No work is done unless SH3_CURSOR_DEBUG or SH3_CURSOR_DUMP is set. */
#include "d3d8.h"

static int enabled;
static int initialized;
static const char *dump_dir;

int cursor_debug_enabled(void) {
    if (!initialized) {
        const char *debug = getenv("SH3_CURSOR_DEBUG");
        dump_dir = getenv("SH3_CURSOR_DUMP");
        enabled = (debug && strcmp(debug, "0")) || (dump_dir && *dump_dir);
        initialized = 1;
    }
    return enabled;
}

int cursor_debug_texture(const Res *t) {
    return t && t->fmt == FMT_P8 && t->w == 128 && t->h == 128;
}

static uint32_t hash_bytes(const void *data, size_t size) {
    const uint8_t *p = data;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < size; i++) h = (h ^ p[i]) * 16777619u;
    return h;
}

static unsigned palette_alpha_entries(const uint32_t *pal) {
    unsigned n = 0;
    if (pal) for (int i = 0; i < 256; i++) n += (pal[i] & 0xFF000000u) != 0;
    return n;
}

void cursor_debug_palette(uint32_t old_palette, uint32_t new_palette) {
    if (!cursor_debug_enabled() || !cursor_debug_texture(res_of(dev->tex[0]))) return;
    const uint32_t *pal = new_palette < 65536 ? dev->palette[new_palette] : NULL;
    rt_log("CURSOR palette frame=%d old=%u new=%u entries=%p alpha_entries=%u hash=%08X ret=%08X",
           rt_frame, old_palette, new_palette, (const void *)pal, palette_alpha_entries(pal),
           pal ? hash_bytes(pal, 1024) : 0, MEM32(g_esp));
}

static void dump_path(char *out, size_t out_size, const char *base, const char *suffix) {
    snprintf(out, out_size, "%s%s", base, suffix);
}

static void dump_blob(const char *path, const void *data, size_t size) {
    FILE *f = fopen(path, "wb");
    if (!f) {
        rt_log("CURSOR dump: cannot open %s", path);
        return;
    }
    if (size && fwrite(data, 1, size, f) != size) rt_log("CURSOR dump: short write %s", path);
    fclose(f);
}

static void dump_images(const char *base, const Res *s, const uint32_t *rgba) {
    char path[1024];
    uint8_t *rgb = malloc(3u * s->w * s->h);
    uint8_t *alpha = malloc(s->w * s->h);
    if (!rgb || !alpha) {
        free(rgb);
        free(alpha);
        rt_log("CURSOR dump: out of memory");
        return;
    }
    const uint8_t *px = (const uint8_t *)rgba;
    for (uint32_t i = 0; i < s->w * s->h; i++) {
        rgb[i * 3] = px[i * 4];
        rgb[i * 3 + 1] = px[i * 4 + 1];
        rgb[i * 3 + 2] = px[i * 4 + 2];
        alpha[i] = px[i * 4 + 3];
    }

    dump_path(path, sizeof path, base, "_rgba.ppm");
    FILE *f = fopen(path, "wb");
    if (f) {
        fprintf(f, "P6 %u %u 255\n", s->w, s->h);
        fwrite(rgb, 3u * s->w * s->h, 1, f);
        fclose(f);
    } else rt_log("CURSOR dump: cannot open %s", path);

    dump_path(path, sizeof path, base, "_alpha.pgm");
    f = fopen(path, "wb");
    if (f) {
        fprintf(f, "P5 %u %u 255\n", s->w, s->h);
        fwrite(alpha, s->w * s->h, 1, f);
        fclose(f);
    } else rt_log("CURSOR dump: cannot open %s", path);

    dump_path(path, sizeof path, base, "_rgba.bin");
    dump_blob(path, rgba, 4u * s->w * s->h);
    dump_path(path, sizeof path, base, "_indices.bin");
    dump_blob(path, GPTR(s->mem), s->w * s->h);
    const uint32_t *pal = dev->palette[dev->cur_palette];
    if (pal) {
        dump_path(path, sizeof path, base, "_palette.bin");
        dump_blob(path, pal, 1024);
    }
    free(rgb);
    free(alpha);
}

void cursor_debug_upload(const Res *t, const Res *s, const uint32_t *rgba) {
    if (!cursor_debug_enabled() || !cursor_debug_texture(t) || s->level || s->face) return;
    const uint8_t *px = (const uint8_t *)rgba;
    const uint32_t *pal = dev->palette[dev->cur_palette];
    unsigned whole_nonzero = 0, crop_nonzero = 0, crop_zero = 0;
    unsigned whole_min = 255, whole_max = 0, crop_min = 255, crop_max = 0;
    for (uint32_t i = 0; i < s->w * s->h; i++) {
        unsigned a = px[i * 4 + 3];
        whole_nonzero += a != 0;
        if (a < whole_min) whole_min = a;
        if (a > whole_max) whole_max = a;
    }
    for (uint32_t y = 64; y < 128; y++) {
        for (uint32_t x = 96; x < 128; x++) {
            unsigned a = px[(y * s->w + x) * 4 + 3];
            crop_nonzero += a != 0;
            crop_zero += a == 0;
            if (a < crop_min) crop_min = a;
            if (a > crop_max) crop_max = a;
        }
    }
    rt_log("CURSOR upload frame=%d tex=%08X level=%u palette=%u pal_ver=%u/%u pal_hash=%08X index_hash=%08X rgba_hash=%08X",
           rt_frame, t->obj, s->level, dev->cur_palette, t->pal_ver, dev->pal_version[dev->cur_palette],
           pal ? hash_bytes(pal, 1024) : 0, hash_bytes(GPTR(s->mem), s->w * s->h),
           hash_bytes(rgba, 4u * s->w * s->h));
    rt_log("CURSOR alpha whole: nonzero=%u range=%u..%u; id7(96,64,32,64): zero=%u nonzero=%u range=%u..%u",
           whole_nonzero, whole_min, whole_max, crop_zero, crop_nonzero, crop_min, crop_max);

    if (dump_dir && *dump_dir) {
        char base[896];
        snprintf(base, sizeof base, "%s/cursor_f%05d_t%08X_p%05u_v%05u", dump_dir, rt_frame, t->obj,
                 dev->cur_palette, t->pal_ver);
        dump_images(base, s, rgba);
        rt_log("CURSOR dump frame=%d prefix=%s", rt_frame, base);
    }
}

int cursor_debug_draw(uint32_t primitive, uint32_t start, uint32_t primitives, uint32_t vertices) {
    if (!cursor_debug_enabled() || dev->vs != 0x144) return 0;
    Res *t = res_of(dev->tex[0]);
    if (!cursor_debug_texture(t)) return 0;
    const uint32_t *rs = dev->rs, *ts = dev->tss[0];
    rt_log("CURSOR draw frame=%d ret=%08X prim=%u start=%u primitives=%u vertices=%u tex=%08X fmt=%u %ux%u palette=%u pal_ver=%u/%u",
           rt_frame, MEM32(g_esp), primitive, start, primitives, vertices, t->obj, t->fmt, t->w, t->h,
           dev->cur_palette, t->pal_ver, dev->pal_version[dev->cur_palette]);
    rt_log("CURSOR state rt=%08X ds=%08X vp=(%.1f,%.1f,%.1f,%.1f) z=(%.3f,%.3f) vs=%08X ps=%08X stride=%u",
           dev->rt, dev->ds, dev->vp_x, dev->vp_y, dev->vp_w, dev->vp_h, dev->vp_minz, dev->vp_maxz,
           dev->vs, dev->ps, dev->stride[0]);
    rt_log("CURSOR rs z=%u zw=%u at=%u af=%u aref=%u blend=%u src=%u dst=%u cull=%u zfunc=%u fog=%u cw=%08X",
           rs[7], rs[14], rs[15], rs[25], rs[24], rs[27], rs[19], rs[20], rs[22], rs[23], rs[28], rs[168]);
    rt_log("CURSOR stage0 color=(%u,%u,%u,%u) alpha=(%u,%u,%u,%u) result=%u tfactor=%08X",
           ts[1], ts[2], ts[3], ts[26], ts[4], ts[5], ts[6], ts[27], ts[28], rs[60]);

    Res *vb = res_of(dev->stream[0]);
    uint32_t stride = dev->stride[0];
    if (!vb || !vb->mem || stride < 28 || (uint64_t)start * stride > vb->size) {
        rt_log("CURSOR vertices: invalid VBO=%08X mem=%08X size=%u stride=%u start=%u",
               vb ? vb->obj : 0, vb ? vb->mem : 0, vb ? vb->size : 0, stride, start);
        return 1;
    }
    uint32_t available = (vb->size - start * stride) / stride;
    uint32_t n = vertices < 4 ? vertices : 4;
    if (n > available) n = available;
    for (uint32_t i = 0; i < n; i++) {
        uint32_t va = vb->mem + (start + i) * stride;
        rt_log("CURSOR v%u xyzrhw=(%.3f,%.3f,%.6f,%.6f) diffuse=%08X uv=(%.6f,%.6f)", i,
               MEMF(va), MEMF(va + 4), MEMF(va + 8), MEMF(va + 12), MEM32(va + 16),
               MEMF(va + 20), MEMF(va + 24));
    }
    if (n < (vertices < 4 ? vertices : 4))
        rt_log("CURSOR vertices: draw exceeds guest VBO (available=%u requested=%u)", available, vertices);
    return 1;
}

void cursor_debug_gl(const char *stage) {
    for (unsigned i = 0; i < 8; i++) {
        GLenum error = glGetError();
        if (error == GL_NO_ERROR) break;
        rt_log("CURSOR GL error frame=%d stage=%s error=0x%04X", rt_frame, stage, error);
    }
}

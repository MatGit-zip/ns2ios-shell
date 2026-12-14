/* Anamorphic widescreen presentation and centred 16:9 UI compensation (BotW 1.9.0 camera aspect, dm/games/01007EF00011E000/patches.py camera_aspect).
 * Ported from ComicBit's seedds/nxnative PR #817 (zelda-native-widescreen); the UI squeeze there is adapted from MacNativeGames' totk_ui_squeeze.h / nvn_mtl.m,
 * Copyright (c) 2026 MacNativeGames contributors, MIT license (https://github.com/ly05010419/MacNativeGames).
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#pragma once
#include <math.h>

typedef struct { double x, y, w, h; } nvn_aspect_rect;

/* A final UI canvas candidate: a 16:9 colour target of at least 640 wide, mip level 0, no depth, of a format the caller accepts. */
static inline int nvn_aspect_canvas_candidate(double w, double h, unsigned level, int depth, int format_ok) {
    return format_ok && w >= 640 && h > 0 && fabs(w / h * 9 / 16 - 1) < 0.01 && level == 0 && !depth;
}

/* Horizontal / vertical squeeze of a layout quad so the HUD keeps its 16:9 proportions in a picture stretched to the effective aspect. */
static inline void nvn_aspect_ui_scale(double effective, double *x, double *y) {
    double f = effective > 0 && isfinite(effective) ? effective / (16.0 / 9.0) : 1;
    *x = f > 1.001 ? 1 / f : 1;
    *y = f < 0.999 ? f : 1;
}

/* r scaled about the centre of a tw x th target */
static inline nvn_aspect_rect nvn_aspect_ui_rect(nvn_aspect_rect r, double tw, double th, double x, double y) {
    return (nvn_aspect_rect){tw / 2 + (r.x - tw / 2) * x, th / 2 + (r.y - th / 2) * y, r.w * x, r.h * y};
}

/* Canvas quads are layouts, except GPU-rendered scene pictures (the menus' blurred scene). Fullscreen triangles (3 vertices) and world geometry stay untouched. */
static inline int nvn_aspect_ui_draw(int canvas, unsigned count, int scene_picture) {
    return canvas && count == 6 && !scene_picture;
}

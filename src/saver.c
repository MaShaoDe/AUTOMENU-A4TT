/*
 * Copyright (c) 2026, FerienBSD aka Marcel Sauder
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 *    list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "saver.h"

static const char glyphs[] =
    "0123456789abcdefghijklmnopqrstuvwxyz:.=*+-<>|/\\\"_^~#$%&";

struct saver {
    int rows, cols, lanes, len, horiz;
    unsigned rng;
    char *ch;               /* current character per cell */
    unsigned char *br;      /* brightness 0..255 */
    char *shown_ch;         /* what the terminal shows now */
    unsigned char *shown_lv;
    int *head, *spd, *cnt, *fade;
    char *out;
    size_t out_cap;
};

#define CELL(s, l, p) ((s)->horiz ? (size_t)(l) * (s)->cols + (p) : (size_t)(p) * (s)->cols + (l))

static unsigned rnd(saver_t *s, unsigned n)     /* xorshift32, 0 <= result < n */
{
    unsigned x = s->rng;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    s->rng = x;
    return x % n;
}

static char rnd_glyph(saver_t *s) { return glyphs[rnd(s, sizeof glyphs - 1)]; }

/* 0 = empty, 1 = dim, 2 = normal, 3 = bright */
static int level(const saver_t *s, size_t i, int is_head)
{
    unsigned char b = s->br[i];
    if (b == 0) return 0;
    if (is_head || b > 170) return 3;
    return (b > 60) ? 2 : 1;
}

saver_t *saver_create(int rows, int cols, int horizontal, unsigned seed)
{
    if (rows < 2 || cols < 2 || rows > 1000 || cols > 1000) return NULL;
    saver_t *s = calloc(1, sizeof *s);
    if (!s) return NULL;
    s->rows = rows; s->cols = cols; s->horiz = horizontal ? 1 : 0;
    s->lanes = s->horiz ? rows : cols;
    s->len = s->horiz ? cols : rows;
    s->rng = seed ? seed : 2463534242u;
    size_t cells = (size_t)rows * cols;
    s->ch = calloc(cells, 1);
    s->br = calloc(cells, 1);
    s->shown_ch = malloc(cells);
    s->shown_lv = calloc(cells, 1);
    s->head = malloc(sizeof(int) * (size_t)s->lanes);
    s->spd = calloc((size_t)s->lanes, sizeof(int));
    s->cnt = calloc((size_t)s->lanes, sizeof(int));
    s->fade = calloc((size_t)s->lanes, sizeof(int));
    s->out_cap = cells * 24 + 64;           /* worst case: cursor move + colour + char */
    s->out = malloc(s->out_cap);
    if (!s->ch || !s->br || !s->shown_ch || !s->shown_lv || !s->head || !s->spd ||
        !s->cnt || !s->fade || !s->out) {
        saver_destroy(s);
        return NULL;
    }
    memset(s->shown_ch, ' ', cells);
    for (int l = 0; l < s->lanes; l++) s->head[l] = -1;
    return s;
}

void saver_destroy(saver_t *s)
{
    if (!s) return;
    free(s->ch); free(s->br); free(s->shown_ch); free(s->shown_lv);
    free(s->head); free(s->spd); free(s->cnt); free(s->fade); free(s->out);
    free(s);
}

const char *saver_first(saver_t *s, size_t *len)
{
    static const char start[] = "\033[0m\033[40m\033[2J\033[H\033[?25l";
    *len = sizeof start - 1;
    (void)s;
    return start;
}

static void advance(saver_t *s)
{
    for (int l = 0; l < s->lanes; l++) {
        for (int p = 0; p < s->len; p++) {           /* trail fades out */
            unsigned char *b = &s->br[CELL(s, l, p)];
            if (*b > 0) *b = (*b > s->fade[l]) ? (unsigned char)(*b - s->fade[l]) : 0;
        }
        if (s->head[l] < 0) {                        /* maybe start a new drop */
            if (rnd(s, s->horiz ? 15 : 40) == 0) {
                s->head[l] = 0;
                s->spd[l] = 1 + (int)rnd(s, 3);
                s->fade[l] = 6 + (int)rnd(s, 14);
                s->cnt[l] = 0;
            }
            continue;
        }
        if (++s->cnt[l] >= s->spd[l]) {
            s->cnt[l] = 0;
            size_t i = CELL(s, l, s->head[l]);
            s->ch[i] = rnd_glyph(s);
            s->br[i] = 255;
            if (++s->head[l] >= s->len) s->head[l] = -1;
        }
        if (rnd(s, 8) == 0) {                        /* a trail character flickers */
            size_t i = CELL(s, l, (int)rnd(s, (unsigned)s->len));
            if (s->br[i] > 0) s->ch[i] = rnd_glyph(s);
        }
    }
}

const char *saver_step(saver_t *s, size_t *len)
{
    static const char *const sgr[4] = { "\033[0;40m", "\033[2;32;40m", "\033[0;32;40m", "\033[1;32;40m" };
    advance(s);

    size_t n = 0;
    int cur_lv = -1, next_x = -1, next_y = -1;
    for (int y = 0; y < s->rows; y++) {
        for (int x = 0; x < s->cols; x++) {
            if (y == s->rows - 1 && x == s->cols - 1) continue;   /* no scroll in the corner */
            int l = s->horiz ? y : x, p = s->horiz ? x : y;
            size_t i = CELL(s, l, p);
            int lv = level(s, i, s->head[l] > 0 && p == s->head[l] - 1);
            char c = lv ? s->ch[i] : ' ';
            if (lv == s->shown_lv[y * s->cols + x] && c == s->shown_ch[y * s->cols + x])
                continue;
            s->shown_lv[y * s->cols + x] = (unsigned char)lv;
            s->shown_ch[y * s->cols + x] = c;
            if (x != next_x || y != next_y)
                n += (size_t)snprintf(s->out + n, s->out_cap - n, "\033[%d;%dH", y + 1, x + 1);
            if (lv != cur_lv) {
                size_t k = strlen(sgr[lv]);
                memcpy(s->out + n, sgr[lv], k);
                n += k;
                cur_lv = lv;
            }
            s->out[n++] = c;
            next_x = x + 1; next_y = y;
        }
    }
    *len = n;
    return s->out;
}

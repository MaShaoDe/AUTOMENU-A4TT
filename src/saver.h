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

/* Matrix screensaver. Plain ANSI output, no curses, no OS calls except for the
 * seed. It only builds frames into a buffer, so it can also run on the ESP32. */
#ifndef AUTOMENU_SAVER_H
#define AUTOMENU_SAVER_H

#include <stddef.h>

typedef struct saver saver_t;

/* rows, cols: terminal size. horizontal: 0 = falls down, 1 = runs left to right.
 * Returns NULL on a bad size or when out of memory. */
saver_t *saver_create(int rows, int cols, int horizontal, unsigned seed);
void saver_destroy(saver_t *s);

/* The screen to start with (clear, black background). Valid until the next call. */
const char *saver_first(saver_t *s, size_t *len);
/* Advances one step (about every 50 ms) and returns only the changed cells.
 * Valid until the next call. */
const char *saver_step(saver_t *s, size_t *len);

#endif

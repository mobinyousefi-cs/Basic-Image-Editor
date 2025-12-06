/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      include/utils.h
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Utility helpers: memory allocation wrappers, clamping, and logging.
 *
 *  Usage:
 *      #include "utils.h"
 *
 *  Notes:
 *      - safe_malloc/safe_calloc terminate the program on OOM.
 *
 * ===========================================================
 */

#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/* Abort program with error message (fprintf to stderr + exit). */
void fatal(const char *msg);

/* Safe allocation helpers (abort on failure). */
void *safe_malloc(size_t size);
void *safe_calloc(size_t count, size_t size);

/* Clamp integer to [min_val, max_val]. */
int clamp_int(int value, int min_val, int max_val);

/* Clamp unsigned char to [0, 255]. */
unsigned char clamp_u8_int(int value);

#endif /* UTILS_H */

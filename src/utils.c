/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      src/utils.c
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of utility helpers (memory, clamping, logging).
 *
 *  Usage:
 *      Linked into the Basic Image Editor executable.
 *
 *  Notes:
 *      - fatal() always terminates with EXIT_FAILURE.
 *
 * ===========================================================
 */

#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

void fatal(const char *msg)
{
    if (msg != NULL)
    {
        fprintf(stderr, "Fatal error: %s\n", msg);
    }
    else
    {
        fprintf(stderr, "Fatal error: (no message)\n");
    }
    exit(EXIT_FAILURE);
}

void *safe_malloc(size_t size)
{
    void *ptr = malloc(size);
    if (!ptr)
    {
        fatal("Out of memory (safe_malloc)");
    }
    return ptr;
}

void *safe_calloc(size_t count, size_t size)
{
    void *ptr = calloc(count, size);
    if (!ptr)
    {
        fatal("Out of memory (safe_calloc)");
    }
    return ptr;
}

int clamp_int(int value, int min_val, int max_val)
{
    if (value < min_val)
    {
        return min_val;
    }
    if (value > max_val)
    {
        return max_val;
    }
    return value;
}

unsigned char clamp_u8_int(int value)
{
    if (value < 0)
    {
        return 0u;
    }
    if (value > 255)
    {
        return 255u;
    }
    return (unsigned char)value;
}

/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      include/image.h
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Image structure and BMP load/save API.
 *
 *  Usage:
 *      #include "image.h"
 *
 *  Notes:
 *      - Supports 24-bit uncompressed BMP format.
 *      - Pixels are stored as interleaved RGB (row-major, top-down).
 *
 * ===========================================================
 */

#ifndef IMAGE_H
#define IMAGE_H

#include <stdbool.h>

typedef struct
{
    int width;
    int height;
    unsigned char *data; /* RGB triplets, size = width * height * 3 */
} Image;

/* Allocate a new blank image (pixels initialized to 0). */
Image *img_create(int width, int height);

/* Free image memory. Safe to call with NULL. */
void img_free(Image *img);

/* Load 24-bit uncompressed BMP image from disk. Returns NULL on error. */
Image *img_load_bmp(const char *path);

/* Save image as 24-bit uncompressed BMP. Returns true on success. */
bool img_save_bmp(const char *path, const Image *img);

#endif /* IMAGE_H */

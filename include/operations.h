/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      include/operations.h
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Core image manipulation routines (crop, resize, color adjustments).
 *
 *  Usage:
 *      #include "operations.h"
 *
 *  Notes:
 *      - All APIs either modify the image in-place or return a new Image*.
 *      - Caller is responsible for freeing newly allocated images.
 *
 * ===========================================================
 */

#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "image.h"

/* Create a cropped copy of the image. Returns NULL on invalid parameters. */
Image *img_crop(const Image *src, int x, int y, int w, int h);

/* Create a resized copy using nearest-neighbor interpolation. */
Image *img_resize_nearest(const Image *src, int new_width, int new_height);

/* Convert image to grayscale in-place (luminance-based). */
void img_to_grayscale(Image *img);

/* Adjust brightness in-place: delta in [-255, 255]. */
void img_adjust_brightness(Image *img, int delta);

/* Adjust contrast in-place: factor > 0 (e.g., 0.5, 1.0, 1.5, 2.0). */
void img_adjust_contrast(Image *img, float factor);

#endif /* OPERATIONS_H */

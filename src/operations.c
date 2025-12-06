/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      src/operations.c
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Core image transforms: crop, resize, grayscale, brightness, contrast.
 *
 *  Usage:
 *      Linked into the Basic Image Editor executable.
 *
 *  Notes:
 *      - All operations assume 8-bit per channel RGB images.
 *
 * ===========================================================
 */

#include "operations.h"
#include "utils.h"

#include <math.h>
#include <stddef.h>

Image *img_crop(const Image *src, int x, int y, int w, int h)
{
    if (!src || !src->data)
    {
        return NULL;
    }

    if (w <= 0 || h <= 0)
    {
        return NULL;
    }

    if (x < 0 || y < 0 || x + w > src->width || y + h > src->height)
    {
        return NULL;
    }

    Image *dst = img_create(w, h);
    if (!dst)
    {
        return NULL;
    }

    for (int j = 0; j < h; ++j)
    {
        const unsigned char *src_row =
            src->data + (size_t)(y + j) * (size_t)src->width * 3u + (size_t)x * 3u;
        unsigned char *dst_row =
            dst->data + (size_t)j * (size_t)w * 3u;

        for (int i = 0; i < w; ++i)
        {
            dst_row[i * 3 + 0] = src_row[i * 3 + 0];
            dst_row[i * 3 + 1] = src_row[i * 3 + 1];
            dst_row[i * 3 + 2] = src_row[i * 3 + 2];
        }
    }

    return dst;
}

Image *img_resize_nearest(const Image *src, int new_width, int new_height)
{
    if (!src || !src->data)
    {
        return NULL;
    }

    if (new_width <= 0 || new_height <= 0)
    {
        return NULL;
    }

    Image *dst = img_create(new_width, new_height);
    if (!dst)
    {
        return NULL;
    }

    float x_scale = (float)src->width / (float)new_width;
    float y_scale = (float)src->height / (float)new_height;

    for (int y = 0; y < new_height; ++y)
    {
        int src_y = (int)(y * y_scale);
        src_y = clamp_int(src_y, 0, src->height - 1);

        for (int x = 0; x < new_width; ++x)
        {
            int src_x = (int)(x * x_scale);
            src_x = clamp_int(src_x, 0, src->width - 1);

            const unsigned char *src_px =
                src->data + ((size_t)src_y * (size_t)src->width + (size_t)src_x) * 3u;
            unsigned char *dst_px =
                dst->data + ((size_t)y * (size_t)new_width + (size_t)x) * 3u;

            dst_px[0] = src_px[0];
            dst_px[1] = src_px[1];
            dst_px[2] = src_px[2];
        }
    }

    return dst;
}

void img_to_grayscale(Image *img)
{
    if (!img || !img->data)
    {
        return;
    }

    int total = img->width * img->height;

    for (int i = 0; i < total; ++i)
    {
        unsigned char *px = img->data + (size_t)i * 3u;
        int r = px[0];
        int g = px[1];
        int b = px[2];

        int gray = (int)(0.299 * r + 0.587 * g + 0.114 * b);
        unsigned char g8 = clamp_u8_int(gray);

        px[0] = g8;
        px[1] = g8;
        px[2] = g8;
    }
}

void img_adjust_brightness(Image *img, int delta)
{
    if (!img || !img->data || delta == 0)
    {
        return;
    }

    int total = img->width * img->height;

    for (int i = 0; i < total; ++i)
    {
        unsigned char *px = img->data + (size_t)i * 3u;

        px[0] = clamp_u8_int((int)px[0] + delta);
        px[1] = clamp_u8_int((int)px[1] + delta);
        px[2] = clamp_u8_int((int)px[2] + delta);
    }
}

void img_adjust_contrast(Image *img, float factor)
{
    if (!img || !img->data)
    {
        return;
    }

    if (factor <= 0.0f)
    {
        return;
    }

    int total = img->width * img->height;

    for (int i = 0; i < total; ++i)
    {
        unsigned char *px = img->data + (size_t)i * 3u;

        int r = px[0];
        int g = px[1];
        int b = px[2];

        int r_adj = (int)((r - 128) * factor + 128);
        int g_adj = (int)((g - 128) * factor + 128);
        int b_adj = (int)((b - 128) * factor + 128);

        px[0] = clamp_u8_int(r_adj);
        px[1] = clamp_u8_int(g_adj);
        px[2] = clamp_u8_int(b_adj);
    }
}

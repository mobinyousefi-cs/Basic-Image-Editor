/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      src/image.c
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      BMP image loading/saving and basic image allocation utilities.
 *
 *  Usage:
 *      Linked into the Basic Image Editor executable.
 *
 *  Notes:
 *      - Only 24-bit uncompressed BMP is supported.
 *      - BMP is stored bottom-up; converted to top-down in memory.
 *
 * ===========================================================
 */

#include "image.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* Ensure no padding in these on-disk structures. */
#pragma pack(push, 1)
typedef struct
{
    uint16_t bfType;      /* "BM" = 0x4D42 */
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
} BmpFileHeader;

typedef struct
{
    uint32_t biSize;          /* should be 40 for BITMAPINFOHEADER */
    int32_t  biWidth;
    int32_t  biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;      /* must be 24 */
    uint32_t biCompression;   /* 0 = BI_RGB (no compression) */
    uint32_t biSizeImage;
    int32_t  biXPelsPerMeter;
    int32_t  biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BmpInfoHeader;
#pragma pack(pop)

Image *img_create(int width, int height)
{
    if (width <= 0 || height <= 0)
    {
        return NULL;
    }

    Image *img = (Image *)safe_malloc(sizeof(Image));
    img->width = width;
    img->height = height;
    img->data = (unsigned char *)safe_calloc((size_t)width * (size_t)height, 3u);
    return img;
}

void img_free(Image *img)
{
    if (!img)
    {
        return;
    }
    free(img->data);
    img->data = NULL;
    free(img);
}

static int compute_padded_row_size(int width)
{
    int raw = width * 3;
    int padded = (raw + 3) & ~3;
    return padded;
}

Image *img_load_bmp(const char *path)
{
    if (!path)
    {
        fprintf(stderr, "img_load_bmp: path is NULL\n");
        return NULL;
    }

    FILE *fp = fopen(path, "rb");
    if (!fp)
    {
        fprintf(stderr, "Failed to open input BMP: %s\n", path);
        return NULL;
    }

    BmpFileHeader file_header;
    BmpInfoHeader info_header;

    if (fread(&file_header, sizeof(BmpFileHeader), 1, fp) != 1)
    {
        fprintf(stderr, "Failed to read BMP file header\n");
        fclose(fp);
        return NULL;
    }

    if (file_header.bfType != 0x4D42u)
    {
        fprintf(stderr, "Not a BMP file (bfType mismatch)\n");
        fclose(fp);
        return NULL;
    }

    if (fread(&info_header, sizeof(BmpInfoHeader), 1, fp) != 1)
    {
        fprintf(stderr, "Failed to read BMP info header\n");
        fclose(fp);
        return NULL;
    }

    if (info_header.biBitCount != 24)
    {
        fprintf(stderr, "Unsupported BMP bit depth: %u (expected 24)\n",
                (unsigned)info_header.biBitCount);
        fclose(fp);
        return NULL;
    }

    if (info_header.biCompression != 0)
    {
        fprintf(stderr, "Unsupported BMP compression (expected BI_RGB)\n");
        fclose(fp);
        return NULL;
    }

    int width = info_header.biWidth;
    int height = info_header.biHeight;

    int abs_height;
    int bottom_up;
    if (height < 0)
    {
        abs_height = -height;
        bottom_up = 0;
    }
    else
    {
        abs_height = height;
        bottom_up = 1;
    }

    if (width <= 0 || abs_height <= 0)
    {
        fprintf(stderr, "Invalid BMP dimensions: %dx%d\n", width, height);
        fclose(fp);
        return NULL;
    }

    Image *img = img_create(width, abs_height);
    if (!img)
    {
        fclose(fp);
        return NULL;
    }

    if (fseek(fp, (long)file_header.bfOffBits, SEEK_SET) != 0)
    {
        fprintf(stderr, "Failed to seek to BMP pixel data\n");
        img_free(img);
        fclose(fp);
        return NULL;
    }

    int padded_row_size = compute_padded_row_size(width);
    unsigned char *row_buffer = (unsigned char *)safe_malloc((size_t)padded_row_size);

    for (int y = 0; y < abs_height; ++y)
    {
        if (fread(row_buffer, (size_t)padded_row_size, 1, fp) != 1)
        {
            fprintf(stderr, "Unexpected end of file while reading pixel data\n");
            free(row_buffer);
            img_free(img);
            fclose(fp);
            return NULL;
        }

        int dst_y = bottom_up ? (abs_height - 1 - y) : y;
        unsigned char *dst_row = img->data + (size_t)dst_y * (size_t)width * 3u;

        for (int x = 0; x < width; ++x)
        {
            unsigned char b = row_buffer[x * 3 + 0];
            unsigned char g = row_buffer[x * 3 + 1];
            unsigned char r = row_buffer[x * 3 + 2];

            dst_row[x * 3 + 0] = r;
            dst_row[x * 3 + 1] = g;
            dst_row[x * 3 + 2] = b;
        }
    }

    free(row_buffer);
    fclose(fp);
    return img;
}

bool img_save_bmp(const char *path, const Image *img)
{
    if (!path || !img || !img->data)
    {
        fprintf(stderr, "img_save_bmp: invalid arguments\n");
        return false;
    }

    FILE *fp = fopen(path, "wb");
    if (!fp)
    {
        fprintf(stderr, "Failed to open output BMP for writing: %s\n", path);
        return false;
    }

    int width = img->width;
    int height = img->height;
    int padded_row_size = compute_padded_row_size(width);
    uint32_t pixel_data_size = (uint32_t)padded_row_size * (uint32_t)height;

    BmpFileHeader file_header;
    BmpInfoHeader info_header;

    memset(&file_header, 0, sizeof(file_header));
    memset(&info_header, 0, sizeof(info_header));

    file_header.bfType = 0x4D42u;
    file_header.bfOffBits = sizeof(BmpFileHeader) + sizeof(BmpInfoHeader);
    file_header.bfSize = file_header.bfOffBits + pixel_data_size;

    info_header.biSize = sizeof(BmpInfoHeader);
    info_header.biWidth = width;
    info_header.biHeight = height; /* bottom-up */
    info_header.biPlanes = 1;
    info_header.biBitCount = 24;
    info_header.biCompression = 0;
    info_header.biSizeImage = pixel_data_size;

    if (fwrite(&file_header, sizeof(file_header), 1, fp) != 1 ||
        fwrite(&info_header, sizeof(info_header), 1, fp) != 1)
    {
        fprintf(stderr, "Failed to write BMP headers\n");
        fclose(fp);
        return false;
    }

    unsigned char *row_buffer = (unsigned char *)safe_calloc((size_t)padded_row_size, 1u);

    for (int y = 0; y < height; ++y)
    {
        int src_y = height - 1 - y; /* convert top-down to bottom-up */
        const unsigned char *src_row = img->data + (size_t)src_y * (size_t)width * 3u;

        for (int x = 0; x < width; ++x)
        {
            unsigned char r = src_row[x * 3 + 0];
            unsigned char g = src_row[x * 3 + 1];
            unsigned char b = src_row[x * 3 + 2];

            row_buffer[x * 3 + 0] = b;
            row_buffer[x * 3 + 1] = g;
            row_buffer[x * 3 + 2] = r;
        }

        if (fwrite(row_buffer, (size_t)padded_row_size, 1, fp) != 1)
        {
            fprintf(stderr, "Failed to write BMP pixel data\n");
            free(row_buffer);
            fclose(fp);
            return false;
        }
    }

    free(row_buffer);
    fclose(fp);
    return true;
}

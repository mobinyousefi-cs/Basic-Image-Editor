/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      src/main.c
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Entry point: orchestrates loading, applying operations, and saving.
 *
 *  Usage:
 *      See README.md or run without arguments for usage help.
 *
 *  Notes:
 *      - Operations pipeline:
 *          crop -> resize -> grayscale -> brightness -> contrast
 *
 * ===========================================================
 */

#include "cli.h"
#include "image.h"
#include "operations.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    EditorOptions opts;
    if (!parse_arguments(argc, argv, &opts))
    {
        print_usage((argc > 0 && argv[0]) ? argv[0] : "basic_image_editor");
        return EXIT_FAILURE;
    }

    Image *img = img_load_bmp(opts.input_path);
    if (!img)
    {
        fprintf(stderr, "Failed to load input image: %s\n", opts.input_path);
        return EXIT_FAILURE;
    }

    Image *current = img;

    /* 1. Crop */
    if (opts.do_crop)
    {
        Image *cropped = img_crop(current,
                                  opts.crop_x, opts.crop_y,
                                  opts.crop_w, opts.crop_h);
        if (!cropped)
        {
            fprintf(stderr, "Crop operation failed (check coordinates and size)\n");
            img_free(current);
            return EXIT_FAILURE;
        }
        if (current != img)
        {
            img_free(current);
        }
        current = cropped;
    }

    /* 2. Resize */
    if (opts.do_resize)
    {
        Image *resized = img_resize_nearest(current,
                                            opts.resize_w, opts.resize_h);
        if (!resized)
        {
            fprintf(stderr, "Resize operation failed\n");
            img_free(current);
            return EXIT_FAILURE;
        }
        if (current != img)
        {
            img_free(current);
        }
        current = resized;
    }

    /* 3. Grayscale */
    if (opts.do_grayscale)
    {
        img_to_grayscale(current);
    }

    /* 4. Brightness */
    if (opts.do_brightness)
    {
        img_adjust_brightness(current, opts.brightness_delta);
    }

    /* 5. Contrast */
    if (opts.do_contrast)
    {
        img_adjust_contrast(current, opts.contrast_factor);
    }

    if (!img_save_bmp(opts.output_path, current))
    {
        fprintf(stderr, "Failed to save output image: %s\n", opts.output_path);
        img_free(current);
        return EXIT_FAILURE;
    }

    img_free(current);
    return EXIT_SUCCESS;
}

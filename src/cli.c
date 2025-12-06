/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      src/cli.c
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Command-line argument parsing implementation.
 *
 *  Usage:
 *      Used internally by main.c to build the EditorOptions structure.
 *
 *  Notes:
 *      - See README.md for detailed usage patterns.
 *
 * ===========================================================
 */

#include "cli.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_int(const char *arg, int *out)
{
    char *end = NULL;
    long val = strtol(arg, &end, 10);
    if (end == arg || *end != '\0')
    {
        return 0;
    }
    *out = (int)val;
    return 1;
}

static int parse_float(const char *arg, float *out)
{
    char *end = NULL;
    float val = strtof(arg, &end);
    if (end == arg || *end != '\0')
    {
        return 0;
    }
    *out = val;
    return 1;
}

void print_usage(const char *prog_name)
{
    fprintf(stderr,
            "Usage:\n"
            "  %s <input.bmp> <output.bmp> [operations...]\n\n"
            "Operations (applied in order):\n"
            "  --crop x y w h        Crop rectangle at (x, y) of size w x h\n"
            "  --resize w h          Resize to w x h using nearest neighbor\n"
            "  --grayscale           Convert image to grayscale\n"
            "  --brightness delta    Adjust brightness by integer delta [-255, 255]\n"
            "  --contrast factor     Adjust contrast, factor > 0 (e.g., 0.5, 1.5)\n",
            prog_name);
}

bool parse_arguments(int argc, char **argv, EditorOptions *opts)
{
    if (!opts)
    {
        return false;
    }

    memset(opts, 0, sizeof(*opts));
    opts->contrast_factor = 1.0f; /* default */

    if (argc < 3)
    {
        return false;
    }

    opts->input_path = argv[1];
    opts->output_path = argv[2];

    int i = 3;
    while (i < argc)
    {
        const char *arg = argv[i];

        if (strcmp(arg, "--crop") == 0)
        {
            if (i + 4 >= argc)
            {
                fprintf(stderr, "Error: --crop requires 4 parameters\n");
                return false;
            }
            int x, y, w, h;
            if (!parse_int(argv[i + 1], &x) ||
                !parse_int(argv[i + 2], &y) ||
                !parse_int(argv[i + 3], &w) ||
                !parse_int(argv[i + 4], &h))
            {
                fprintf(stderr, "Error: invalid integer for --crop\n");
                return false;
            }
            opts->do_crop = true;
            opts->crop_x = x;
            opts->crop_y = y;
            opts->crop_w = w;
            opts->crop_h = h;
            i += 5;
        }
        else if (strcmp(arg, "--resize") == 0)
        {
            if (i + 2 >= argc)
            {
                fprintf(stderr, "Error: --resize requires 2 parameters\n");
                return false;
            }
            int w, h;
            if (!parse_int(argv[i + 1], &w) || !parse_int(argv[i + 2], &h))
            {
                fprintf(stderr, "Error: invalid integer for --resize\n");
                return false;
            }
            opts->do_resize = true;
            opts->resize_w = w;
            opts->resize_h = h;
            i += 3;
        }
        else if (strcmp(arg, "--grayscale") == 0)
        {
            opts->do_grayscale = true;
            i += 1;
        }
        else if (strcmp(arg, "--brightness") == 0)
        {
            if (i + 1 >= argc)
            {
                fprintf(stderr, "Error: --brightness requires 1 parameter\n");
                return false;
            }
            int delta;
            if (!parse_int(argv[i + 1], &delta))
            {
                fprintf(stderr, "Error: invalid integer for --brightness\n");
                return false;
            }
            opts->do_brightness = true;
            opts->brightness_delta = delta;
            i += 2;
        }
        else if (strcmp(arg, "--contrast") == 0)
        {
            if (i + 1 >= argc)
            {
                fprintf(stderr, "Error: --contrast requires 1 parameter\n");
                return false;
            }
            float factor;
            if (!parse_float(argv[i + 1], &factor) || factor <= 0.0f)
            {
                fprintf(stderr, "Error: invalid factor for --contrast (must be > 0)\n");
                return false;
            }
            opts->do_contrast = true;
            opts->contrast_factor = factor;
            i += 2;
        }
        else
        {
            fprintf(stderr, "Unknown option: %s\n", arg);
            return false;
        }
    }

    return true;
}

/*
 * ===========================================================
 *  Project:   Basic Image Editor
 *  File:      include/cli.h
 *  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
 *  Created:   2025-12-06
 *  Updated:   2025-12-06
 *  License:   MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Command-line interface parsing for the Basic Image Editor.
 *
 *  Usage:
 *      #include "cli.h"
 *
 *  Notes:
 *      - Provides a simple parser for a linear pipeline of operations.
 *      - See README.md for full usage examples.
 *
 * ===========================================================
 */

#ifndef CLI_H
#define CLI_H

#include <stdbool.h>

typedef struct
{
    const char *input_path;
    const char *output_path;

    bool do_crop;
    int crop_x;
    int crop_y;
    int crop_w;
    int crop_h;

    bool do_resize;
    int resize_w;
    int resize_h;

    bool do_grayscale;

    bool do_brightness;
    int brightness_delta;

    bool do_contrast;
    float contrast_factor;
} EditorOptions;

/* Parse command-line arguments into EditorOptions. Returns false on error. */
bool parse_arguments(int argc, char **argv, EditorOptions *opts);

/* Print short usage help. */
void print_usage(const char *prog_name);

#endif /* CLI_H */

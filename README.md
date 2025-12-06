
# Basic Image Editor (C, 24-bit BMP)

A simple but robust **command-line image editor in C**, focused on fundamental operations on 24-bit uncompressed **BMP** images:

- Cropping
- Resizing (nearest neighbor)
- Grayscale conversion
- Brightness adjustment
- Contrast adjustment

Author: **Mobin Yousefi**  
GitHub: [github.com/mobinyousefi-cs](https://github.com/mobinyousefi-cs)  
License: **MIT**

---

## Features

- Pure C11, portable, with no external dependencies.
- Clean modular structure: `image` (I/O), `operations` (processing), `cli` (parsing), `utils` (helpers).
- Safe memory handling with explicit error reporting.
- Deterministic pipeline of operations for reproducible experiments.
- Clear separation between **image model**, **processing logic**, and **CLI interface**.

---

## Project Structure

```text
include/
  image.h        # Image data structure and BMP I/O API
  operations.h   # Core operations: crop, resize, grayscale, brightness, contrast
  cli.h          # Command-line parsing API
  utils.h        # Utilities: safe allocation, clamping, logging

src/
  main.c         # Entry point and operation orchestration
  image.c        # BMP load/save + image allocation
  operations.c   # Implementation of editing operations
  cli.c          # Command-line parser
  utils.c        # Utility function implementations

Makefile         # Build rules (make, make clean)
LICENSE          # MIT License
README.md        # This documentation
```

---

## Build Instructions

### Requirements

- C compiler supporting C11 (e.g., `gcc`, `clang`)
- Standard POSIX-like environment (Linux, macOS, WSL, etc.)

### Build

```bash
make
```

The binary will be created as:

```text
bin/basic_image_editor
```

### Clean

```bash
make clean
```

---

## Usage

Basic form:

```bash
bin/basic_image_editor <input.bmp> <output.bmp> [operations...]
```

Supported operations (applied in the given order):

```text
--crop x y w h        Crop rectangle at (x, y) with width w and height h
--resize w h          Resize to w × h using nearest neighbor
--grayscale           Convert to grayscale
--brightness delta    Adjust brightness by integer delta [-255, 255]
--contrast factor     Adjust contrast (factor > 0), e.g., 0.5, 1.0, 1.5, 2.0
```

> Note: Operations are applied in the following conceptual pipeline:
> `crop → resize → grayscale → brightness → contrast`.

---

## Examples

### 1. Simple resize

```bash
bin/basic_image_editor input.bmp output_resized.bmp --resize 640 480
```

### 2. Crop and grayscale

```bash
bin/basic_image_editor input.bmp output_crop_gray.bmp   --crop 100 100 400 300   --grayscale
```

### 3. Brightness and contrast adjustment

```bash
bin/basic_image_editor input.bmp output_adjusted.bmp   --brightness 25   --contrast 1.4
```

### 4. Full pipeline

```bash
bin/basic_image_editor input.bmp output_full.bmp   --crop 50 50 300 300   --resize 512 512   --grayscale   --brightness 15   --contrast 1.2
```

---

## Implementation Details

### Image Representation

- Only **24-bit uncompressed BMP** is supported.
- Pixels are stored in memory as interleaved **RGB** (`uint8_t`) with a **top‑down** row-major layout.
- BMP I/O code:
  - Converts BMP's on-disk **BGR** and usually **bottom‑up** layout to internal RGB/top‑down.
  - Handles row padding to 4-byte boundaries during read/write.

### Core Operations

- **Crop**:
  - Creates a new `Image` with the specified rectangle.
  - Validates that `(x, y, w, h)` lie inside the source dimensions.

- **Resize (nearest neighbor)**:
  - Computes source coordinates by scaling factors:
    - `x_src = floor(x * (src_width / new_width))`
    - `y_src = floor(y * (src_height / new_height))`
  - Uses clamping to avoid out‑of‑range indices.

- **Grayscale**:
  - Uses luminance-based formula:
    - `Y = 0.299 * R + 0.587 * G + 0.114 * B`
  - Writes `Y` back to all RGB channels.

- **Brightness**:
  - Adds an integer `delta ∈ [-255, 255]` to each channel.
  - Uses clamping to keep values in `[0, 255]`.

- **Contrast**:
  - Applies the standard contrast formula around midpoint 128:
    - `C' = (C - 128) * factor + 128`
  - `factor > 0`; `factor > 1` increases contrast, `factor < 1` decreases it.

---

## Error Handling

- All allocations go through `safe_malloc` / `safe_calloc` which terminate the program with a clear error message on failure.
- BMP loading and saving functions:
  - Validate headers (magic `"BM"`, bit depth, compression).
  - Check file I/O operations and print descriptive errors.
- CLI parser:
  - Validates argument counts and numeric formats.
  - Prints explicit errors for unsupported or malformed options.

---

## Extending the Project

This project is intentionally kept minimal but well-structured, so you can easily extend it with:

- Geometric transforms:
  - Horizontal/vertical flip
  - 90° rotations
- Color operations:
  - Inversion
  - Simple color filters (e.g., sepia)
- I/O extensions:
  - Support for other formats via external libraries (libpng, libjpeg, etc.)
- Testing:
  - Add a `tests/` directory with small golden images and a C test harness.

---

## License

This project is distributed under the terms of the **MIT License**.  
See the [`LICENSE`](LICENSE) file for details.

# LUT Creator

A Qt-based application that generates a 2D color map representation of a 3D Look-Up Table (LUT). This tool flattens a 64×64×64 RGB color cube into a 512×512 pixel 2D atlas image.

## Overview

This program creates a visual representation of a 3D LUT by mapping a three-dimensional color space (Red × Green × Blue) onto a two-dimensional image. The 3D volume is organized into an 8×8 grid of tiles, where each 64×64 pixel tile represents one slice along the blue (Z) axis.

## How It Works

### 3D-to-2D Mapping

The program maps a 64×64×64 RGB color cube to a 512×512 2D image using the following strategy:

- **3D LUT Dimensions**: 64 (Red) × 64 (Green) × 64 (Blue)
- **2D Output Image**: 512×512 pixels (8×8 tiles of 64×64 pixels each)
- **Tile Organization**: 
  - Each tile represents one slice along the blue axis (b = 0..63)
  - Tiles are arranged left-to-right, top-to-bottom
  - Blue value 0 is in the top-left tile, blue value 63 is in the bottom-right tile
- **Within-Tile Mapping**:
  - Red coordinate (r) maps to the X position within the tile
  - Green coordinate (g) maps to the Y position within the tile

### Coordinate Mapping Formula

For a pixel at position (x, y) in the 2D image:

```
tile_x = x / 64        // Column index: 0-7
tile_y = y / 64        // Row index: 0-7
b = tile_y * 8 + tile_x  // Blue coordinate: 0-63
r = x % 64             // Red coordinate: 0-63
g = y % 64             // Green coordinate: 0-63
```

The pixel color is set to RGB(r/63, g/63, b/63), creating a visual representation of the 3D color space.

## Building

### Prerequisites

- Qt 5 or Qt 6 (with QtGui module)
- qmake
- C++ compiler with C++20 support

### Build Instructions

1. Generate the Makefile:
   ```bash
   qmake LUT_creator.pro
   ```

2. Compile the project:
   ```bash
   make
   ```

3. Run the executable:
   ```bash
   ./LUT_creator
   ```

The program will generate `colormap.png` in the current directory.

## Output

The program generates a `colormap.png` file containing the 2D representation of the 3D LUT. This image can be used for:
- Visual inspection of color gradients
- Texture atlases for GPU-based LUT lookups
- Documentation and visualization of color spaces

## Reverse Mapping

To convert the 2D image back to a 3D texture buffer (e.g., for OpenGL), see `REVERSE_MAPPING.md` for the pseudocode implementation.

## License

See `LICENSE` file for license information.


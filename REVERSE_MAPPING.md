# Reverse Mapping: 2D Image to 3D Texture Buffer

This document describes the pseudocode for converting the 2D color map image back into a 3D texture buffer, which is the reverse operation of the 3D-to-2D flattening performed by the LUT Creator.

## Overview

The reverse mapping process reconstructs a 64×64×64 3D texture buffer from the 512×512 2D atlas image. This is useful when you need to:
- Load the color map into a 3D OpenGL texture
- Reconstruct the original 3D LUT structure
- Perform 3D texture lookups in GPU shaders

## Mapping Strategy

The reverse mapping uses the inverse of the forward mapping:
- Each tile in the 2D image corresponds to one blue (Z) slice
- The tile position determines the blue coordinate: `b = tile_y * 8 + tile_x`
- Within each tile, pixel positions map to red and green coordinates

## Pseudocode

```pseudocode
// PSEUDOCODE: Mapping the 2D image back to a 3D Texture Buffer (OpenGL style)

// 1. Create the buffer for the 3D texture (64 * 64 * 64 voxels)
// Each voxel is 4 bytes (RGBA8)
byte[64 * 64 * 64 * 4] voxelBuffer;

// 2. Iterate through the 3D volume
for (int b = 0; b < 64; ++b) {
    for (int g = 0; g < 64; ++g) {
        for (int r = 0; r < 64; ++r) {

            // Calculate where this (r, g, b) slice lives in the 2D Atlas
            // The blue coordinate determines which tile contains this voxel
            int tile_x = b % 8;        // Column index of the tile (0-7)
            int tile_y = b / 8;        // Row index of the tile (0-7)

            // Convert to actual 2D pixel coordinates in the image
            // Add the local (r, g) position within the tile
            int img_x = (tile_x * 64) + r;
            int img_y = (tile_y * 64) + g;

            // Get the color from the QImage at (img_x, img_y)
            QRgb pixel = image.pixel(img_x, img_y);

            // Calculate the 1D index for our 3D array
            // Typical OpenGL layout: (b * height * width) + (g * width) + r
            // This assumes Z-major ordering (blue is the outer dimension)
            int targetIndex = (b * 64 * 64) + (g * 64) + r;

            // Store in buffer (assuming RGBA8 format)
            // Adjust based on your actual pixel format
            voxelBuffer[targetIndex * 4 + 0] = qRed(pixel);   // Red channel
            voxelBuffer[targetIndex * 4 + 1] = qGreen(pixel); // Green channel
            voxelBuffer[targetIndex * 4 + 2] = qBlue(pixel);  // Blue channel
            voxelBuffer[targetIndex * 4 + 3] = qAlpha(pixel); // Alpha channel
        }
    }
}

// 3. Upload to OpenGL (example)
glTexImage3D(GL_TEXTURE_3D, 
             0,                    // Mipmap level
             GL_RGBA8,             // Internal format
             64, 64, 64,           // Width, height, depth
             0,                    // Border (must be 0)
             GL_RGBA,              // Format
             GL_UNSIGNED_BYTE,     // Type
             voxelBuffer);         // Data
```

## Coordinate Mapping Details

### Forward Mapping (3D → 2D)
```
Given: (r, g, b) where r, g, b ∈ [0, 63]
tile_x = b % 8
tile_y = b / 8
img_x = tile_x * 64 + r
img_y = tile_y * 64 + g
```

### Reverse Mapping (2D → 3D)
```
Given: (img_x, img_y) where img_x, img_y ∈ [0, 511]
tile_x = img_x / 64
tile_y = img_y / 64
b = tile_y * 8 + tile_x
r = img_x % 64
g = img_y % 64
```

## Implementation Notes

1. **Memory Layout**: The pseudocode assumes Z-major ordering (blue is the outer loop), which matches typical OpenGL 3D texture layouts. Adjust the indexing if your API uses a different convention.

2. **Pixel Format**: The example uses RGBA8 format. Modify the buffer allocation and pixel extraction if you need a different format (e.g., RGB8, RGBA16F, etc.).

3. **Image Loading**: In a real implementation, you would load the image using your graphics API's image loading functions (e.g., `QImage::load()` for Qt, `stb_image` for C, etc.).

4. **Error Handling**: Add validation to ensure:
   - The image dimensions are exactly 512×512
   - The image format matches expectations
   - Memory allocation succeeds

5. **Performance**: For large textures, consider using more efficient pixel access methods (e.g., direct scanline access in Qt) or GPU-based conversion.

## Example Usage

This reverse mapping is typically used in graphics applications where:
- The 2D color map is stored as a texture file
- The application needs to reconstruct the 3D LUT for real-time color grading
- GPU shaders need to sample from a 3D texture for color transformations


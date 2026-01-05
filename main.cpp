/**
 * @file main.cpp
 * @brief LUT Creator - Generates a 2D color map from a 3D Look-Up Table (LUT)
 *
 * This program creates a 2D image representation of a 3D LUT by flattening
 * a 64x64x64 RGB color cube into a 512x512 2D atlas. The 3D volume is
 * organized into an 8x8 grid of tiles, where each tile represents a slice
 * along the blue (Z) axis.
 *
 * Mapping Strategy:
 * - The 3D LUT has dimensions: 64 (R) x 64 (G) x 64 (B)
 * - The 2D output image is 512x512 pixels (8x8 tiles of 64x64 pixels each)
 * - Each tile in the 2D image represents one slice of the blue axis (b = 0..63)
 * - Within each tile, the red (r) and green (g) coordinates map to pixel positions
 * - Tiles are arranged left-to-right, top-to-bottom: b=0 in top-left, b=63 in bottom-right
 */

#include <QImage>
#include <QColor>

// LUT dimensions: 64x64x64 RGB color cube
constexpr const int LUT_SIZE = 64;           // Size of each dimension (R, G, B)
constexpr const int TILES_PER_ROW = 8;       // Number of tiles per row/column in the 2D atlas
constexpr const int IMG_WIDTH = LUT_SIZE * TILES_PER_ROW;   // 512 pixels
constexpr const int IMG_HEIGHT = LUT_SIZE * TILES_PER_ROW;  // 512 pixels

// Normalization factor to convert integer coordinates (0-63) to float (0.0-1.0)
constexpr const float COLOR_NORMALIZATION = 1.0f / static_cast<float>(LUT_SIZE - 1);

/**
 * @brief Main function that generates the 2D LUT color map
 * @return 0 on success
 *
 * The function creates a QImage and maps each 2D pixel position to its
 * corresponding 3D (r, g, b) coordinates, then sets the pixel color to
 * represent that position in the color cube.
 */
int main()
{
    // Create a 512x512 ARGB32 image to hold the flattened 3D LUT
    QImage image(IMG_WIDTH, IMG_HEIGHT, QImage::Format_ARGB32);

    // Iterate through each pixel in the 2D output image
    for (int y = 0; y < IMG_HEIGHT; ++y)
    {
        // Get a pointer to the current scanline for efficient pixel access
        QRgb* scanline = reinterpret_cast<QRgb*>(image.scanLine(y));

        for (int x = 0; x < IMG_WIDTH; ++x)
        {
            // Step 1: Determine which 64x64 tile this pixel belongs to
            // Tiles are arranged in an 8x8 grid
            const int tile_x = x / LUT_SIZE;  // Column index: 0-7
            const int tile_y = y / LUT_SIZE;  // Row index: 0-7

            // Step 2: Map tile position to the blue (Z-axis) coordinate
            // Tiles are filled left-to-right, top-to-bottom:
            //   Row 0: b = 0, 1, 2, ..., 7
            //   Row 1: b = 8, 9, 10, ..., 15
            //   ...
            //   Row 7: b = 56, 57, 58, ..., 63
            const int b = tile_y * TILES_PER_ROW + tile_x;

            // Step 3: Map local coordinates within the tile to red and green
            // These represent the position within the current blue slice
            const int r = x % LUT_SIZE;  // Red coordinate: 0-63
            const int g = y % LUT_SIZE;  // Green coordinate: 0-63

            // Step 4: Create a color representing the 3D position (r, g, b)
            // Normalize coordinates to [0.0, 1.0] range for floating-point color
            QColor color;
            color.setRgbF(static_cast<float>(r) * COLOR_NORMALIZATION,
                          static_cast<float>(g) * COLOR_NORMALIZATION,
                          static_cast<float>(b) * COLOR_NORMALIZATION,
                          1.0f);  // Full alpha

            // Step 5: Write the color to the image
            scanline[x] = color.rgb();
        }
    }

    // Save the generated color map to a PNG file
    image.save("colormap.png");
    return 0;
}

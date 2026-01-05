#include <iostream>
#include <QImage>
#include <cstdint>
using namespace std;

constexpr const int r_pix = 64;
constexpr const int g_pix = 64;
constexpr const int b_pix = 64;
constexpr const int IMG_W = r_pix * 8;
constexpr const int IMG_H = g_pix * 8;
constexpr const float max_col = 1.0f / static_cast<float>(r_pix - 1);

int main()
{
	QImage image(IMG_W, IMG_H, QImage::Format_ARGB32);
	for(int y = 0; y < IMG_H; ++y)
	{
		QRgb* scanline = reinterpret_cast<QRgb*>(image.scanLine(y));
		for(int x = 0; x < IMG_W; ++x)
		{
			QColor clr;
			// 1. Determine which 64x64 tile we are in
			const int tile_x = x / r_pix; // ranges 0-7
			const int tile_y = y / g_pix; // ranges 0-7

			// 2. Map tile position to the 'b' (Z-axis)
			// This fills slices 0-7 in the first row, 8-15 in the second, etc.
			const int b = tile_y * 8 + tile_x;
			// 3. Map local coordinates within the tile to 'r' and 'g'
			int r = x % r_pix;
			int g = y % g_pix;

			clr.setRgbF(static_cast<float>(r) * max_col,
						static_cast<float>(g) * max_col,
						static_cast<float>(b) * max_col,
						1.0f);

			// Example: Setting the pixel color based on its 3D position
			scanline[x] = clr.rgb();
		}
	}
	image.save("colormap.png");
	return 0;
}
/*
	// PSEUDOCODE: Mapping the 2D image back to a 3D Texture Buffer (OpenGL style)

	// 1. Create the buffer for the 3D texture (64 * 64 * 64 voxels)
	// Each voxel is 4 bytes (RGBA8)
	byte[64 * 64 * 64 * 4] voxelBuffer;

	// 2. Iterate through the 3D volume
	for (int b = 0; b < 64; ++b) {
		for (int g = 0; g < 64; ++g) {
			for (int r = 0; r < 64; ++r) {

				// Calculate where this (r, g, b) slice lives in the 2D Atlas
				int tile_x = b % 8;        // Column index of the tile
				int tile_y = b / 8;        // Row index of the tile

				// Convert to actual 2D pixel coordinates
				int img_x = (tile_x * 64) + r;
				int img_y = (tile_y * 64) + g;

				// Get the color from the QImage at (img_x, img_y)
				QRgb pixel = image.pixel(img_x, img_y);

				// Calculate the 1D index for our 3D array
				// Typical GL layout: (b * height * width) + (g * width) + r
				int targetIndex = (b * 64 * 64) + (g * 64) + r;

				// Store in buffer
				voxelBuffer[targetIndex] = pixel;
			}
		}
	}

	// 3. Upload to OpenGL
	glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA8, 64, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, voxelBuffer);
*/

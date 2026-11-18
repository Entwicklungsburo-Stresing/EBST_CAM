#include "greyscalerenderer.h"
#include <algorithm>

/**
 * @brief Set the gamma values and recalculate the lookup table for render().
 *
 * @param white Pixel value that is shown white. Should be greater than black.
 * @param black Pixel value that is shown black.
 */
void GreyscaleRenderer::setGamma(uint16_t white, uint16_t black)
{
	m_gamma.white = white;
	m_gamma.black = black;

	// Prevent division by zero when white <= black
	int range = std::max(1, static_cast<int>(m_gamma.white) - static_cast<int>(m_gamma.black));
	float amplitude = 255.0f / range;
	float offset = amplitude * m_gamma.black;

	for (int v = 0; v < 65536; ++v)
	{
		float value = amplitude * v - offset;
		m_lookuptable[v] = static_cast<uchar>(std::clamp(value, 0.0f, 255.0f));
	}

	return;
}

/**
 * @brief Create a greyscale image from pixel data.
 *
 * The first line of data is the bottom line of the image.
 * @param data Pixel values, line after line. Size: width * height.
 * @param width Number of pixels per line.
 * @param height Number of lines.
 * @return Image in Format_Grayscale8.
 */
QImage GreyscaleRenderer::render(const uint16_t* data, int width, int height) const
{
	QImage image(width, height, QImage::Format_Grayscale8);

	for (int y = 0; y < height; ++y)
	{
		uchar* line = image.scanLine(height - 1 - y);
		const uint16_t* srcLine = data + static_cast<size_t>(y) * width;
		for (int x = 0; x < width; ++x)
		{
			line[x] = m_lookuptable[srcLine[x]];
		}
	}

	return image;
}
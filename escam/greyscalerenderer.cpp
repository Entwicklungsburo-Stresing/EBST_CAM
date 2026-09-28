#include "greyscalerenderer.h"
#include <algorithm>

void GreyscaleRenderer::setGamma(uint16_t white, uint16_t black)
{
	m_gamma.white = white;
	m_gamma.black = black;

	float amplitude = 255.0f / (m_gamma.white - m_gamma.black);
	float offset = amplitude * m_gamma.black;

	for (int v = 0; v < 65536; ++v)
	{
		float value = amplitude * v - offset;
		m_lookuptable[v] = static_cast<uchar>(std::clamp(value, 0.0f, 255.0f));
	}

	return;
}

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
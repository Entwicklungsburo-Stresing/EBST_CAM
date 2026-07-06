#include "greyscalerenderer.h"
#include <algorithm>

void GreyscaleRenderer::setGamma(uint16_t white, uint16_t black)
{
	m_gamma.white = white;
	m_gamma.black = black;

	return;
}

QImage GreyscaleRenderer::render(const uint16_t* data, int width, int height) const
{
	QImage image(width, height, QImage::Format_Grayscale8);

	float amplitude = 255.0f / (m_gamma.white - m_gamma.black);
	float offset = amplitude * m_gamma.black;

	for (int y = 0; y < height; ++y)
	{
		uchar* line = image.scanLine(y);
		const uint16_t* srcLine = data + static_cast<size_t>(y) * width;
		for (int x = 0; x < width; ++x)
		{
			float value = amplitude * srcLine[x] - offset;
			value = std::clamp(value, 0.0f, 255.0f);
			line[x] = static_cast<uchar>(value);
		}
	}

	return image;
}
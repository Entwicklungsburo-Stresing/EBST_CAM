#pragma once
#include <qimage.h>
#include <cstdint>

class GreyscaleRenderer
{
public:
	struct GammaSettings
	{
		uint16_t white = 65535;
		uint16_t black = 0;
	};

	void setGamma(uint16_t white, uint16_t black);
	uint16_t gammaWhite() const { return m_gamma.white; };
	uint16_t gammaBlack() const { return m_gamma.black; };
	QImage render(const uint16_t* data, int width, int height) const;

private:
	GammaSettings m_gamma;
	std::array<uchar, 65536> m_lookuptable{};
};


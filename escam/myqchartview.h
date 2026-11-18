/*****************************************************************//**
 * @file		myqchartview.h
 * @brief		Class MyQChartView for modifying QChartView
 * @author		Florian Hahn
 * @date		01.07.2021
 * @copyright	Copyright Entwicklungsbuero Stresing. This software is released under the GPL-3.0.
 *********************************************************************/

#pragma once

#include <QtCharts>
#include <dialogsettings.h>
#include "crosshairs.h"
#include <greyscalerenderer.h>

class MyQChartView : public QChartView
{
	Q_OBJECT
public:
	MyQChartView(QWidget* parent = nullptr);
	qreal curr_xmax = 1088;
	qreal curr_xmin = 0;
	qreal curr_ymax = 0xFFFF;
	qreal curr_ymin = 0;
	bool pointsVisible = false;
	void setChartData(QLineSeries** series, uint16_t numberOfSets);
	void setChartData(const uint16_t* data, const uint32_t* length, uint16_t numberOfSets, QList<QString> lineSeriesNamesList);
    void setChartData(const double* data, const uint32_t* length, uint16_t numberOfSets, QList<QString> lineSeriesNamesList);
	void setGreyscaleData(const uint16_t* data, int pixelWidth, int lineHeight, int sampleCount);
	void hideGreyscale();
	GreyscaleRenderer& greyscaleRenderer() { return m_greyscaleRenderer; }
public slots:
	void setDefaultAxes();
	void on_axes_changed();
	void on_rubberBandChanged();
	void updateLabelMouseCoordinates(QPoint mousePos);
signals:
	void rubberBandChanged();
	void axesChanged();
protected:
	void mouseReleaseEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	QList<QPointF> findNearestPoint(qreal xValue);
	void resizeEvent(QResizeEvent* event) override;
private:
	Crosshairs* xCrosshair;
	QSettings settings;
	GreyscaleRenderer m_greyscaleRenderer;
	QGraphicsPixmapItem* m_greyscaleItem = nullptr;
	bool m_greyscaleVisible = false;
	QPixmap m_greyscalePixmap;
	qsizetype countPointsInRect();
	void updateGreyscaleGeometry();
	qreal calculateYAxisMax();
	struct AxesRange { qreal xmin, xmax, ymin, ymax; };
	AxesRange m_savedAxes{};
};

/*****************************************************************//**
 * @file		dialogrms.h
 * @brief		Dialog calculating the RMS value of the camera data.
 * @author		Florian Hahn
 * @date		03.08.2021
 * @copyright	Copyright Entwicklungsbuero Stresing. This software is released under the GPL-3.0.
 *********************************************************************/

#pragma once

#include <QDialog>
#include <QSettings>
#include "dialogsettings.h"

namespace Ui {
	class DialogRMS;
}

class DialogRMS : public QDialog
{
	Q_OBJECT

public:
	explicit DialogRMS(QWidget* parent = nullptr);
	~DialogRMS();
	void initDialogRMS();

public slots:
	void updateRMS();

private:
	Ui::DialogRMS* ui;
	QSettings settings;
	void stopMeasurementOnRMSTargetReached();

private slots:
	void on_spinBox_firstsample_valueChanged();
	void on_spinBox_lastsample_valueChanged();
	void on_spinBoxBoard_valueChanged(int index);
	void on_spinBox_pixel_valueChanged();
	void on_spinBox_block_valueChanged();
	void updateSampleBlockLimits();

};

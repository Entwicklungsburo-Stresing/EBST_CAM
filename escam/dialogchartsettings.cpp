/*****************************************************************//**
 * @file   dialogchartsettings.cpp
 * @copydoc dialogchartsettings.h
 *********************************************************************/

#include "dialogchartsettings.h"
#include "lsc-gui.h"

DialogChartSettings::DialogChartSettings(QWidget* parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	QList<QAbstractAxis*> axes = mainWindow->ui->chartView->chart()->axes();
	if (!axes.isEmpty())
	{
		QValueAxis* axis0 = static_cast<QValueAxis*>(axes[0]);
		QValueAxis* axis1 = static_cast<QValueAxis*>(axes[1]);
		xmax_old = axis0->max();
		xmin_old = axis0->min();
		ymax_old = axis1->max();
		ymin_old = axis1->min();
	}
	ui.spinBoxXmax->setValue(xmax_old);
	ui.spinBoxXmin->setValue(xmin_old);
	ui.spinBoxYmax->setValue(ymax_old);
	ui.spinBoxYmin->setValue(ymin_old);
	ui.checkBoxMirrorX->setChecked(settings.value(settingAxesMirrorXPath, settingAxesMirrorXPathDefault).toBool());
	ui.checkBoxShowCrosshair->setChecked(settings.value(settingShowCrosshairPath, settingShowCrosshairDefault).toBool());

	populateCameras();

	mainWindow->lsc.numberOfBoards > 1 ? ui.spinBoxGreyscaleBoard->setMaximum(mainWindow->lsc.numberOfBoards - 1) : ui.spinBoxGreyscaleBoard->setEnabled(false);

	loadSettings();
	connect(mainWindow, &MainWindow::nosChanged, this, &DialogChartSettings::setFirstLastSampleSpinBoxRange);
	connect(mainWindow->ui->radioButtonGreyscale, &QRadioButton::toggled, this, &DialogChartSettings::updateControlsForDataMode);
	updateControlsForDataMode();
}

DialogChartSettings::~DialogChartSettings()
{}

void DialogChartSettings::on_spinBoxXmin_valueChanged(int arg1)
{
	if (mainWindow->ui->radioButtonGreyscale->isChecked()) return;
	QList<QAbstractAxis*> axes = mainWindow->ui->chartView->chart()->axes();
	if (axes.isEmpty()) return;
	QValueAxis* axis0 = static_cast<QValueAxis*>(axes[0]);
	axis0->setMin(arg1);
	mainWindow->ui->chartView->curr_xmin = arg1;
	emit spinBoxAxes_valueChanged();
	return;
}

void DialogChartSettings::on_spinBoxXmax_valueChanged(int arg1)
{
	if (mainWindow->ui->radioButtonGreyscale->isChecked()) return;
	QList<QAbstractAxis*> axes = mainWindow->ui->chartView->chart()->axes();
	if (axes.isEmpty()) return;
	QValueAxis* axis0 = static_cast<QValueAxis*>(axes[0]);
	axis0->setMax(arg1);
	mainWindow->ui->chartView->curr_xmax = arg1;
	emit spinBoxAxes_valueChanged();
	return;
}

void DialogChartSettings::on_spinBoxYmin_valueChanged(int arg1)
{
	if (mainWindow->ui->radioButtonGreyscale->isChecked()) return;
	QList<QAbstractAxis*> axes = mainWindow->ui->chartView->chart()->axes();
	if (axes.isEmpty()) return;
	QValueAxis* axis1 = static_cast<QValueAxis*>(axes[1]);
	axis1->setMin(arg1);
	mainWindow->ui->chartView->curr_ymin = arg1;
	emit spinBoxAxes_valueChanged();
	return;
}

void DialogChartSettings::on_spinBoxYmax_valueChanged(int arg1)
{
	if (mainWindow->ui->radioButtonGreyscale->isChecked()) return;
	QList<QAbstractAxis*> axes = mainWindow->ui->chartView->chart()->axes();
	if (axes.isEmpty()) return;
	QValueAxis* axis1 = static_cast<QValueAxis*>(axes[1]);
	axis1->setMax(arg1);
	mainWindow->ui->chartView->curr_ymax = arg1;
	emit spinBoxAxes_valueChanged();
	return;
}

void DialogChartSettings::on_rubberband_valueChanged()
{
	ui.spinBoxXmin->setValue(mainWindow->ui->chartView->curr_xmin);
	ui.spinBoxXmax->setValue(mainWindow->ui->chartView->curr_xmax);
	ui.spinBoxYmin->setValue(mainWindow->ui->chartView->curr_ymin);
	ui.spinBoxYmax->setValue(mainWindow->ui->chartView->curr_ymax);
	return;
}

#if (QT_VERSION < QT_VERSION_CHECK(6, 7, 0))
void DialogChartSettings::on_checkBoxMirrorX_stateChanged(int state)
#else
void DialogChartSettings::on_checkBoxMirrorX_checkStateChanged(Qt::CheckState state)
#endif
{
	(void)state;
	settings.setValue(settingAxesMirrorXPath, ui.checkBoxMirrorX->isChecked());
	mainWindow->loadCameraData();
	return;
}


#if (QT_VERSION < QT_VERSION_CHECK(6, 7, 0))
void DialogChartSettings::on_checkBoxShowCrosshair_stateChanged(int state)
#else
void DialogChartSettings::on_checkBoxShowCrosshair_checkStateChanged(Qt::CheckState state)
#endif
{
	(void)state;
	settings.setValue(settingShowCrosshairPath, ui.checkBoxShowCrosshair->isChecked());
	return;
}

/**
 * @brief This slot opens the settings dialog for selecting the cameras to be displayed on the chart.
 * @return none
 */
void DialogChartSettings::populateCameras()
{
	QGridLayout* gridLayout = qobject_cast<QGridLayout*>(ui.groupBoxGeneral->layout());
	if (!gridLayout) return;

	for (const CameraWidgetPair& pair : m_cameraWidgets)
	{
		if (pair.label) delete pair.label;
		if (pair.checkbox) delete pair.checkbox;
	}
	m_cameraWidgets.clear();

	uint32_t board_sel = settings.value(settingBoardSelPath, settingBoardSelDefault).toDouble();
	uint32_t camcnt = 0;
	int row = gridLayout->rowCount();
	for (uint32_t drvno = 0; drvno < mainWindow->lsc.numberOfBoards; drvno++)
	{
		// Check if the drvno'th bit is set
		if ((board_sel >> drvno) & 1)
		{
			settings.beginGroup("board" + QString::number(drvno));
			camcnt = settings.value(settingCamcntPath, settingCamcntDefault).toDouble();
			settings.endGroup();
			// If camcnt is 0, treat as camcnt 1
			if (camcnt == 0)
				camcnt = 1;
			for (uint16_t cam = 0; cam < camcnt; cam++)
			{
				QLabel* label = new QLabel(("Board " + QString::number(drvno) + ", Camera " + QString::number(cam)), this);
				QCheckBox* checkbox = new QCheckBox(this);

				settings.beginGroup("board" + QString::number(drvno));
				bool showCam = settings.value(settingShowCameraBaseDir + QString::number(cam), settingShowCameraDefault).toBool();
				settings.endGroup();
				checkbox->setChecked(showCam);

				gridLayout->addWidget(label, row, 0);
				gridLayout->addWidget(checkbox, row, 1);
				row++;

				m_cameraWidgets.append({ label, checkbox });

#if (QT_VERSION < QT_VERSION_CHECK(6, 7, 0))
				connect(checkbox, &QCheckBox::stateChanged, this, [checkbox, this, cam, drvno] {on_checkBoxShowCamera(checkbox->isChecked(), cam, drvno); mainWindow->loadCameraData(); });
#else 
				connect(checkbox, &QCheckBox::checkStateChanged, this, [checkbox, this, cam, drvno] {on_checkBoxShowCamera(checkbox->isChecked(), cam, drvno); mainWindow->loadCameraData(); });
#endif
				connect(checkbox, &QCheckBox::clicked, this, &DialogChartSettings::lastEnabledCameraCheck);
			}
		}
	}

	lastEnabledCameraCheck();
	return;
}

void DialogChartSettings::on_checkBoxShowCamera(bool state, int camera, uint32_t drvno)
{
	settings.beginGroup("board" + QString::number(drvno));
	settings.setValue(settingShowCameraBaseDir + QString::number(camera), state);
	settings.endGroup();
	return;
}

void DialogChartSettings::on_pushButtonDefault_pressed()
{
	if (!mainWindow->ui->radioButtonGreyscale->isChecked())
	{
		mainWindow->ui->chartView->setDefaultAxes();
		on_rubberband_valueChanged();
	}
	
	ui.spinBoxNoiseMeanFirstSample->setValue(settingNoiseMeanFirstSampleDefault);
	uint32_t nos = settings.value(settingNosPath, settingNosDefault).toDouble();
	ui.spinBoxNoiseMeanLastSample->setValue(std::min<uint32_t>(settingNoiseMeanLastSampleDefault, nos));
	
	ui.spinBoxGreyscaleBoard->setValue(settingGreyscaleBoardDefault);
	ui.spinBoxGreyscaleCamera->setValue(settingGreyscaleCameraDefault);
	ui.spinBoxGreyscaleGammaBlack->setValue(settingGreyscaleGammaBlackDefault);
	ui.spinBoxGreyscaleGammaWhite->setValue(settingGreyscaleGammaWhiteDefault);
	
	return;
}

/**
 * @brief This slot checks if there is at least one camera enabled to be displayed on the chart, and deactivates the last enabled cameras checkbox if so.
 * @return none
 */
void DialogChartSettings::lastEnabledCameraCheck()
{
	int enabledCount = 0;

	for (const CameraWidgetPair& pair : m_cameraWidgets)
	{
		if (pair.checkbox && pair.checkbox->isChecked()) enabledCount++;
	}

	if (enabledCount == 1)
	{
		for (const CameraWidgetPair& pair : m_cameraWidgets)
		{
			if (pair.checkbox && pair.checkbox->isChecked())
			{
				pair.checkbox->setEnabled(false);
				if (pair.label) pair.label->setEnabled(false);
				break;
			}
		}
	}
	else
	{
		for (const CameraWidgetPair& pair : m_cameraWidgets)
		{
			if (pair.checkbox)
			{
				pair.checkbox->setEnabled(true);
			}
			if (pair.label) pair.label->setEnabled(true);
		}
	}
	return;
}

/**
 * @brief Save the first sample of the noise / mean range (1-based) and recalculate the chart in noise or mean mode.
 */
void DialogChartSettings::on_spinBoxNoiseMeanFirstSample_valueChanged(int value)
{
	ui.spinBoxNoiseMeanLastSample->setMinimum(value + 1);
	settings.setValue(settingNoiseMeanFirstSamplePath, value);
	if (mainWindow->ui->radioButtonNoise->isChecked() || mainWindow->ui->radioButtonMean->isChecked())
		mainWindow->loadCameraData();
	return;
}

/**
 * @brief Save the last sample of the noise / mean range (1-based, included) and recalculate the chart in noise or mean mode.
 */
void DialogChartSettings::on_spinBoxNoiseMeanLastSample_valueChanged(int value)
{
	ui.spinBoxNoiseMeanFirstSample->setMaximum(value - 1);
	settings.setValue(settingNoiseMeanLastSamplePath, value);
	if (mainWindow->ui->radioButtonNoise->isChecked() || mainWindow->ui->radioButtonMean->isChecked())
		mainWindow->loadCameraData();
	return;
}

/**
 * @brief Save the greyscale board and load the camera and gamma settings of this board.
 */
void DialogChartSettings::on_spinBoxGreyscaleBoard_valueChanged(int value)
{
	settings.setValue(settingGreyscaleBoardPath, value);
	loadGreyscaleSettings();

	if (mainWindow->ui->radioButtonGreyscale->isChecked()) mainWindow->loadCameraData();

	return;
}

/**
 * @brief Save the greyscale camera in the settings group of the greyscale board.
 */
void DialogChartSettings::on_spinBoxGreyscaleCamera_valueChanged(int value)
{
	uint32_t drvno = settings.value(settingGreyscaleBoardPath, settingGreyscaleBoardDefault).toInt();
	settings.beginGroup("board" + QString::number(drvno));
	settings.setValue(settingGreyscaleCameraPath, value);
	settings.endGroup();

	if (mainWindow->ui->radioButtonGreyscale->isChecked()) mainWindow->loadCameraData();

	return;
}

/**
 * @brief Save gamma black in the settings group of the greyscale board.
 */
void DialogChartSettings::on_spinBoxGreyscaleGammaBlack_valueChanged(int value)
{
	ui.spinBoxGreyscaleGammaWhite->setMinimum(value + 1);
	uint32_t drvno = settings.value(settingGreyscaleBoardPath, settingGreyscaleBoardDefault).toInt();
	settings.beginGroup("board" + QString::number(drvno));
	settings.setValue(settingGreyscaleGammaBlackPath, value);
	settings.endGroup();

	if (mainWindow->ui->radioButtonGreyscale->isChecked()) mainWindow->loadCameraData();

	return;
}

/**
 * @brief Save gamma white in the settings group of the greyscale board.
 */
void DialogChartSettings::on_spinBoxGreyscaleGammaWhite_valueChanged(int value)
{
	ui.spinBoxGreyscaleGammaBlack->setMaximum(value - 1);
	uint32_t drvno = settings.value(settingGreyscaleBoardPath, settingGreyscaleBoardDefault).toInt();
	settings.beginGroup("board" + QString::number(drvno));
	settings.setValue(settingGreyscaleGammaWhitePath, value);
	settings.endGroup();

	if (mainWindow->ui->radioButtonGreyscale->isChecked()) mainWindow->loadCameraData();

	return;
}

/**
 * @brief Load the noise / mean sample range from the settings and limit the spin boxes to nos.
 */
void DialogChartSettings::loadNoiseMeanSettings()
{
	uint32_t nos = settings.value(settingNosPath, settingNosDefault).toDouble();
	uint32_t firstSample = settings.value(settingNoiseMeanFirstSamplePath, settingNoiseMeanFirstSampleDefault).toInt();
	uint32_t lastSample = settings.value(settingNoiseMeanLastSamplePath, settingNoiseMeanLastSampleDefault).toInt();

	ui.spinBoxNoiseMeanFirstSample->blockSignals(true);
	ui.spinBoxNoiseMeanLastSample->blockSignals(true);

	ui.spinBoxNoiseMeanFirstSample->setRange(1, nos - 1);
	ui.spinBoxNoiseMeanLastSample->setRange(2, nos);

	ui.spinBoxNoiseMeanFirstSample->setValue(firstSample);
	ui.spinBoxNoiseMeanLastSample->setValue(lastSample);

	ui.spinBoxNoiseMeanLastSample->setMinimum(ui.spinBoxNoiseMeanFirstSample->value() + 1);
	ui.spinBoxNoiseMeanFirstSample->setMaximum(ui.spinBoxNoiseMeanLastSample->value() - 1);

	ui.spinBoxNoiseMeanFirstSample->blockSignals(false);
	ui.spinBoxNoiseMeanLastSample->blockSignals(false);
	return;
}

/**
 * @brief Adapt the limits of the noise / mean sample range after nos has changed.
 */
void DialogChartSettings::setFirstLastSampleSpinBoxRange()
{
	uint32_t nos = settings.value(settingNosPath, settingNosDefault).toDouble();
	ui.spinBoxNoiseMeanLastSample->setMaximum(nos);
	ui.spinBoxNoiseMeanFirstSample->setMaximum(ui.spinBoxNoiseMeanLastSample->value() - 1);
	return;
}

/**
 * @brief Load board, camera and gamma of the greyscale image from the settings and limit the camera to camcnt of the board.
 */
void DialogChartSettings::loadGreyscaleSettings()
{	
	uint32_t drvno = settings.value(settingGreyscaleBoardPath, settingGreyscaleBoardDefault).toInt();
	settings.beginGroup("board" + QString::number(drvno));
	uint32_t cam = settings.value(settingGreyscaleCameraPath, settingGreyscaleCameraDefault).toInt();
	uint32_t camcnt = settings.value(settingCamcntPath, settingCamcntDefault).toDouble();
	uint32_t gammaBlack = settings.value(settingGreyscaleGammaBlackPath, settingGreyscaleGammaBlackDefault).toInt();
	uint32_t gammaWhite = settings.value(settingGreyscaleGammaWhitePath, settingGreyscaleGammaWhiteDefault).toInt();
	settings.endGroup();

	if (camcnt == 0) camcnt = 1;
	if (cam >= camcnt)
	{
		cam = settingGreyscaleCameraDefault;
		settings.beginGroup("board" + QString::number(drvno));
		settings.setValue(settingGreyscaleCameraPath, cam);
		settings.endGroup();
	}
	ui.spinBoxGreyscaleCamera->setMaximum(camcnt - 1);
	ui.spinBoxGreyscaleCamera->setEnabled(camcnt > 1);
	ui.labelGreyscaleCamera->setEnabled(camcnt > 1);

	ui.spinBoxGreyscaleBoard->blockSignals(true);
	ui.spinBoxGreyscaleCamera->blockSignals(true);
	ui.spinBoxGreyscaleGammaBlack->blockSignals(true);
	ui.spinBoxGreyscaleGammaWhite->blockSignals(true);

	ui.spinBoxGreyscaleBoard->setValue(drvno);
	ui.spinBoxGreyscaleCamera->setValue(cam);
	// white must be greater than black
	ui.spinBoxGreyscaleGammaBlack->setRange(0, 65534);
	ui.spinBoxGreyscaleGammaWhite->setRange(1, 65535);
	ui.spinBoxGreyscaleGammaBlack->setValue(gammaBlack);
	ui.spinBoxGreyscaleGammaWhite->setValue(gammaWhite);
	ui.spinBoxGreyscaleGammaWhite->setMinimum(ui.spinBoxGreyscaleGammaBlack->value() + 1);
	ui.spinBoxGreyscaleGammaBlack->setMaximum(ui.spinBoxGreyscaleGammaWhite->value() - 1);

	ui.spinBoxGreyscaleBoard->blockSignals(false);
	ui.spinBoxGreyscaleCamera->blockSignals(false);
	ui.spinBoxGreyscaleGammaBlack->blockSignals(false);
	ui.spinBoxGreyscaleGammaWhite->blockSignals(false);
	return;
}

/**
 * @brief Load the noise / mean and greyscale settings into the dialog.
 */
void DialogChartSettings::loadSettings()
{
	loadNoiseMeanSettings();
	loadGreyscaleSettings();
	return;
}

/**
 * @brief Axes can't be changed in greyscale mode, because the image always covers the whole plot area.
 */
void DialogChartSettings::updateControlsForDataMode()
{
	// axes
	bool enabled = !mainWindow->ui->radioButtonGreyscale->isChecked();
	ui.spinBoxXmin->setEnabled(enabled);
	ui.spinBoxXmax->setEnabled(enabled);
	ui.spinBoxYmin->setEnabled(enabled);
	ui.spinBoxYmax->setEnabled(enabled);
	ui.labelXmin->setEnabled(enabled);
	ui.labelXmax->setEnabled(enabled);
	ui.labelYmin->setEnabled(enabled);
	ui.labelYmax->setEnabled(enabled);

	//mirror x
	ui.checkBoxMirrorX->setEnabled(enabled);
	ui.labelMirrorX->setEnabled(enabled);
	return;
}

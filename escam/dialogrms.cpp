/*****************************************************************//**
 * @file   dialogrms.cpp
 * @copydoc dialogrms.h
 *********************************************************************/

#include "dialogrms.h"
#include "ui_dialogrms.h"
#include "lsc-gui.h"

DialogRMS::DialogRMS(QWidget* parent) :
	QDialog(parent),
	ui(new Ui::DialogRMS)
{
	ui->setupUi(this);

	// connect all UI changed signals to updateRMS slot
	connect(ui->spinBoxBoard, qOverload<int>(&QSpinBox::valueChanged), this, &DialogRMS::updateRMS);
	connect(ui->spinBoxCampos, qOverload<int>(&QSpinBox::valueChanged), this, &DialogRMS::updateRMS);
	connect(ui->spinBox_firstsample, qOverload<int>(&QSpinBox::valueChanged), this, &DialogRMS::updateRMS);
	connect(ui->spinBox_lastsample, qOverload<int>(&QSpinBox::valueChanged), this, &DialogRMS::updateRMS);
	connect(ui->spinBox_pixel, qOverload<int>(&QSpinBox::valueChanged), this, &DialogRMS::updateRMS);
	connect(ui->spinBox_block, qOverload<int>(&QSpinBox::valueChanged), this, &DialogRMS::updateRMS);
	connect(mainWindow, &MainWindow::nosChanged, this, &DialogRMS::updateSampleBlockLimits);

	settings.beginGroup("board" + QString::number(ui->spinBoxBoard->value()));
	int firstSample = settings.value(settingRMSFirstSamplePath, settingRMSFirstSampleDefault).toInt();
	int lastSample = settings.value(settingRMSLastSamplePath, settingRMSLastSampleDefault).toInt();
	int pixel = settings.value(settingRMSPixelPath, settingRMSPixelDefault).toInt();
	int block = settings.value(settingRMSBlockPath, settingRMSBlockDefault).toInt();
	settings.endGroup();
	updateSampleBlockLimits();
	ui->spinBox_lastsample->setValue(lastSample);
	ui->spinBox_firstsample->setValue(firstSample);
	ui->spinBox_pixel->setValue(pixel);
	ui->spinBox_block->setValue(block);
}

DialogRMS::~DialogRMS()
{
	delete ui;
}

void DialogRMS::updateRMS()
{
	//get values from UI
	uint32_t firstSample = ui->spinBox_firstsample->value() - 1;
	uint32_t lastSample = ui->spinBox_lastsample->value() - 1;
	uint32_t pixel = ui->spinBox_pixel->value();
	uint32_t campos = ui->spinBoxCampos->value();
	uint32_t drvno = ui->spinBoxBoard->value();
	uint32_t block = ui->spinBox_block->value() - 1;
	double mwf, trms;
	QString smwf, strms;

	//calculate trms
	mainWindow->lsc.calcTRMS(drvno, firstSample, lastSample, block, pixel, campos, &mwf, &trms);
	//convert the numbers to strings
	smwf = QString::number(mwf);
	strms = QString::number(trms);
	//show values
	ui->label_mwf->setText(smwf);
	ui->label_trms->setText(strms);
	if (ui->checkBoxTarget->isChecked())
	{
		double targetRMS = ui->doubleSpinBoxRMSTarget->value();
		if (trms >= targetRMS)
			mainWindow->lsc.abortMeasurement();
	}
}

void DialogRMS::initDialogRMS()
{
	if (mainWindow->lsc.numberOfBoards > 1)
		ui->spinBoxBoard->setMaximum(mainWindow->lsc.numberOfBoards - 1);
	else
	{
		ui->spinBoxBoard->setVisible(false);
		ui->labelBoard->setVisible(false);
	}
	on_spinBoxBoard_valueChanged(ui->spinBoxBoard->value());
	return;
}

void DialogRMS::on_spinBox_firstsample_valueChanged()
{
	ui->spinBox_lastsample->setMinimum(ui->spinBox_firstsample->value() + 1);
	settings.beginGroup("board" + QString::number(ui->spinBoxBoard->value()));
	settings.setValue(settingRMSFirstSamplePath, ui->spinBox_firstsample->value());
	settings.endGroup();
	return;
}

void DialogRMS::on_spinBox_lastsample_valueChanged()
{
	ui->spinBox_firstsample->setMaximum(ui->spinBox_lastsample->value() - 1);
	settings.beginGroup("board" + QString::number(ui->spinBoxBoard->value()));
	settings.setValue(settingRMSLastSamplePath, ui->spinBox_lastsample->value());
	settings.endGroup();
	return;
}

void DialogRMS::on_spinBox_pixel_valueChanged()
{
	settings.beginGroup("board" + QString::number(ui->spinBoxBoard->value()));
	settings.setValue(settingRMSPixelPath, ui->spinBox_pixel->value());
	settings.endGroup();
	return;
}

void DialogRMS::on_spinBox_block_valueChanged()
{
	settings.beginGroup("board" + QString::number(ui->spinBoxBoard->value()));
	settings.setValue(settingRMSBlockPath, ui->spinBox_block->value());
	settings.endGroup();
}

void DialogRMS::on_spinBoxBoard_valueChanged(int index)
{
	settings.beginGroup("board" + QString::number(index));
	int camcnt = settings.value(settingCamcntPath, settingCamcntDefault).toDouble();
	int pixel = settings.value(settingPixelPath, settingPixelDefault).toDouble();
	settings.endGroup();
	// set camcnt limit to UI
	if (camcnt > 0)
		ui->spinBoxCampos->setMaximum(camcnt - 1);
	else
		ui->spinBoxCampos->setMaximum(0);
	if (camcnt <= 1)
		ui->spinBoxCampos->setDisabled(true);
	else
		ui->spinBoxCampos->setDisabled(false);
	ui->spinBox_pixel->setMaximum(pixel - 1);
	updateSampleBlockLimits();
	return;
}

void DialogRMS::updateSampleBlockLimits()
{
	int nos = settings.value(settingNosPath, settingNosDefault).toDouble();
	ui->spinBox_lastsample->setMaximum(nos);
	ui->spinBox_firstsample->setMaximum(ui->spinBox_lastsample->value() - 1);
	int nob = settings.value(settingNobPath, settingNobDefault).toDouble();
	ui->spinBox_block->setMaximum(nob);
	return;
}

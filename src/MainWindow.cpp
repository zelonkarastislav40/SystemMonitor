// CLASS MainWindow
// FILE: src/MainWindow.cpp
// AUTHOR: Rastislav Zelonka
// PURPOUSE: MANAGES APPLICATION WINDOW AND ITS VISUAL CONTENTS.
// Detail: class creates a application window containing multiple UI elements, 
//			receives data from other classes included in header table and created as object members in this class
//			data are refreshed every 1000ms via timer - timeout signal conected to refresDashboard method which  calls method that receives needed data and updates the UI elements
// CHANGE LOG:
//version V01.0.1 | 16.12.2025 - Rastislav Zelonka - Creating basic window and UI elements showing CPU and RAM usage in % via labels and progress bars, connected MemoryMonitor and CPUmonitor classes to this class.


#include "MainWindow.h"

//CONSTRUCTOR
MainWindow::MainWindow()
{
	
	// FIRST CPU READING TO CREATE PREVIOUS RECORD
	cpu.readCpuInfo();
	cpu.calculateValues();
   	
	// SETTING UP TIMER
	timer = new QTimer(this);
	connect(timer, &QTimer::timeout , this, &MainWindow::refreshDash);
	timer->setInterval(1000);

	// Window setting	
	this->setWindowTitle("System Monitor");
	this->resize(900,600);


	//CREATE VARIABLES

	// Main Layout
	QVBoxLayout *mainLayout = new QVBoxLayout;
	QLabel *title = new QLabel;

	// Monitor Layout - child of Main Layout
	QHBoxLayout *monitorLayout = new QHBoxLayout;

	// CPU layout - under Monitor Layout
	QVBoxLayout *cpuLayout = new QVBoxLayout;
	cpuProgressBar = new QProgressBar;
	QLabel *cpuTitleLabel = new QLabel;
	cpuValueLabel = new QLabel;

	// RAM layout - under Monitor Layout
	QVBoxLayout *ramLayout = new QVBoxLayout;
	ramProgressBar = new QProgressBar;	
	QLabel *ramTitleLabel = new QLabel;
	ramValueLabel = new QLabel;

	// FILL HARDCODED LABELS	
	title->setText("SYSTEM MONITOR");
	ramTitleLabel->setText("RAM");
	cpuTitleLabel->setText("CPU");

	// SET EXPLICIT RANGE FOR PROGRESS BARS
	ramProgressBar->setRange(0,100);
	cpuProgressBar->setRange(0,100);

	
	//COMPOSE PARTS

	mainLayout->addWidget(title);
	title->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	mainLayout->addLayout(monitorLayout);

	ramLayout->addWidget(ramTitleLabel);
	ramTitleLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	ramLayout->addWidget(ramValueLabel);
	ramValueLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	ramLayout->addWidget(ramProgressBar);
	
	cpuLayout->addWidget(cpuTitleLabel);
	cpuTitleLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	cpuLayout->addWidget(cpuValueLabel);
	cpuValueLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	cpuLayout->addWidget(cpuProgressBar);
	
	cpuLayout->addStretch(1);
	ramLayout->addStretch(1);

	monitorLayout->addLayout(ramLayout);
	monitorLayout->addLayout(cpuLayout);

	monitorLayout->setStretch(0,1);
	monitorLayout->setStretch(1,1);

	monitorLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	mainLayout->setSpacing(20);
	this->setLayout(mainLayout);

	//INITIAL DATA READING AND TIMER START	
	this->refreshDash();
	timer->start();
}


// CHANGES DASBOARD VALUES BASED ON PASSED ARGS
void MainWindow::updateValues(double cpuPerc,double ramPerc)
{
	double revisedCpu = qBound(0.0, cpuPerc, 100.0); 
	double revisedRam = qBound(0.0, ramPerc, 100.0);   
	ramProgressBar->setValue(static_cast<int>(revisedRam));
	cpuProgressBar->setValue(static_cast<int>(revisedCpu));
	ramValueLabel->setText(QString::number(revisedRam,'f',1) + "%");
	cpuValueLabel->setText(QString::number(revisedCpu,'f',1) + "%");
	
}

// REFRESHES DASHBOARD | ITS CONNECTED TO TIMEOUT SIGNAL
void MainWindow::refreshDash()
{
	if(cpu.readCpuInfo() && cpu.calculateValues() && ram.readMemoryInfo())
	{
		this->updateValues(cpu.getCpuUsage(),ram.getUsedMemoryPerc());
	}
}
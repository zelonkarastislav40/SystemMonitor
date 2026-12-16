#include "MainWindow.h"

MainWindow::MainWindow()
		

{


	// 1. CREATE VARIABLES


	cpu.readCpuInfo();
	cpu.calculateValues();
   

	timer = new QTimer(this);
	connect(timer, &QTimer::timeout , this, &MainWindow::refreshDash);
	timer->setInterval(1000);
	timer->start();
	// Window setting
	
	this->setWindowTitle("System Monitor");
	this->resize(900,600);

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

	// 2. FILL DATA


	//Title section
	title->setText("SYSTEM MONITOR");
	ramTitleLabel->setText("RAM");
	cpuTitleLabel->setText("CPU");
	ramValueLabel->setText("40%");
	cpuValueLabel->setText("66%");

	ramProgressBar->setRange(0,100);
	cpuProgressBar->setRange(0,100);
	ramProgressBar->setValue(40);
	cpuProgressBar->setValue(66);
	
	// 3.COMPOSE PARTS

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

}

void MainWindow::updateValues(double cpuPerc,double ramPerc)
{
	double revisedCpu = qBound(0.0, cpuPerc, 100.0); 
	double revisedRam = qBound(0.0, ramPerc, 100.0);   
	ramProgressBar->setValue(static_cast<int>(revisedRam));
	cpuProgressBar->setValue(static_cast<int>(revisedCpu));
	ramValueLabel->setText(QString::number(revisedRam,'f',1) + "%");
	cpuValueLabel->setText(QString::number(revisedCpu,'f',1) + "%");
	
}
void MainWindow::refreshDash()
{
	if(cpu.readCpuInfo() && cpu.calculateValues() && ram.readMemoryInfo())
	{
		this->updateValues(cpu.getCpuUsage(),ram.getUsedMemoryPerc());
	}
}
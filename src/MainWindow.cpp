#include "MainWindow.h"

MainWindow::MainWindow()
		

{
	// 1. CREATE VARIABLES
	// Window setting
	QWidget *window = new QWidget;
	window->setWindowTitle("System Monitor");
	window->resize(900,600);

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
	
	monitorLayout->addLayout(ramLayout);
	monitorLayout->addLayout(cpuLayout);

	monitorLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	window->setLayout(mainLayout);
	window->show();

}
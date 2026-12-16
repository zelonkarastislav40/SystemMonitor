#include "MainWindow.h"

MainWindow::MainWindow()
		

{
	QWidget *window = new QWidget;

	window->setWindowTitle("System Monitor");
	window->resize(900,600);

	QVBoxLayout *mainLayout = new QVBoxLayout;
	QHBoxLayout *monitorLayout = new QHBoxLayout;
	QProgressBar *ramProgressBar = new QProgressBar;
	QProgressBar *cpuProgressBar = new QProgressBar;
	QLabel *title = new QLabel;

	title->setText("SYSTEM MONITOR");
	title->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	ramProgressBar->setValue(40);
	cpuProgressBar->setValue(66);
	
	mainLayout->addWidget(title);
	mainLayout->addLayout(monitorLayout);	
	monitorLayout->addWidget(ramProgressBar);
	monitorLayout->addWidget(cpuProgressBar);
	
	monitorLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
	window->setLayout(mainLayout);
	window->show();

}
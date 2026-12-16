#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>
#include <QProgressBar>
#include <QLabel>
#include <QString>
#include <QtGlobal>
#include <QTimer>
#include "MemoryMonitor.h"
#include "CPUmonitor.h"

class MainWindow : public QWidget
{
public:
    explicit MainWindow();
    void updateValues(double cpuPerc,double ramPerc);


private:
    void refreshDash();
    QProgressBar *ramProgressBar;
    QProgressBar *cpuProgressBar;
    QLabel *cpuValueLabel;
    QLabel *ramValueLabel;
    QTimer *timer;
    CPUmonitor cpu;
    MemoryMonitor ram;
};

#endif


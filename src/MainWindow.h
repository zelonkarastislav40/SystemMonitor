// CLASS MainWindow
// FILE: src/MainWindow.h
// AUTHOR: Rastislav Zelonka
// PURPOUSE: Header defining variables libraries and methods for MainWindow class
// Detail:  For more info see src/MainWindow.cpp
// CHANGE LOG:
//version V01.0.1 | 16.12.2025 - Rastislav Zelonka - defining constructor and methods to manage dashboard data visualization, definig variables which will be changed during app runtime, adding cpu and ram monitors as class members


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


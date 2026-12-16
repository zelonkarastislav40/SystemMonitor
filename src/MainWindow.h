#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>
#include <QProgressBar>
#include <QLabel>

class MainWindow : public QWidget
{
public:
    explicit MainWindow();

private:
    QProgressBar *ramProgressBar;
    QProgressBar *cpuProgressBar;
    QLabel *cpuValueLabel;
    QLabel *ramValueLabel;
};

#endif


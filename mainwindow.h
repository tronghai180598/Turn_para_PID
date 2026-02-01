#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSlider>
#include <QLabel>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QWidget>
#include <QPushButton>
#include <QDoubleSpinBox>
#include "kren_model.hpp"
#include "kren_ctrl.hpp"

#include <QtCharts>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onKpfChanged(int value);
    void onKpChanged(int value);
    void onKiChanged(int value);
    void onKdChanged(int value);
    void onSetpointChanged(double value);
    void onSimulationStep();
    void onStartStop();

private:
    void setupUI();
    void updatePlot();
    void resetSimulation();
    
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QGridLayout *controlLayout;
    
    QChartView *chartView;
    QChart *chart;
    QLineSeries *seriesFi;
    QLineSeries *seriesVi;
    QLineSeries *seriesUm;
    
    QSlider *sliderKpf;
    QSlider *sliderKp;
    QSlider *sliderKi;
    QSlider *sliderKd;
    
    QLabel *labelKpf;
    QLabel *labelKp;
    QLabel *labelKi;
    QLabel *labelKd;
    
    QDoubleSpinBox *setpointSpinBox;
    QPushButton *startStopButton;
    
    KrenMdl *mdl;
    KrenCtrl *ctrl;
    QTimer *simTimer;
    bool isRunning;
    
    float dt;
    float setFi;
    float currentTime;
    float plotStartTime;
    float plotDuration;
    bool isPlotting;
    
    QVector<double> timeData;
    QVector<double> fiData;
    QVector<double> viData;
    QVector<double> umData;
    
    int plotUpdateCounter;
    int lastPointCount;
    static const int MAX_POINTS = 3000;
    static const int PLOT_UPDATE_INTERVAL = 10;
    static const int SIM_STEPS_PER_TICK = 200;
    static const int DATA_SAMPLE_RATE = 10;
    static constexpr float PLOT_DURATION_SEC = 40.0f;
};

#endif // MAINWINDOW_H


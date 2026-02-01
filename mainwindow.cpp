#include "mainwindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QtCharts/QValueAxis>
#include <QPainter>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , isRunning(false)
    , dt(0.001)
    , setFi(500.0)
    , currentTime(0.0)
    , plotStartTime(0.0)
    , plotDuration(PLOT_DURATION_SEC)
    , isPlotting(false)
    , plotUpdateCounter(0)
    , lastPointCount(0)
{
    mdl = new KrenMdl();
    ctrl = new KrenCtrl();
    simTimer = new QTimer(this);
    
    setupUI();
    
    connect(simTimer, &QTimer::timeout, this, &MainWindow::onSimulationStep);
    
    timeData.reserve(MAX_POINTS);
    fiData.reserve(MAX_POINTS);
    viData.reserve(MAX_POINTS);
    umData.reserve(MAX_POINTS);
}

MainWindow::~MainWindow()
{
    delete mdl;
    delete ctrl;
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    
    QWidget *controlPanel = new QWidget();
    controlLayout = new QGridLayout(controlPanel);
    
    labelKpf = new QLabel("Kpf: 2.00");
    sliderKpf = new QSlider(Qt::Horizontal);
    sliderKpf->setRange(0, 1000);
    sliderKpf->setValue(200);
    connect(sliderKpf, &QSlider::valueChanged, this, &MainWindow::onKpfChanged);
    controlLayout->addWidget(new QLabel("Kpf:"), 0, 0);
    controlLayout->addWidget(sliderKpf, 0, 1);
    controlLayout->addWidget(labelKpf, 0, 2);
    
    labelKp = new QLabel("Kp: 2.00");
    sliderKp = new QSlider(Qt::Horizontal);
    sliderKp->setRange(0, 1000);
    sliderKp->setValue(200);
    connect(sliderKp, &QSlider::valueChanged, this, &MainWindow::onKpChanged);
    controlLayout->addWidget(new QLabel("Kp:"), 1, 0);
    controlLayout->addWidget(sliderKp, 1, 1);
    controlLayout->addWidget(labelKp, 1, 2);
    
    labelKi = new QLabel("Ki: 0.50");
    sliderKi = new QSlider(Qt::Horizontal);
    sliderKi->setRange(0, 1000);
    sliderKi->setValue(50);
    connect(sliderKi, &QSlider::valueChanged, this, &MainWindow::onKiChanged);
    controlLayout->addWidget(new QLabel("Ki:"), 2, 0);
    controlLayout->addWidget(sliderKi, 2, 1);
    controlLayout->addWidget(labelKi, 2, 2);
    
    labelKd = new QLabel("Kd: 0.02");
    sliderKd = new QSlider(Qt::Horizontal);
    sliderKd->setRange(0, 200);
    sliderKd->setValue(2);
    connect(sliderKd, &QSlider::valueChanged, this, &MainWindow::onKdChanged);
    controlLayout->addWidget(new QLabel("Kd:"), 3, 0);
    controlLayout->addWidget(sliderKd, 3, 1);
    controlLayout->addWidget(labelKd, 3, 2);
    
    setpointSpinBox = new QDoubleSpinBox();
    setpointSpinBox->setRange(-1000, 1000);
    setpointSpinBox->setValue(500);
    setpointSpinBox->setDecimals(1);
    connect(setpointSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onSetpointChanged);
    controlLayout->addWidget(new QLabel("Setpoint:"), 4, 0);
    controlLayout->addWidget(setpointSpinBox, 4, 1);
    
    startStopButton = new QPushButton("Start");
    connect(startStopButton, &QPushButton::clicked, this, &MainWindow::onStartStop);
    controlLayout->addWidget(startStopButton, 4, 2);
    
    mainLayout->addWidget(controlPanel);
    
    chart = new QChart();
    chart->setTitle("Real-time PID Control");
    
    seriesFi = new QLineSeries();
    seriesFi->setName("Fi");
    seriesFi->setColor(QColor(255, 128, 128));
    
    seriesVi = new QLineSeries();
    seriesVi->setName("Vi");
    seriesVi->setColor(QColor(128, 128, 255));
    
    seriesUm = new QLineSeries();
    seriesUm->setName("Um");
    seriesUm->setColor(QColor(128, 128, 128));
    
    chart->addSeries(seriesFi);
    chart->addSeries(seriesVi);
    chart->addSeries(seriesUm);
    
    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText("Time (s)");
    axisX->setRange(0, 20);
    
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Value");
    axisY->setRange(-1000, 1000);
    
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    
    seriesFi->attachAxis(axisX);
    seriesFi->attachAxis(axisY);
    seriesVi->attachAxis(axisX);
    seriesVi->attachAxis(axisY);
    seriesUm->attachAxis(axisX);
    seriesUm->attachAxis(axisY);
    
    chart->legend()->setVisible(true);
    
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    
    mainLayout->addWidget(chartView);
    
    onKpfChanged(200);
    onKpChanged(200);
    onKiChanged(50);
    onKdChanged(2);
}

void MainWindow::resetSimulation()
{
    bool wasRunning = isRunning;
    if (wasRunning) {
        simTimer->stop();
    }
    
    if (mdl) {
        delete mdl;
        mdl = nullptr;
    }
    if (ctrl) {
        delete ctrl;
        ctrl = nullptr;
    }
    
    mdl = new KrenMdl();
    ctrl = new KrenCtrl();
    
    currentTime = 0.0;
    timeData.clear();
    fiData.clear();
    viData.clear();
    umData.clear();
    
    if (seriesFi && seriesVi && seriesUm) {
        seriesFi->clear();
        seriesVi->clear();
        seriesUm->clear();
    }
    
    float kpfVal = sliderKpf->value() / 100.0f;
    float kpVal = sliderKp->value() / 100.0f;
    float kiVal = sliderKi->value() / 100.0f;
    float kdVal = sliderKd->value() / 100.0f;
    
    ctrl->setKpf(kpfVal);
    ctrl->setKp(kpVal);
    ctrl->setKi(kiVal);
    ctrl->setKd(kdVal);
    
    isPlotting = true;
    plotStartTime = 0.0;
    plotUpdateCounter = 0;
    lastPointCount = 0;
    
    if (wasRunning) {
        simTimer->start(1);
    }
}

void MainWindow::onKpfChanged(int value)
{
    float val = value / 100.0f;
    labelKpf->setText(QString("Kpf: %1").arg(val, 0, 'f', 2));
    if (isRunning && ctrl) {
        resetSimulation();
    } else if (ctrl) {
        ctrl->setKpf(val);
    }
}

void MainWindow::onKpChanged(int value)
{
    float val = value / 100.0f;
    labelKp->setText(QString("Kp: %1").arg(val, 0, 'f', 2));
    if (isRunning && ctrl) {
        resetSimulation();
    } else if (ctrl) {
        ctrl->setKp(val);
    }
}

void MainWindow::onKiChanged(int value)
{
    float val = value / 100.0f;
    labelKi->setText(QString("Ki: %1").arg(val, 0, 'f', 2));
    if (isRunning && ctrl) {
        resetSimulation();
    } else if (ctrl) {
        ctrl->setKi(val);
    }
}

void MainWindow::onKdChanged(int value)
{
    float val = value / 100.0f;
    labelKd->setText(QString("Kd: %1").arg(val, 0, 'f', 2));
    if (isRunning && ctrl) {
        resetSimulation();
    } else if (ctrl) {
        ctrl->setKd(val);
    }
}

void MainWindow::onSetpointChanged(double value)
{
    setFi = value;
}

void MainWindow::onStartStop()
{
    if (isRunning) {
        simTimer->stop();
        startStopButton->setText("Start");
        isRunning = false;
    } else {
        timeData.clear();
        fiData.clear();
        viData.clear();
        umData.clear();
        
        resetSimulation();
        simTimer->start(1);
        startStopButton->setText("Stop");
        isRunning = true;
    }
}
void MainWindow::onSimulationStep()
{
    if (!mdl || !ctrl || !isRunning) {
        return;
    }
    
    if (isPlotting && (currentTime - plotStartTime) >= plotDuration) {
        isPlotting = false;
    }
    
    for (int i = 0; i < SIM_STEPS_PER_TICK; ++i) {
        if (!mdl || !ctrl) break;
        
        float uM = ctrl->updateCtrl(dt, setFi, mdl->getFi(), mdl->getVi());
        mdl->updateMdl(dt, uM);
        currentTime += dt;
        
        if (isPlotting && i % DATA_SAMPLE_RATE == 0) {
            if (timeData.size() >= MAX_POINTS) {
                timeData.removeFirst();
                fiData.removeFirst();
                viData.removeFirst();
                umData.removeFirst();
            }
            
            timeData.append(currentTime);
            fiData.append(mdl->getFi());
            viData.append(mdl->getVi());
            umData.append(uM);
        }
    }
    
    if (isPlotting) {
        plotUpdateCounter++;
        if (plotUpdateCounter >= PLOT_UPDATE_INTERVAL) {
            updatePlot();
            plotUpdateCounter = 0;
        }
    }
}

void MainWindow::updatePlot()
{
    if (timeData.isEmpty() || !seriesFi || !seriesVi || !seriesUm) return;
    
    int currentPointCount = timeData.size();
    
    if (currentPointCount < lastPointCount) {
        lastPointCount = 0;
    }
    
    if (currentPointCount > lastPointCount) {
        int newPoints = currentPointCount - lastPointCount;
        int batchSize = qMin(50, newPoints);
        
        for (int i = lastPointCount; i < lastPointCount + batchSize; ++i) {
            if (i < timeData.size() && i < fiData.size() && i < viData.size() && i < umData.size()) {
                seriesFi->append(timeData[i], fiData[i]);
                seriesVi->append(timeData[i], viData[i]);
                seriesUm->append(timeData[i], umData[i]);
            }
        }
        lastPointCount += batchSize;
    }
    
    chart->update();
}


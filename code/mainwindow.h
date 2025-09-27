#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QDir>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries> // 如果用折线图
#include <QtCharts/QValueAxis>
#include <QVBoxLayout>
#include "jsonmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QTimer* m_timer;
    int m_count;
    JsonManager* m_jsonMgr;

    QLineSeries* tempSeries;
    QLineSeries* pressureSeries;
    QValueAxis* axisX;
    QValueAxis* axisY;

    QChartView* createLineChart(QLineSeries* series,
                                const QString& title,
                                const QString& xLabel,
                                const QString& yLabel,
                                int xRange, int yRange,
                                QWidget* container);

    void updateUI(const QList<SensorData>& devices);


private slots:
    void onToggleSwitch();
    void updateData();
};
#endif // MAINWINDOW_H

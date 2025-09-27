#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_timer(new QTimer(this))
    , m_count(0)
    , m_jsonMgr(new JsonManager("/Users/zgq/Documents/Qt/widget/QJsonStudy/data.json"))
{
    ui->setupUi(this);
    setWindowTitle("EnvMonitor");

    // 创建曲线图
    tempSeries = new QLineSeries();
    pressureSeries = new QLineSeries();

    createLineChart(tempSeries, "实时温度曲线", "序号", "温度(°C)", 100, 50, ui->widgetChart);
    createLineChart(pressureSeries, "实时压强曲线", "序号", "压强(kPa)", 100, 200, ui->pressureChart);

    // 定时器设置
    m_timer->setInterval(5000);
    connect(m_timer, &QTimer::timeout, this, &MainWindow::updateData);
    connect(ui->readDataButton, &QPushButton::clicked, this, &MainWindow::onToggleSwitch);
}

MainWindow::~MainWindow()
{
    if(m_timer->isActive())
    {
        m_timer->stop();
    }
    delete m_jsonMgr;
    delete ui;
}

void MainWindow::onToggleSwitch()
{
    QString btnText = ui->readDataButton->text();
    if(btnText == "ReadData")
    {
        m_timer->start();
        ui->readDataButton->setText("StopRead");
    }
    else if(btnText == "StopRead")
    {
        m_timer->stop();
        ui->readDataButton->setText("ReadData");
    }
}

void MainWindow::updateData()
{
    // 生成并写入
    QJsonArray arr = m_jsonMgr->generateDevicesJson();
    m_jsonMgr->saveJsonToFile(arr);

    // 读取并解析
    QJsonArray readArr = m_jsonMgr->loadJsonFromFile();
    QList<SensorData> devices = m_jsonMgr->parseJson(readArr);

    // 更新 UI
    updateUI(devices);
}

QChartView* MainWindow::createLineChart(QLineSeries* series,
                                 const QString& title,
                                 const QString& xLabel,
                                 const QString& yLabel,
                                 int xRange, int yRange,
                                 QWidget* container)
{
    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(title);
    chart->legend()->hide();

    QValueAxis* axisX = new QValueAxis;
    axisX->setRange(0, xRange);
    axisX->setLabelFormat("%d");
    axisX->setTitleText(xLabel);

    QValueAxis* axisY = new QValueAxis;
    axisY->setRange(0, yRange);
    axisY->setTitleText(yLabel);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisX);
    series->attachAxis(axisY);

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout* layout = new QVBoxLayout(container);
    layout->addWidget(chartView);
    container->setLayout(layout);

    return chartView;
}

void MainWindow::updateUI(const QList<SensorData>& devices)
{
    for(const auto& dev : devices)
    {
        ui->idLabel->setText(dev.deviceId);
        ui->timeStampLabel->setText(dev.timestamp);
        ui->temperatureLabel->setText(QString::number(dev.temperature));
        ui->humidityLabel->setText(QString::number(dev.humidity));
        ui->pressureLabel->setText(QString::number(dev.pressure));

        m_count++;
        tempSeries->append(m_count, dev.temperature);
        pressureSeries->append(m_count, dev.pressure);
        break;
    }
}

#ifndef JSONMANAGER_H
#define JSONMANAGER_H

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QDateTime>
#include <QRandomGenerator>
#include <QDebug>

struct SensorData
{
    QString deviceId;
    QString timestamp;
    double temperature;
    double humidity;
    double pressure;
};

class JsonManager
{
public:
    JsonManager(const QString& filePath);

    QJsonArray generateDevicesJson();
    bool saveJsonToFile(const QJsonArray& arr);
    QJsonArray loadJsonFromFile();

    QList<SensorData> parseJson(const QJsonArray& arr);

private:
    QString m_filePath;
};

#endif // JSONMANAGER_H

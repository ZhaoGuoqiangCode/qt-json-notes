#include "jsonmanager.h"

JsonManager::JsonManager(const QString& filePath)
    : m_filePath(filePath)
{

}

QJsonArray JsonManager::generateDevicesJson()
{
    QJsonArray devicesArray;

    // Devices 1
    QJsonObject device1Obj;
    device1Obj.insert("device_id", "STM32F103-01");
    device1Obj.insert("timestamp", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

    QJsonObject sensors1;
    sensors1.insert("temperature", QRandomGenerator::global()->bounded(0, 40));
    sensors1.insert("humidity", 40.0 + 20.0 * QRandomGenerator::global()->generateDouble());
    sensors1.insert("pressure", 70.0 + 40.0 * QRandomGenerator::global()->generateDouble());
    device1Obj.insert("sensors", sensors1);

    devicesArray.append(device1Obj);

    // Devices 2
    QJsonObject device2Obj;
    device2Obj.insert("device_id", "ESP32-02");
    device2Obj.insert("timestamp", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));

    QJsonObject sensors2;
    sensors2.insert("temperature", QRandomGenerator::global()->bounded(0, 40));
    sensors2.insert("humidity", 40.0 + 20.0 * QRandomGenerator::global()->generateDouble());
    sensors2.insert("pressure", 70.0 + 40.0 * QRandomGenerator::global()->generateDouble());
    device2Obj.insert("sensors",sensors2);

    devicesArray.append(device2Obj);

    return devicesArray;
}

bool JsonManager::saveJsonToFile(const QJsonArray& arr)
{
    QFile file(m_filePath);
    if(!file.open(QIODevice::WriteOnly))
    {
        qWarning() << "无法打开文件写入:" << m_filePath;
        return false;
    }

    QJsonDocument doc(arr);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    return true;
}

QJsonArray JsonManager::loadJsonFromFile()
{
    QFile file(m_filePath);
    if(!file.open(QIODevice::ReadOnly))
    {
        qWarning() << "无法打开文件读取:" << m_filePath;
        return {};
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if(!doc.isArray())
    {
        qWarning() << "JSON 顶层不是数组";
        return {};
    }

    return doc.array();
}

QList<SensorData> JsonManager::parseJson(const QJsonArray& arr)
{
    QList<SensorData> list;

    for(auto val : arr)
    {
        if(!val.isObject())
        {
            continue;
        }

        QJsonObject obj = val.toObject();

        SensorData data;
        data.deviceId = obj.value("device_id").toString();
        data.timestamp = obj.value("timestamp").toString();

        QJsonObject sensors = obj.value("sensors").toObject();
        data.temperature = sensors.value("temperature").toDouble();
        data.humidity = sensors.value("humidity").toDouble();
        data.pressure = sensors.value("pressure").toDouble();

        list.append(data);
    }

    return list;
}

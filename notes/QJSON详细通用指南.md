# QJSON详细通用指南
## 1、基础概念
+ Qt 的 QJSON 用于处理 JSON 数据，在 Qt 中主要涉及以下类：

| 类名 | 功能 | 说明 |
| :---: | :---: | :---: |
| QJsonDocument | JSON 文档整体 | 可以读写 JSON 字符串或文件 |
| QJsonObject | JSON 对象 | 类似字典 `{ "key": value }` |
| QJsonArray | JSON 数组 | 类似数组 `[value1, value2]` |
| QJsonValue | JSON 单个值 | 支持类型：String, Number, Bool, Object, Array, Null |


:::info
+ 小提示：
    - QJsonDocument 里面放对象或数组；
    - 对象可以嵌套对象或者数组；
    - 数组可以嵌套对象或者数组；

:::

## 2、创建与解析 JSON
### 2.1 创建对象
```cpp
QJsonObject obj;
obj["name"] = "Alice";
obj["age"] = 26;
obj["pass"] = true;
```

### 2.2 创建数组
```cpp
QJsonArray arr;
arr.append(1);
arr.append(2);
arr.append(3);
```

### 2.3 封装成文档
```cpp
QJsonDocument doc(obj);		// 对象
QJsonDocument docArr(arr);		// 数组
```

### 2.4 转成 JSON 字符串
```cpp
QByteArray jsonStr = doc.toJson(QJsonDocument::Indented);		// 格式化
QByteArray compactStr = doc.toJson(QJsonDocument::Compact);		// 紧凑
```

### 2.5 解析 JSON 字符串
```cpp
QString str = R"({"name": "Alice", "age": 26})";
QJsonDocument doc = QJsonDocument::fromJson(str.toUtf8());
if(doc.isObject())
{
    QJsonObject obj = doc.object;
    QString name = obj["name"].toString();
    int age = object["age"].toInt();
}
```

## 3、QJsonObject 操作
### 3.1 获取值
```cpp
QString name = obj["name"].toString();
int age = obj["age"].toInt();
bool pass = obj["pass"].toBool();
```

### 3.2 判断 & 删除键
```cpp
if(obj.contains("age"))
{
    obj.remove("age");
}
```

### 3.3 遍历对象
```cpp
for(auto key : obj.keys())
{
    qDebug() << key << " : " << obj[key];
}
```

## 4、QJsonArray 操作
### 4.1 创建 & 添加元素
```cpp
QJsonArray arr;
arr.append("A");
arr.append("B");
arr.append(100);
```

### 4.2 遍历数组
```cpp
for(const QJsonValue &val : arr)
{
    if(val.isString())
    {
        qDebug() << val.toString();
    }
    else if(val.isDouble())
    {
        qDebug() << val.toInt();
    }
}
```

### 4.3 嵌套数组
```cpp
QJsonArray arr2;
arr2.append(arr);		// 嵌套数组
arr2.append(200);
```

## 5、QJsonValue 使用
### 5.1 类型判断
```cpp
QJsonValue val = obj["score"];
if(val.isString()) {……}
if(val.isBool()) {……}
if(val.isDouble()) {……}
if(val.isObject()) {……}
if(val.isArray()) {……}
```

#### 5.2 获取值
```cpp
QString str = val.toString();
int num = val.toInt();
bool b = val.toBool();
QJsonObject o = val.toObject();
QJsonArray a = val.toArray();
```

## 6、文件操作
### 6.1 写 JSON 文件
```cpp
QFile file("data.json");
if(file.open(QIODevice::WriteOnly))
{
    file.write(doc.toJson(QJsonDocument::Indented));		// 格式化
    file.close();
}
```

### 6.2 读 JSON 文件
```cpp
QFile file("data.json");
if(file.open(QIODevice::ReadOnly))
{
    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    file.close();
}
```

## 7、嵌套 JSON
### 7.1 嵌套对象
```cpp
QJsonObject address;
address["city"] = "Beijing";
address["zip"] = "100000";

QJsonObject person;
person["name"] = "Alice";
person["age"] = 26;
person["address"] = address;
```

### 7.2 嵌套数组
```cpp
QJsonArray scores;
scores.append(90);
scores.append(95);
person["scores"] = scores;
```

## 8、动态增删改
```cpp
QJsonObject obj = doc.object();
obj["age"] = obj["age"].toInt() + 1;		// 修改
obj["gender"] = "female";		// 添加
obj.remove("pass");		// 删除
doc.setObject(obj);		// 重新写回文档
```

## 9、遍历（递归解析）
```cpp
void printJson(const QJsonValue &val)
{
    if(val.isObject())
    {
        QJsonObject obj = val.toObject();
        for(const QString &key : obj.keys())
        {
            printJson(obj[key]);
        }
    }
    else if(val.isArray())
    {
        QJsonArray arr = val.toArray();
        for(const QJsonValue &v : arr)
        {
            printJson(v);
        }
    }
    else
    {
        qDebug() << val;
    }
}
```

## 10、与 QVariant/QMap/QStringList 结合
```cpp
// QVariantMap -> QJsonObject
QVariantMap map;
map["name"] = "Alice";
map["age"] = 26;
QJsonObject obj = QJsonObject::fromVariantMap(map);

// QStringList -> QJsonArray
QStringList list{"A","B","C"};
QJsonArray arr;
for(const QString &s : list) arr.append(s);
```

## 11、常见注意事项
1. **修改对象/数组后一定要重新 set 回文档**
2. **类型判断**：访问前判断 `isString()` / `isObject()` / `isArray()`
3. **嵌套解析要递归**
4. **JSON 必须 UTF-8**，否则解析失败

## 12、 实战示例：上位机传感器数据存储  
```cpp
QJsonArray sensors;

for(int i = 0; i < 3; i++)
{
    QJsonObject sensor;
    sensor["id"] = i + 1;
    sensor["name"] = QString("Sensor%1").arg(i + 1);
    sensor["value"] = qrand() % 100;
    sensors.append(sensor);
}

QJsonObject root;
root["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
root["sensors"] = sensors;

QJsonDocument doc(root);
QFile file("sensors.json");
if(file.open(QIODevice::WriteOnly))
{
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}
```

## 13、JSON 数据处理流程
```cpp
发送方：
QJsonObject/QJsonArray → QJsonDocument → toJson() → QByteArray → 发送

接收方：
QByteArray → QJsonDocument::fromJson() → QJsonObject/QJsonArray

```

```cpp
【构建 JSON 数据】
QJsonObject / QJsonArray
        │
        ▼
【封装文档】
QJsonDocument doc(obj/arr)
        │
        ▼
【序列化为字节流】
QByteArray data = doc.toJson(QJsonDocument::Compact/Indented)
        │
        ├─> 可选显示调试
        │   QString str = QString::fromUtf8(data)
        ▼
【发送/保存】
socket.write(data)  /  QFile.write(data)
        │
        ▼ 网络传输 / 文件存储（字节流）
        │
        ▼
【接收方接收】
QByteArray recvData = socket.readAll()  / QFile.readAll()
        │
        ▼
【解析 JSON 文档】
QJsonParseError error;
QJsonDocument doc = QJsonDocument::fromJson(recvData, &error)
        │
        ▼
【获取数据】
QJsonObject obj = doc.object()   /   QJsonArray arr = doc.array()
        │
        └─> 可选 QVariant 互转
            QVariantMap map = obj.toVariantMap()
            QVariantList list = arr.toVariantList()

```

### <font style="color:rgb(0, 0, 0);">🔹</font><font style="color:rgb(0, 0, 0);"> 核心说明</font>
1. **<font style="color:rgb(0, 0, 0);">发送和接收都是</font>****<font style="color:rgb(0, 0, 0);"> </font>**`**<font style="color:rgb(0, 0, 0);">QByteArray</font>**`
    - <font style="color:rgb(0, 0, 0);">JSON 文本本质上是 UTF-8 编码的字节流</font>
    - <font style="color:rgb(0, 0, 0);">网络/文件都直接传输字节流</font>
2. **<font style="color:rgb(0, 0, 0);">QString 只是显示/调试用</font>**
    - <font style="color:rgb(0, 0, 0);">可以从</font><font style="color:rgb(0, 0, 0);"> </font>`<font style="color:rgb(0, 0, 0);">QByteArray</font>`<font style="color:rgb(0, 0, 0);"> </font><font style="color:rgb(0, 0, 0);">用</font><font style="color:rgb(0, 0, 0);"> </font>`<font style="color:rgb(0, 0, 0);">QString::fromUtf8()</font>`<font style="color:rgb(0, 0, 0);"> </font><font style="color:rgb(0, 0, 0);">转换</font>
    - <font style="color:rgb(0, 0, 0);">不能直接发送</font>
3. **<font style="color:rgb(0, 0, 0);">互转技巧</font>**
    - `<font style="color:rgb(0, 0, 0);">QJsonObject</font>`<font style="color:rgb(0, 0, 0);"> </font><font style="color:rgb(0, 0, 0);">↔</font><font style="color:rgb(0, 0, 0);"> </font>`<font style="color:rgb(0, 0, 0);">QVariantMap</font>`
    - `<font style="color:rgb(0, 0, 0);">QJsonArray</font>`<font style="color:rgb(0, 0, 0);"> </font><font style="color:rgb(0, 0, 0);">↔</font><font style="color:rgb(0, 0, 0);"> </font>`<font style="color:rgb(0, 0, 0);">QVariantList</font>`
    - `<font style="color:rgb(0, 0, 0);">QJsonValue</font>`<font style="color:rgb(0, 0, 0);"> </font><font style="color:rgb(0, 0, 0);">↔</font><font style="color:rgb(0, 0, 0);"> </font>`<font style="color:rgb(0, 0, 0);">QVariant</font>`
4. **<font style="color:rgb(0, 0, 0);">toJson / fromJson</font>**
    - `<font style="color:rgb(0, 0, 0);">QJsonDocument::toJson()</font>`<font style="color:rgb(0, 0, 0);"> </font><font style="color:rgb(0, 0, 0);">→</font><font style="color:rgb(0, 0, 0);"> </font>`<font style="color:rgb(0, 0, 0);">QByteArray</font>`
    - `<font style="color:rgb(0, 0, 0);">QJsonDocument::fromJson(QByteArray)</font>`<font style="color:rgb(0, 0, 0);"> → </font>`<font style="color:rgb(0, 0, 0);">QJsonDocument</font>`


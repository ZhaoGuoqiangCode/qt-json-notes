# Qt中QJson中常用的函数及功能
+ Qt 中的 Qjson 类主要涉及三个类：QJsonDocument、QJsonObject、QJsonArray，另外还有 QJsonValue。

## 1、QJsonDocument（表示整个 JSON 文档）
### 1.1 常用函数
| 函数 | 功能 | 备注 |
| :---: | :---: | :---: |
| QJsonDocument doc(obj);       // obj 是 QJsonObject<br/>QJsonDocument doc(arr);       // arr 是 QJsonArray<br/> | <font style="color:rgb(0, 0, 0);">将 JSON 数据结构（对象或数组）包装成 JSON 文档；创建一个 </font>`<font style="color:rgb(0, 0, 0);">QJsonDocument</font>`<font style="color:rgb(0, 0, 0);"> 实例</font> |  |
| static QJsonDocument QJsonDocument::fromJson(<br/>    const QByteArray &json, <br/>    QJsonParseError *error = nullptr<br/>); | 将 Json 字符串解析成 QJsonDocument | error 可用于捕获解析错误 |
| QByteArray QJsonDocument::**toJson**(QJsonDocument::JsonFormat format = QJsonDocument::Indented) const; | 将 QJsonDocument 转换为 JSON 字符串 | Indented 输出带缩进，Compact 紧凑无空格 |
| isNull() | 判断文档是否为空 | 即未解析或没有内容 |
| isEmpty() | 判断文档是否为空 | JSON 文档可能解析成功但没有数据 |
| isObject() | 判断顶层是否为 JSON 对象 | 对象对应 {} |
| isArray() | 判断顶层是否为 JSON 数组 | 数组对应 [] |
| object() | 获取顶层 QJsonObject | 调用前应先判断 isObject() 为 true |
| array() | 获取顶层<br/>QJsonArray | 调用前应先判断 isArray() 为 true |


### 1.2 示例
```cpp
QByteArray jsonData = R"({"name":"Tom","age":25})";
QJsonParseError error;
QJsonDocument doc = QJsonDocument::fromJson(jsonData, &error);

if(error.error == QJsonParseError::NoError && doc.isObject())
{
    QJsonObject obj = doc.object();
    qDebug() << obj.value("name").toString();		// 输出 Tom
}
```

## 2、QJsonObject（表示 JSON 对象 {} ）
+ QJsonObject 是键值对的集合
    - 键是**字符串**；
    - 值是 **QJsonValue**。

### 2.1 常用函数
| 函数 | 功能 | 备注 |
| :---: | :---: | :---: |
| insert(const QString &key, const QJsonValue &value) | 插入或修改键值对 | 如果 key 已经存在，会覆盖 |
| value(const QString &key) | 根据 key 获取对应 QJsonValue | 若 key 不存在，返回 QJsonValue::Undefined |
| contains(const QString &key) | 判断对象中是否存在某个 key | 返回 bool |
| remove(const QString &key) | 删除 key 对应的键值对 | 如果 key 不存在不会报错 |
| keys() | 返回所有 key 的列表 | 类型 QStringList |
| size() / count() | 返回键值对数量 | 两者等价 |
| toVariantMap() | 转为 QVariantMap | 便于和 Qt 其他模块交互 |
| operator() | 可用 obj["key"] 访问和修改 | 与 insert 功能类似 |


### 2.2 示例
```cpp
QJsonObject obj;
obj.insert("name", "Alice");
obj.insert("age", 30);

if(obj.contains("age"))
{
    int age = obj.value("age").toInt();
    qDebug() << age;		// 输出 30
}
```

## 3、QJsonArray（表示 JSON 数组 []）
+ QJsonArray 是有序的 JSON 值列表。

### 3.1 常用函数
| 函数 | 功能 | 备注 |
| :---: | :---: | :---: |
| append(const QJsonValue &value) | 在数组的末尾添加元素 | 可以是对象、数组、字符串、数字等 |
| insert(int i, const QJsonValue &value) | 在指定位置插入元素 | 如果 i 超出范围，则追加到末尾 |
| size() / count() | 返回数组长度 | 两者等价 |
| at(int i) | 获取第 i 个元素（返回 QJsonValue） | 索引越界返回 QJsonValue::Undefined |
| removeAt(int i) | 删除指定位置的元素 | 索引越界无效 |
| replace(int i, const QJsonValue &value) | 替换数组中某个位置的元素 | 索引越界无效 |
| toVariantList() | 转为 QVariantList | 方便和 Qt 其他模块交互 |
| operator | 支持 arr[i] 获取和修改 | 方便操作数组 |


### 3.2 示例
```cpp
QJsonArray arr;
arr.append(1);
arr.append(2);
arr.append(3);

for(int i = 0; i < arr.size(); i++)
{
    qDebug() << arr.at(i).toInt();		// 输出 1 2 3
}
```

## 4、QJsonValue（表示 JSON 值）
+ QJsonValue 是 JSON 中的值类型，可能是：
    - 对象：QJsonObject
    - 数组：QJsonArray
    - 字符串：QString
    - 数字：double
    - 布尔：bool
    - 空：QJsonValue::Null
    - 未定义：QJsonValue::Undefined

### 4.1 常用函数
| 函数 | 功能 | 备注 |
| :---: | :---: | :---: |
| toString() | 转为字符串 | 非字符串值会尝试转换 |
| toInt(int defaultValue = 0) | 转为 int | 非整型值会获取整数部分或者返回 defaultValue |
| toDouble(double defaultValue = 0.0) | 转为 double | 非数字值返回 defaultValue |
| toBool() | 转为 bool | 非布尔值会尝试转换 |
| toArray() | 转为 QJsonArray | 调用前需确保 isArray() 为 true |
| toObject() | 转为 QJsonObject | 调用前需确保 isObject()为 true |
| isNull() | 判断是否是 JSON null | JSON 的 null |
| isBool() / isDouble() / isString() / isArray() / isObject() | 判断类型 | 很常用，防止类型错误 |


### 4.2 示例
```cpp
QJsonValue val1 = 123;
qDebug() << val1.toInt();		// 输出 123

QJsonValue val2 = "hello";	
qDebug() << val2.toString();		// 输出 hello
```

## 5、总结与使用技巧
1. 解析 JSON：
    - 顶层对象➡️doc.object()
    - 顶层数组➡️doc.array()
2. QJsonObject 与 QJsonArray：
    - QJsonObject 用于键值对，顺序不保证
    - QJsonArray 用于有序列表
3. QJsonValue：
    - 是所有值的包装，操作时注意类型检查
    - 遇到嵌套结构，可以递归解析
4. 与 QVariant 互通
    - toVariantMap() / toVariantList() 很方便 Qt UI 和模型使用


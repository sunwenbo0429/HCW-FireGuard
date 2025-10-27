/****************************************************************************
** Meta object code from reading C++ file 'mqttclient.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.6.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../mqttclient.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mqttclient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.6.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSMqttClientENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSMqttClientENDCLASS = QtMocHelpers::stringData(
    "MqttClient",
    "connected",
    "",
    "disconnected",
    "connectionError",
    "error",
    "messageReceived",
    "topic",
    "message",
    "sensorDataReceived",
    "data",
    "commandReceived",
    "command",
    "statusChanged",
    "status",
    "alarmReceived",
    "alarmType",
    "alarmData",
    "gasLeakAlarmReceived",
    "temperatureAlarmReceived",
    "humidityAlarmReceived",
    "sendSensorData",
    "temperature",
    "humidity",
    "smoke",
    "gas",
    "sendControlCommand",
    "device",
    "action",
    "onConnected",
    "onDisconnected",
    "onStateChanged",
    "QMqttClient::ClientState",
    "state",
    "onErrorChanged",
    "QMqttClient::ClientError",
    "onMessageReceived",
    "QMqttTopicName"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSMqttClientENDCLASS_t {
    uint offsetsAndSizes[76];
    char stringdata0[11];
    char stringdata1[10];
    char stringdata2[1];
    char stringdata3[13];
    char stringdata4[16];
    char stringdata5[6];
    char stringdata6[16];
    char stringdata7[6];
    char stringdata8[8];
    char stringdata9[19];
    char stringdata10[5];
    char stringdata11[16];
    char stringdata12[8];
    char stringdata13[14];
    char stringdata14[7];
    char stringdata15[14];
    char stringdata16[10];
    char stringdata17[10];
    char stringdata18[21];
    char stringdata19[25];
    char stringdata20[22];
    char stringdata21[15];
    char stringdata22[12];
    char stringdata23[9];
    char stringdata24[6];
    char stringdata25[4];
    char stringdata26[19];
    char stringdata27[7];
    char stringdata28[7];
    char stringdata29[12];
    char stringdata30[15];
    char stringdata31[15];
    char stringdata32[25];
    char stringdata33[6];
    char stringdata34[15];
    char stringdata35[25];
    char stringdata36[18];
    char stringdata37[15];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSMqttClientENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSMqttClientENDCLASS_t qt_meta_stringdata_CLASSMqttClientENDCLASS = {
    {
        QT_MOC_LITERAL(0, 10),  // "MqttClient"
        QT_MOC_LITERAL(11, 9),  // "connected"
        QT_MOC_LITERAL(21, 0),  // ""
        QT_MOC_LITERAL(22, 12),  // "disconnected"
        QT_MOC_LITERAL(35, 15),  // "connectionError"
        QT_MOC_LITERAL(51, 5),  // "error"
        QT_MOC_LITERAL(57, 15),  // "messageReceived"
        QT_MOC_LITERAL(73, 5),  // "topic"
        QT_MOC_LITERAL(79, 7),  // "message"
        QT_MOC_LITERAL(87, 18),  // "sensorDataReceived"
        QT_MOC_LITERAL(106, 4),  // "data"
        QT_MOC_LITERAL(111, 15),  // "commandReceived"
        QT_MOC_LITERAL(127, 7),  // "command"
        QT_MOC_LITERAL(135, 13),  // "statusChanged"
        QT_MOC_LITERAL(149, 6),  // "status"
        QT_MOC_LITERAL(156, 13),  // "alarmReceived"
        QT_MOC_LITERAL(170, 9),  // "alarmType"
        QT_MOC_LITERAL(180, 9),  // "alarmData"
        QT_MOC_LITERAL(190, 20),  // "gasLeakAlarmReceived"
        QT_MOC_LITERAL(211, 24),  // "temperatureAlarmReceived"
        QT_MOC_LITERAL(236, 21),  // "humidityAlarmReceived"
        QT_MOC_LITERAL(258, 14),  // "sendSensorData"
        QT_MOC_LITERAL(273, 11),  // "temperature"
        QT_MOC_LITERAL(285, 8),  // "humidity"
        QT_MOC_LITERAL(294, 5),  // "smoke"
        QT_MOC_LITERAL(300, 3),  // "gas"
        QT_MOC_LITERAL(304, 18),  // "sendControlCommand"
        QT_MOC_LITERAL(323, 6),  // "device"
        QT_MOC_LITERAL(330, 6),  // "action"
        QT_MOC_LITERAL(337, 11),  // "onConnected"
        QT_MOC_LITERAL(349, 14),  // "onDisconnected"
        QT_MOC_LITERAL(364, 14),  // "onStateChanged"
        QT_MOC_LITERAL(379, 24),  // "QMqttClient::ClientState"
        QT_MOC_LITERAL(404, 5),  // "state"
        QT_MOC_LITERAL(410, 14),  // "onErrorChanged"
        QT_MOC_LITERAL(425, 24),  // "QMqttClient::ClientError"
        QT_MOC_LITERAL(450, 17),  // "onMessageReceived"
        QT_MOC_LITERAL(468, 14)   // "QMqttTopicName"
    },
    "MqttClient",
    "connected",
    "",
    "disconnected",
    "connectionError",
    "error",
    "messageReceived",
    "topic",
    "message",
    "sensorDataReceived",
    "data",
    "commandReceived",
    "command",
    "statusChanged",
    "status",
    "alarmReceived",
    "alarmType",
    "alarmData",
    "gasLeakAlarmReceived",
    "temperatureAlarmReceived",
    "humidityAlarmReceived",
    "sendSensorData",
    "temperature",
    "humidity",
    "smoke",
    "gas",
    "sendControlCommand",
    "device",
    "action",
    "onConnected",
    "onDisconnected",
    "onStateChanged",
    "QMqttClient::ClientState",
    "state",
    "onErrorChanged",
    "QMqttClient::ClientError",
    "onMessageReceived",
    "QMqttTopicName"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSMqttClientENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      18,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      11,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  122,    2, 0x06,    1 /* Public */,
       3,    0,  123,    2, 0x06,    2 /* Public */,
       4,    1,  124,    2, 0x06,    3 /* Public */,
       6,    2,  127,    2, 0x06,    5 /* Public */,
       9,    1,  132,    2, 0x06,    8 /* Public */,
      11,    1,  135,    2, 0x06,   10 /* Public */,
      13,    1,  138,    2, 0x06,   12 /* Public */,
      15,    2,  141,    2, 0x06,   14 /* Public */,
      18,    1,  146,    2, 0x06,   17 /* Public */,
      19,    1,  149,    2, 0x06,   19 /* Public */,
      20,    1,  152,    2, 0x06,   21 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      21,    4,  155,    2, 0x0a,   23 /* Public */,
      26,    2,  164,    2, 0x0a,   28 /* Public */,
      29,    0,  169,    2, 0x08,   31 /* Private */,
      30,    0,  170,    2, 0x08,   32 /* Private */,
      31,    1,  171,    2, 0x08,   33 /* Private */,
      34,    1,  174,    2, 0x08,   35 /* Private */,
      36,    2,  177,    2, 0x08,   37 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    7,    8,
    QMetaType::Void, QMetaType::QJsonObject,   10,
    QMetaType::Void, QMetaType::QString,   12,
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void, QMetaType::QString, QMetaType::QJsonObject,   16,   17,
    QMetaType::Void, QMetaType::QJsonObject,   10,
    QMetaType::Void, QMetaType::QJsonObject,   10,
    QMetaType::Void, QMetaType::QJsonObject,   10,

 // slots: parameters
    QMetaType::Void, QMetaType::Double, QMetaType::Double, QMetaType::Double, QMetaType::Double,   22,   23,   24,   25,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   27,   28,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 32,   33,
    QMetaType::Void, 0x80000000 | 35,    5,
    QMetaType::Void, QMetaType::QByteArray, 0x80000000 | 37,    8,    7,

       0        // eod
};

Q_CONSTINIT const QMetaObject MqttClient::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSMqttClientENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSMqttClientENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSMqttClientENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<MqttClient, std::true_type>,
        // method 'connected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'disconnected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'connectionError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'messageReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'sensorDataReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'commandReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'statusChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'alarmReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'gasLeakAlarmReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'temperatureAlarmReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'humidityAlarmReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'sendSensorData'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'sendControlCommand'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onConnected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onDisconnected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QMqttClient::ClientState, std::false_type>,
        // method 'onErrorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QMqttClient::ClientError, std::false_type>,
        // method 'onMessageReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QByteArray &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QMqttTopicName &, std::false_type>
    >,
    nullptr
} };

void MqttClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MqttClient *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->connected(); break;
        case 1: _t->disconnected(); break;
        case 2: _t->connectionError((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->messageReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 4: _t->sensorDataReceived((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 5: _t->commandReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->statusChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->alarmReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[2]))); break;
        case 8: _t->gasLeakAlarmReceived((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 9: _t->temperatureAlarmReceived((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 10: _t->humidityAlarmReceived((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 11: _t->sendSensorData((*reinterpret_cast< std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[4]))); break;
        case 12: _t->sendControlCommand((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 13: _t->onConnected(); break;
        case 14: _t->onDisconnected(); break;
        case 15: _t->onStateChanged((*reinterpret_cast< std::add_pointer_t<QMqttClient::ClientState>>(_a[1]))); break;
        case 16: _t->onErrorChanged((*reinterpret_cast< std::add_pointer_t<QMqttClient::ClientError>>(_a[1]))); break;
        case 17: _t->onMessageReceived((*reinterpret_cast< std::add_pointer_t<QByteArray>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QMqttTopicName>>(_a[2]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 15:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QMqttClient::ClientState >(); break;
            }
            break;
        case 16:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QMqttClient::ClientError >(); break;
            }
            break;
        case 17:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QMqttTopicName >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (MqttClient::*)();
            if (_t _q_method = &MqttClient::connected; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)();
            if (_t _q_method = &MqttClient::disconnected; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QString & );
            if (_t _q_method = &MqttClient::connectionError; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QString & , const QString & );
            if (_t _q_method = &MqttClient::messageReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QJsonObject & );
            if (_t _q_method = &MqttClient::sensorDataReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QString & );
            if (_t _q_method = &MqttClient::commandReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QString & );
            if (_t _q_method = &MqttClient::statusChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QString & , const QJsonObject & );
            if (_t _q_method = &MqttClient::alarmReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QJsonObject & );
            if (_t _q_method = &MqttClient::gasLeakAlarmReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QJsonObject & );
            if (_t _q_method = &MqttClient::temperatureAlarmReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (MqttClient::*)(const QJsonObject & );
            if (_t _q_method = &MqttClient::humidityAlarmReceived; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 10;
                return;
            }
        }
    }
}

const QMetaObject *MqttClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MqttClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSMqttClientENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int MqttClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    }
    return _id;
}

// SIGNAL 0
void MqttClient::connected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void MqttClient::disconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void MqttClient::connectionError(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void MqttClient::messageReceived(const QString & _t1, const QString & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void MqttClient::sensorDataReceived(const QJsonObject & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void MqttClient::commandReceived(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void MqttClient::statusChanged(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void MqttClient::alarmReceived(const QString & _t1, const QJsonObject & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void MqttClient::gasLeakAlarmReceived(const QJsonObject & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void MqttClient::temperatureAlarmReceived(const QJsonObject & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void MqttClient::humidityAlarmReceived(const QJsonObject & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}
QT_WARNING_POP

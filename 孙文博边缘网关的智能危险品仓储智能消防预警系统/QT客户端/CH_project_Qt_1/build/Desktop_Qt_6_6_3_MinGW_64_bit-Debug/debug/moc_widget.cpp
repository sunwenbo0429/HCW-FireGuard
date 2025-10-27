/****************************************************************************
** Meta object code from reading C++ file 'widget.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.6.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../widget.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'widget.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSWidgetENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSWidgetENDCLASS = QtMocHelpers::stringData(
    "Widget",
    "on_pushButton_pic_clicked",
    "",
    "on_pushButton_data_clicked",
    "openPlotWindow",
    "on_pushButton_connect_clicked",
    "on_pushButton_disconnect_clicked",
    "on_pushButton_send_test_clicked",
    "on_pushButton_send_message_clicked",
    "onMqttConnected",
    "onMqttDisconnected",
    "onMqttError",
    "error",
    "onMqttStatusChanged",
    "status",
    "onMqttMessageReceived",
    "topic",
    "message",
    "onSensorDataReceived",
    "data",
    "onCommandReceived",
    "command",
    "onAlarmReceived",
    "alarmType",
    "alarmData",
    "onGasLeakAlarm",
    "onTemperatureAlarm",
    "onHumidityAlarm",
    "onSmokeAlarm",
    "checkAlarmTimeout"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSWidgetENDCLASS_t {
    uint offsetsAndSizes[60];
    char stringdata0[7];
    char stringdata1[26];
    char stringdata2[1];
    char stringdata3[27];
    char stringdata4[15];
    char stringdata5[30];
    char stringdata6[33];
    char stringdata7[32];
    char stringdata8[35];
    char stringdata9[16];
    char stringdata10[19];
    char stringdata11[12];
    char stringdata12[6];
    char stringdata13[20];
    char stringdata14[7];
    char stringdata15[22];
    char stringdata16[6];
    char stringdata17[8];
    char stringdata18[21];
    char stringdata19[5];
    char stringdata20[18];
    char stringdata21[8];
    char stringdata22[16];
    char stringdata23[10];
    char stringdata24[10];
    char stringdata25[15];
    char stringdata26[19];
    char stringdata27[16];
    char stringdata28[13];
    char stringdata29[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSWidgetENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSWidgetENDCLASS_t qt_meta_stringdata_CLASSWidgetENDCLASS = {
    {
        QT_MOC_LITERAL(0, 6),  // "Widget"
        QT_MOC_LITERAL(7, 25),  // "on_pushButton_pic_clicked"
        QT_MOC_LITERAL(33, 0),  // ""
        QT_MOC_LITERAL(34, 26),  // "on_pushButton_data_clicked"
        QT_MOC_LITERAL(61, 14),  // "openPlotWindow"
        QT_MOC_LITERAL(76, 29),  // "on_pushButton_connect_clicked"
        QT_MOC_LITERAL(106, 32),  // "on_pushButton_disconnect_clicked"
        QT_MOC_LITERAL(139, 31),  // "on_pushButton_send_test_clicked"
        QT_MOC_LITERAL(171, 34),  // "on_pushButton_send_message_cl..."
        QT_MOC_LITERAL(206, 15),  // "onMqttConnected"
        QT_MOC_LITERAL(222, 18),  // "onMqttDisconnected"
        QT_MOC_LITERAL(241, 11),  // "onMqttError"
        QT_MOC_LITERAL(253, 5),  // "error"
        QT_MOC_LITERAL(259, 19),  // "onMqttStatusChanged"
        QT_MOC_LITERAL(279, 6),  // "status"
        QT_MOC_LITERAL(286, 21),  // "onMqttMessageReceived"
        QT_MOC_LITERAL(308, 5),  // "topic"
        QT_MOC_LITERAL(314, 7),  // "message"
        QT_MOC_LITERAL(322, 20),  // "onSensorDataReceived"
        QT_MOC_LITERAL(343, 4),  // "data"
        QT_MOC_LITERAL(348, 17),  // "onCommandReceived"
        QT_MOC_LITERAL(366, 7),  // "command"
        QT_MOC_LITERAL(374, 15),  // "onAlarmReceived"
        QT_MOC_LITERAL(390, 9),  // "alarmType"
        QT_MOC_LITERAL(400, 9),  // "alarmData"
        QT_MOC_LITERAL(410, 14),  // "onGasLeakAlarm"
        QT_MOC_LITERAL(425, 18),  // "onTemperatureAlarm"
        QT_MOC_LITERAL(444, 15),  // "onHumidityAlarm"
        QT_MOC_LITERAL(460, 12),  // "onSmokeAlarm"
        QT_MOC_LITERAL(473, 17)   // "checkAlarmTimeout"
    },
    "Widget",
    "on_pushButton_pic_clicked",
    "",
    "on_pushButton_data_clicked",
    "openPlotWindow",
    "on_pushButton_connect_clicked",
    "on_pushButton_disconnect_clicked",
    "on_pushButton_send_test_clicked",
    "on_pushButton_send_message_clicked",
    "onMqttConnected",
    "onMqttDisconnected",
    "onMqttError",
    "error",
    "onMqttStatusChanged",
    "status",
    "onMqttMessageReceived",
    "topic",
    "message",
    "onSensorDataReceived",
    "data",
    "onCommandReceived",
    "command",
    "onAlarmReceived",
    "alarmType",
    "alarmData",
    "onGasLeakAlarm",
    "onTemperatureAlarm",
    "onHumidityAlarm",
    "onSmokeAlarm",
    "checkAlarmTimeout"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSWidgetENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      20,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  134,    2, 0x08,    1 /* Private */,
       3,    0,  135,    2, 0x08,    2 /* Private */,
       4,    0,  136,    2, 0x08,    3 /* Private */,
       5,    0,  137,    2, 0x08,    4 /* Private */,
       6,    0,  138,    2, 0x08,    5 /* Private */,
       7,    0,  139,    2, 0x08,    6 /* Private */,
       8,    0,  140,    2, 0x08,    7 /* Private */,
       9,    0,  141,    2, 0x08,    8 /* Private */,
      10,    0,  142,    2, 0x08,    9 /* Private */,
      11,    1,  143,    2, 0x08,   10 /* Private */,
      13,    1,  146,    2, 0x08,   12 /* Private */,
      15,    2,  149,    2, 0x08,   14 /* Private */,
      18,    1,  154,    2, 0x08,   17 /* Private */,
      20,    1,  157,    2, 0x08,   19 /* Private */,
      22,    2,  160,    2, 0x08,   21 /* Private */,
      25,    1,  165,    2, 0x08,   24 /* Private */,
      26,    1,  168,    2, 0x08,   26 /* Private */,
      27,    1,  171,    2, 0x08,   28 /* Private */,
      28,    1,  174,    2, 0x08,   30 /* Private */,
      29,    0,  177,    2, 0x08,   32 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   12,
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   16,   17,
    QMetaType::Void, QMetaType::QJsonObject,   19,
    QMetaType::Void, QMetaType::QString,   21,
    QMetaType::Void, QMetaType::QString, QMetaType::QJsonObject,   23,   24,
    QMetaType::Void, QMetaType::QJsonObject,   19,
    QMetaType::Void, QMetaType::QJsonObject,   19,
    QMetaType::Void, QMetaType::QJsonObject,   19,
    QMetaType::Void, QMetaType::QJsonObject,   19,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject Widget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSWidgetENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSWidgetENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSWidgetENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Widget, std::true_type>,
        // method 'on_pushButton_pic_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_data_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'openPlotWindow'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_connect_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_disconnect_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_send_test_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_send_message_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMqttConnected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMqttDisconnected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMqttError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onMqttStatusChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onMqttMessageReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onSensorDataReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'onCommandReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onAlarmReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'onGasLeakAlarm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'onTemperatureAlarm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'onHumidityAlarm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'onSmokeAlarm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QJsonObject &, std::false_type>,
        // method 'checkAlarmTimeout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void Widget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Widget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_pushButton_pic_clicked(); break;
        case 1: _t->on_pushButton_data_clicked(); break;
        case 2: _t->openPlotWindow(); break;
        case 3: _t->on_pushButton_connect_clicked(); break;
        case 4: _t->on_pushButton_disconnect_clicked(); break;
        case 5: _t->on_pushButton_send_test_clicked(); break;
        case 6: _t->on_pushButton_send_message_clicked(); break;
        case 7: _t->onMqttConnected(); break;
        case 8: _t->onMqttDisconnected(); break;
        case 9: _t->onMqttError((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 10: _t->onMqttStatusChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 11: _t->onMqttMessageReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 12: _t->onSensorDataReceived((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 13: _t->onCommandReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 14: _t->onAlarmReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[2]))); break;
        case 15: _t->onGasLeakAlarm((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 16: _t->onTemperatureAlarm((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 17: _t->onHumidityAlarm((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 18: _t->onSmokeAlarm((*reinterpret_cast< std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 19: _t->checkAlarmTimeout(); break;
        default: ;
        }
    }
}

const QMetaObject *Widget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Widget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSWidgetENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int Widget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 20)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 20;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 20)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 20;
    }
    return _id;
}
QT_WARNING_POP

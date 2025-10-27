/****************************************************************************
** Meta object code from reading C++ file 'plotwindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.6.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../plotwindow.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'plotwindow.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSPlotWindowENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSPlotWindowENDCLASS = QtMocHelpers::stringData(
    "PlotWindow",
    "startSimulation",
    "",
    "stopSimulation",
    "resetData",
    "onTimerTimeout",
    "onUpdateIntervalChanged",
    "interval",
    "onLineVisibilityChanged",
    "onLineColorChanged",
    "onLineWidthChanged",
    "onLineStyleChanged",
    "onOffsetChanged",
    "onAmplitudeChanged",
    "onFrequencyChanged"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSPlotWindowENDCLASS_t {
    uint offsetsAndSizes[30];
    char stringdata0[11];
    char stringdata1[16];
    char stringdata2[1];
    char stringdata3[15];
    char stringdata4[10];
    char stringdata5[15];
    char stringdata6[24];
    char stringdata7[9];
    char stringdata8[24];
    char stringdata9[19];
    char stringdata10[19];
    char stringdata11[19];
    char stringdata12[16];
    char stringdata13[19];
    char stringdata14[19];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSPlotWindowENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSPlotWindowENDCLASS_t qt_meta_stringdata_CLASSPlotWindowENDCLASS = {
    {
        QT_MOC_LITERAL(0, 10),  // "PlotWindow"
        QT_MOC_LITERAL(11, 15),  // "startSimulation"
        QT_MOC_LITERAL(27, 0),  // ""
        QT_MOC_LITERAL(28, 14),  // "stopSimulation"
        QT_MOC_LITERAL(43, 9),  // "resetData"
        QT_MOC_LITERAL(53, 14),  // "onTimerTimeout"
        QT_MOC_LITERAL(68, 23),  // "onUpdateIntervalChanged"
        QT_MOC_LITERAL(92, 8),  // "interval"
        QT_MOC_LITERAL(101, 23),  // "onLineVisibilityChanged"
        QT_MOC_LITERAL(125, 18),  // "onLineColorChanged"
        QT_MOC_LITERAL(144, 18),  // "onLineWidthChanged"
        QT_MOC_LITERAL(163, 18),  // "onLineStyleChanged"
        QT_MOC_LITERAL(182, 15),  // "onOffsetChanged"
        QT_MOC_LITERAL(198, 18),  // "onAmplitudeChanged"
        QT_MOC_LITERAL(217, 18)   // "onFrequencyChanged"
    },
    "PlotWindow",
    "startSimulation",
    "",
    "stopSimulation",
    "resetData",
    "onTimerTimeout",
    "onUpdateIntervalChanged",
    "interval",
    "onLineVisibilityChanged",
    "onLineColorChanged",
    "onLineWidthChanged",
    "onLineStyleChanged",
    "onOffsetChanged",
    "onAmplitudeChanged",
    "onFrequencyChanged"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSPlotWindowENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   86,    2, 0x0a,    1 /* Public */,
       3,    0,   87,    2, 0x0a,    2 /* Public */,
       4,    0,   88,    2, 0x0a,    3 /* Public */,
       5,    0,   89,    2, 0x0a,    4 /* Public */,
       6,    1,   90,    2, 0x0a,    5 /* Public */,
       8,    0,   93,    2, 0x0a,    7 /* Public */,
       9,    0,   94,    2, 0x0a,    8 /* Public */,
      10,    0,   95,    2, 0x0a,    9 /* Public */,
      11,    0,   96,    2, 0x0a,   10 /* Public */,
      12,    0,   97,    2, 0x0a,   11 /* Public */,
      13,    0,   98,    2, 0x0a,   12 /* Public */,
      14,    0,   99,    2, 0x0a,   13 /* Public */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject PlotWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSPlotWindowENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSPlotWindowENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSPlotWindowENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<PlotWindow, std::true_type>,
        // method 'startSimulation'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'stopSimulation'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'resetData'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onTimerTimeout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onUpdateIntervalChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onLineVisibilityChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLineColorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLineWidthChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLineStyleChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onOffsetChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAmplitudeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFrequencyChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void PlotWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PlotWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->startSimulation(); break;
        case 1: _t->stopSimulation(); break;
        case 2: _t->resetData(); break;
        case 3: _t->onTimerTimeout(); break;
        case 4: _t->onUpdateIntervalChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->onLineVisibilityChanged(); break;
        case 6: _t->onLineColorChanged(); break;
        case 7: _t->onLineWidthChanged(); break;
        case 8: _t->onLineStyleChanged(); break;
        case 9: _t->onOffsetChanged(); break;
        case 10: _t->onAmplitudeChanged(); break;
        case 11: _t->onFrequencyChanged(); break;
        default: ;
        }
    }
}

const QMetaObject *PlotWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PlotWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSPlotWindowENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int PlotWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 12;
    }
    return _id;
}
QT_WARNING_POP

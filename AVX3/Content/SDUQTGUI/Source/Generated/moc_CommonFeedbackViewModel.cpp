/****************************************************************************
** Meta object code from reading C++ file 'CommonFeedbackViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../CommonFeedbackViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CommonFeedbackViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__CommonFeedbackViewModel_t {
    QByteArrayData data[18];
    char stringdata0[329];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__CommonFeedbackViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__CommonFeedbackViewModel_t qt_meta_stringdata_AVX3__CommonFeedbackViewModel = {
    {
QT_MOC_LITERAL(0, 0, 29), // "AVX3::CommonFeedbackViewModel"
QT_MOC_LITERAL(1, 30, 17), // "pLineCountChanged"
QT_MOC_LITERAL(2, 48, 0), // ""
QT_MOC_LITERAL(3, 49, 14), // "showRPMChanged"
QT_MOC_LITERAL(4, 64, 21), // "shaftSpeedRPMsChanged"
QT_MOC_LITERAL(5, 86, 37), // "zeroThrustElectricStopIsActiv..."
QT_MOC_LITERAL(6, 124, 21), // "pLinePowerModeChanged"
QT_MOC_LITERAL(7, 146, 20), // "showPowerModeChanged"
QT_MOC_LITERAL(8, 167, 25), // "powerLimitIsActiveChanged"
QT_MOC_LITERAL(9, 193, 10), // "pLineCount"
QT_MOC_LITERAL(10, 204, 7), // "showRPM"
QT_MOC_LITERAL(11, 212, 13), // "showPowerMode"
QT_MOC_LITERAL(12, 226, 14), // "shaftSpeedRPMs"
QT_MOC_LITERAL(13, 241, 10), // "QList<int>"
QT_MOC_LITERAL(14, 252, 30), // "zeroThrustElectricStopIsActive"
QT_MOC_LITERAL(15, 283, 11), // "QList<bool>"
QT_MOC_LITERAL(16, 295, 14), // "pLinePowerMode"
QT_MOC_LITERAL(17, 310, 18) // "powerLimitIsActive"

    },
    "AVX3::CommonFeedbackViewModel\0"
    "pLineCountChanged\0\0showRPMChanged\0"
    "shaftSpeedRPMsChanged\0"
    "zeroThrustElectricStopIsActiveChanged\0"
    "pLinePowerModeChanged\0showPowerModeChanged\0"
    "powerLimitIsActiveChanged\0pLineCount\0"
    "showRPM\0showPowerMode\0shaftSpeedRPMs\0"
    "QList<int>\0zeroThrustElectricStopIsActive\0"
    "QList<bool>\0pLinePowerMode\0"
    "powerLimitIsActive"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__CommonFeedbackViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       7,   56, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   49,    2, 0x06 /* Public */,
       3,    0,   50,    2, 0x06 /* Public */,
       4,    0,   51,    2, 0x06 /* Public */,
       5,    0,   52,    2, 0x06 /* Public */,
       6,    0,   53,    2, 0x06 /* Public */,
       7,    0,   54,    2, 0x06 /* Public */,
       8,    0,   55,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       9, QMetaType::Int, 0x00495001,
      10, QMetaType::Bool, 0x00495001,
      11, QMetaType::Bool, 0x00495001,
      12, 0x80000000 | 13, 0x00495009,
      14, 0x80000000 | 15, 0x00495009,
      16, 0x80000000 | 13, 0x00495009,
      17, 0x80000000 | 15, 0x00495009,

 // properties: notify_signal_id
       0,
       1,
       5,
       2,
       3,
       4,
       6,

       0        // eod
};

void AVX3::CommonFeedbackViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CommonFeedbackViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->pLineCountChanged(); break;
        case 1: _t->showRPMChanged(); break;
        case 2: _t->shaftSpeedRPMsChanged(); break;
        case 3: _t->zeroThrustElectricStopIsActiveChanged(); break;
        case 4: _t->pLinePowerModeChanged(); break;
        case 5: _t->showPowerModeChanged(); break;
        case 6: _t->powerLimitIsActiveChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CommonFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CommonFeedbackViewModel::pLineCountChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (CommonFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CommonFeedbackViewModel::showRPMChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (CommonFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CommonFeedbackViewModel::shaftSpeedRPMsChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (CommonFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CommonFeedbackViewModel::zeroThrustElectricStopIsActiveChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (CommonFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CommonFeedbackViewModel::pLinePowerModeChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (CommonFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CommonFeedbackViewModel::showPowerModeChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (CommonFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CommonFeedbackViewModel::powerLimitIsActiveChanged)) {
                *result = 6;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 6:
        case 4:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<bool> >(); break;
        case 5:
        case 3:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<int> >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<CommonFeedbackViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< int*>(_v) = _t->pLineCount(); break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->showRPM(); break;
        case 2: *reinterpret_cast< bool*>(_v) = _t->showPowerMode(); break;
        case 3: *reinterpret_cast< QList<int>*>(_v) = _t->shaftSpeedRPMs(); break;
        case 4: *reinterpret_cast< QList<bool>*>(_v) = _t->zeroThrustElectricStopIsActive(); break;
        case 5: *reinterpret_cast< QList<int>*>(_v) = _t->pLinePowerMode(); break;
        case 6: *reinterpret_cast< QList<bool>*>(_v) = _t->powerLimitIsActive(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject AVX3::CommonFeedbackViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__CommonFeedbackViewModel.data,
    qt_meta_data_AVX3__CommonFeedbackViewModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *AVX3::CommonFeedbackViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::CommonFeedbackViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__CommonFeedbackViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::CommonFeedbackViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 7;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void AVX3::CommonFeedbackViewModel::pLineCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::CommonFeedbackViewModel::showRPMChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::CommonFeedbackViewModel::shaftSpeedRPMsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::CommonFeedbackViewModel::zeroThrustElectricStopIsActiveChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::CommonFeedbackViewModel::pLinePowerModeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::CommonFeedbackViewModel::showPowerModeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::CommonFeedbackViewModel::powerLimitIsActiveChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

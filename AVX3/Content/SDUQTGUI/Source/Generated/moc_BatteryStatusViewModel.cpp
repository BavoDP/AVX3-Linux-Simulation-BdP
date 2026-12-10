/****************************************************************************
** Meta object code from reading C++ file 'BatteryStatusViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../BatteryStatusViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'BatteryStatusViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__BatteryStatusViewModel_t {
    QByteArrayData data[24];
    char stringdata0[458];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__BatteryStatusViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__BatteryStatusViewModel_t qt_meta_stringdata_AVX3__BatteryStatusViewModel = {
    {
QT_MOC_LITERAL(0, 0, 28), // "AVX3::BatteryStatusViewModel"
QT_MOC_LITERAL(1, 29, 15), // "isFittedChanged"
QT_MOC_LITERAL(2, 45, 0), // ""
QT_MOC_LITERAL(3, 46, 18), // "chargeLevelChanged"
QT_MOC_LITERAL(4, 65, 23), // "chargePercentageChanged"
QT_MOC_LITERAL(5, 89, 21), // "dischargePowerChanged"
QT_MOC_LITERAL(6, 111, 20), // "batteryStatusChanged"
QT_MOC_LITERAL(7, 132, 24), // "powerSupplyStatusChanged"
QT_MOC_LITERAL(8, 157, 25), // "shoreChargingStateChanged"
QT_MOC_LITERAL(9, 183, 15), // "hasFaultChanged"
QT_MOC_LITERAL(10, 199, 17), // "timeToFullChanged"
QT_MOC_LITERAL(11, 217, 8), // "isFitted"
QT_MOC_LITERAL(12, 226, 11), // "chargeLevel"
QT_MOC_LITERAL(13, 238, 26), // "SDUGUITypes::BatteryCharge"
QT_MOC_LITERAL(14, 265, 16), // "chargePercentage"
QT_MOC_LITERAL(15, 282, 14), // "dischargePower"
QT_MOC_LITERAL(16, 297, 13), // "batteryStatus"
QT_MOC_LITERAL(17, 311, 26), // "SDUGUITypes::BatteryStatus"
QT_MOC_LITERAL(18, 338, 17), // "powerSupplyStatus"
QT_MOC_LITERAL(19, 356, 30), // "SDUGUITypes::PowerSupplyStatus"
QT_MOC_LITERAL(20, 387, 18), // "shoreChargingState"
QT_MOC_LITERAL(21, 406, 31), // "SDUGUITypes::ShoreChargingState"
QT_MOC_LITERAL(22, 438, 8), // "hasFault"
QT_MOC_LITERAL(23, 447, 10) // "timeToFull"

    },
    "AVX3::BatteryStatusViewModel\0"
    "isFittedChanged\0\0chargeLevelChanged\0"
    "chargePercentageChanged\0dischargePowerChanged\0"
    "batteryStatusChanged\0powerSupplyStatusChanged\0"
    "shoreChargingStateChanged\0hasFaultChanged\0"
    "timeToFullChanged\0isFitted\0chargeLevel\0"
    "SDUGUITypes::BatteryCharge\0chargePercentage\0"
    "dischargePower\0batteryStatus\0"
    "SDUGUITypes::BatteryStatus\0powerSupplyStatus\0"
    "SDUGUITypes::PowerSupplyStatus\0"
    "shoreChargingState\0SDUGUITypes::ShoreChargingState\0"
    "hasFault\0timeToFull"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__BatteryStatusViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       9,   68, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       9,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   59,    2, 0x06 /* Public */,
       3,    0,   60,    2, 0x06 /* Public */,
       4,    0,   61,    2, 0x06 /* Public */,
       5,    0,   62,    2, 0x06 /* Public */,
       6,    0,   63,    2, 0x06 /* Public */,
       7,    0,   64,    2, 0x06 /* Public */,
       8,    0,   65,    2, 0x06 /* Public */,
       9,    0,   66,    2, 0x06 /* Public */,
      10,    0,   67,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
      11, QMetaType::Bool, 0x00495001,
      12, 0x80000000 | 13, 0x00495009,
      14, QMetaType::Int, 0x00495001,
      15, QMetaType::Int, 0x00495001,
      16, 0x80000000 | 17, 0x00495009,
      18, 0x80000000 | 19, 0x00495009,
      20, 0x80000000 | 21, 0x00495009,
      22, QMetaType::Bool, 0x00495001,
      23, QMetaType::QString, 0x00495001,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,
       5,
       6,
       7,
       8,

       0        // eod
};

void AVX3::BatteryStatusViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<BatteryStatusViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->isFittedChanged(); break;
        case 1: _t->chargeLevelChanged(); break;
        case 2: _t->chargePercentageChanged(); break;
        case 3: _t->dischargePowerChanged(); break;
        case 4: _t->batteryStatusChanged(); break;
        case 5: _t->powerSupplyStatusChanged(); break;
        case 6: _t->shoreChargingStateChanged(); break;
        case 7: _t->hasFaultChanged(); break;
        case 8: _t->timeToFullChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::isFittedChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::chargeLevelChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::chargePercentageChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::dischargePowerChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::batteryStatusChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::powerSupplyStatusChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::shoreChargingStateChanged)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::hasFaultChanged)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (BatteryStatusViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BatteryStatusViewModel::timeToFullChanged)) {
                *result = 8;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<BatteryStatusViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< bool*>(_v) = _t->isFitted(); break;
        case 1: *reinterpret_cast< SDUGUITypes::BatteryCharge*>(_v) = _t->chargeLevel(); break;
        case 2: *reinterpret_cast< int*>(_v) = _t->chargePercentage(); break;
        case 3: *reinterpret_cast< int*>(_v) = _t->dischargePower(); break;
        case 4: *reinterpret_cast< SDUGUITypes::BatteryStatus*>(_v) = _t->batteryStatus(); break;
        case 5: *reinterpret_cast< SDUGUITypes::PowerSupplyStatus*>(_v) = _t->powerSupplyStatus(); break;
        case 6: *reinterpret_cast< SDUGUITypes::ShoreChargingState*>(_v) = _t->shoreChargingState(); break;
        case 7: *reinterpret_cast< bool*>(_v) = _t->hasFault(); break;
        case 8: *reinterpret_cast< QString*>(_v) = _t->timeToFull(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__BatteryStatusViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::BatteryStatusViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__BatteryStatusViewModel.data,
    qt_meta_data_AVX3__BatteryStatusViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__BatteryStatusViewModel,
    nullptr
} };


const QMetaObject *AVX3::BatteryStatusViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::BatteryStatusViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__BatteryStatusViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::BatteryStatusViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 9;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 9;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void AVX3::BatteryStatusViewModel::isFittedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::BatteryStatusViewModel::chargeLevelChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::BatteryStatusViewModel::chargePercentageChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::BatteryStatusViewModel::dischargePowerChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::BatteryStatusViewModel::batteryStatusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::BatteryStatusViewModel::powerSupplyStatusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::BatteryStatusViewModel::shoreChargingStateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void AVX3::BatteryStatusViewModel::hasFaultChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void AVX3::BatteryStatusViewModel::timeToFullChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

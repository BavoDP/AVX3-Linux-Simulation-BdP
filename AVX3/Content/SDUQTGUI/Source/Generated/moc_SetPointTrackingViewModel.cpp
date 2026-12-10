/****************************************************************************
** Meta object code from reading C++ file 'SetPointTrackingViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../SetPointTrackingViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'SetPointTrackingViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__SetPointTrackingViewModel_t {
    QByteArrayData data[20];
    char stringdata0[263];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__SetPointTrackingViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__SetPointTrackingViewModel_t qt_meta_stringdata_AVX3__SetPointTrackingViewModel = {
    {
QT_MOC_LITERAL(0, 0, 31), // "AVX3::SetPointTrackingViewModel"
QT_MOC_LITERAL(1, 32, 15), // "gpsStateChanged"
QT_MOC_LITERAL(2, 48, 0), // ""
QT_MOC_LITERAL(3, 49, 11), // "modeChanged"
QT_MOC_LITERAL(4, 61, 12), // "angleChanged"
QT_MOC_LITERAL(5, 74, 12), // "surgeChanged"
QT_MOC_LITERAL(6, 87, 11), // "swayChanged"
QT_MOC_LITERAL(7, 99, 11), // "gainChanged"
QT_MOC_LITERAL(8, 111, 16), // "seaRadiusChanged"
QT_MOC_LITERAL(9, 128, 19), // "invertVesselChanged"
QT_MOC_LITERAL(10, 148, 8), // "gpsState"
QT_MOC_LITERAL(11, 157, 21), // "SDUGUITypes::GPSState"
QT_MOC_LITERAL(12, 179, 4), // "mode"
QT_MOC_LITERAL(13, 184, 33), // "SDUGUITypes::ControlModeAndAc..."
QT_MOC_LITERAL(14, 218, 5), // "angle"
QT_MOC_LITERAL(15, 224, 5), // "surge"
QT_MOC_LITERAL(16, 230, 4), // "sway"
QT_MOC_LITERAL(17, 235, 4), // "gain"
QT_MOC_LITERAL(18, 240, 12), // "invertVessel"
QT_MOC_LITERAL(19, 253, 9) // "seaRadius"

    },
    "AVX3::SetPointTrackingViewModel\0"
    "gpsStateChanged\0\0modeChanged\0angleChanged\0"
    "surgeChanged\0swayChanged\0gainChanged\0"
    "seaRadiusChanged\0invertVesselChanged\0"
    "gpsState\0SDUGUITypes::GPSState\0mode\0"
    "SDUGUITypes::ControlModeAndAction\0"
    "angle\0surge\0sway\0gain\0invertVessel\0"
    "seaRadius"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__SetPointTrackingViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       8,   62, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       8,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x06 /* Public */,
       3,    0,   55,    2, 0x06 /* Public */,
       4,    0,   56,    2, 0x06 /* Public */,
       5,    0,   57,    2, 0x06 /* Public */,
       6,    0,   58,    2, 0x06 /* Public */,
       7,    0,   59,    2, 0x06 /* Public */,
       8,    0,   60,    2, 0x06 /* Public */,
       9,    0,   61,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
      10, 0x80000000 | 11, 0x00495009,
      12, 0x80000000 | 13, 0x00495009,
      14, QMetaType::Float, 0x00495001,
      15, QMetaType::Float, 0x00495001,
      16, QMetaType::Float, 0x00495001,
      17, QMetaType::Int, 0x00495001,
      18, QMetaType::Int, 0x00495001,
      19, QMetaType::Float, 0x00495001,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,
       5,
       7,
       6,

       0        // eod
};

void AVX3::SetPointTrackingViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<SetPointTrackingViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->gpsStateChanged(); break;
        case 1: _t->modeChanged(); break;
        case 2: _t->angleChanged(); break;
        case 3: _t->surgeChanged(); break;
        case 4: _t->swayChanged(); break;
        case 5: _t->gainChanged(); break;
        case 6: _t->seaRadiusChanged(); break;
        case 7: _t->invertVesselChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::gpsStateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::modeChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::angleChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::surgeChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::swayChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::gainChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::seaRadiusChanged)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (SetPointTrackingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SetPointTrackingViewModel::invertVesselChanged)) {
                *result = 7;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<SetPointTrackingViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< SDUGUITypes::GPSState*>(_v) = _t->gpsState(); break;
        case 1: *reinterpret_cast< SDUGUITypes::ControlModeAndAction*>(_v) = _t->mode(); break;
        case 2: *reinterpret_cast< float*>(_v) = _t->angle(); break;
        case 3: *reinterpret_cast< float*>(_v) = _t->surge(); break;
        case 4: *reinterpret_cast< float*>(_v) = _t->sway(); break;
        case 5: *reinterpret_cast< int*>(_v) = _t->gain(); break;
        case 6: *reinterpret_cast< int*>(_v) = _t->invertVessel(); break;
        case 7: *reinterpret_cast< float*>(_v) = _t->seaRadius(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__SetPointTrackingViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::SetPointTrackingViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__SetPointTrackingViewModel.data,
    qt_meta_data_AVX3__SetPointTrackingViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__SetPointTrackingViewModel,
    nullptr
} };


const QMetaObject *AVX3::SetPointTrackingViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::SetPointTrackingViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__SetPointTrackingViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::SetPointTrackingViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 8;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void AVX3::SetPointTrackingViewModel::gpsStateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::SetPointTrackingViewModel::modeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::SetPointTrackingViewModel::angleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::SetPointTrackingViewModel::surgeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::SetPointTrackingViewModel::swayChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::SetPointTrackingViewModel::gainChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::SetPointTrackingViewModel::seaRadiusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void AVX3::SetPointTrackingViewModel::invertVesselChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

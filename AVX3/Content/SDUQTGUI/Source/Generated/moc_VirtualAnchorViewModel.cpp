/****************************************************************************
** Meta object code from reading C++ file 'VirtualAnchorViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../VirtualAnchorViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'VirtualAnchorViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__VirtualAnchorViewModel_t {
    QByteArrayData data[16];
    char stringdata0[222];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__VirtualAnchorViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__VirtualAnchorViewModel_t qt_meta_stringdata_AVX3__VirtualAnchorViewModel = {
    {
QT_MOC_LITERAL(0, 0, 28), // "AVX3::VirtualAnchorViewModel"
QT_MOC_LITERAL(1, 29, 15), // "gpsStateChanged"
QT_MOC_LITERAL(2, 45, 0), // ""
QT_MOC_LITERAL(3, 46, 11), // "modeChanged"
QT_MOC_LITERAL(4, 58, 12), // "angleChanged"
QT_MOC_LITERAL(5, 71, 15), // "distanceChanged"
QT_MOC_LITERAL(6, 87, 11), // "gainChanged"
QT_MOC_LITERAL(7, 99, 19), // "invertVesselChanged"
QT_MOC_LITERAL(8, 119, 8), // "gpsState"
QT_MOC_LITERAL(9, 128, 21), // "SDUGUITypes::GPSState"
QT_MOC_LITERAL(10, 150, 4), // "mode"
QT_MOC_LITERAL(11, 155, 33), // "SDUGUITypes::ControlModeAndAc..."
QT_MOC_LITERAL(12, 189, 5), // "angle"
QT_MOC_LITERAL(13, 195, 8), // "distance"
QT_MOC_LITERAL(14, 204, 4), // "gain"
QT_MOC_LITERAL(15, 209, 12) // "invertVessel"

    },
    "AVX3::VirtualAnchorViewModel\0"
    "gpsStateChanged\0\0modeChanged\0angleChanged\0"
    "distanceChanged\0gainChanged\0"
    "invertVesselChanged\0gpsState\0"
    "SDUGUITypes::GPSState\0mode\0"
    "SDUGUITypes::ControlModeAndAction\0"
    "angle\0distance\0gain\0invertVessel"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__VirtualAnchorViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       6,   50, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   44,    2, 0x06 /* Public */,
       3,    0,   45,    2, 0x06 /* Public */,
       4,    0,   46,    2, 0x06 /* Public */,
       5,    0,   47,    2, 0x06 /* Public */,
       6,    0,   48,    2, 0x06 /* Public */,
       7,    0,   49,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       8, 0x80000000 | 9, 0x00495009,
      10, 0x80000000 | 11, 0x00495009,
      12, QMetaType::Float, 0x00495001,
      13, QMetaType::Float, 0x00495001,
      14, QMetaType::Int, 0x00495001,
      15, QMetaType::Int, 0x00495001,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,
       5,

       0        // eod
};

void AVX3::VirtualAnchorViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<VirtualAnchorViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->gpsStateChanged(); break;
        case 1: _t->modeChanged(); break;
        case 2: _t->angleChanged(); break;
        case 3: _t->distanceChanged(); break;
        case 4: _t->gainChanged(); break;
        case 5: _t->invertVesselChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (VirtualAnchorViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&VirtualAnchorViewModel::gpsStateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (VirtualAnchorViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&VirtualAnchorViewModel::modeChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (VirtualAnchorViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&VirtualAnchorViewModel::angleChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (VirtualAnchorViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&VirtualAnchorViewModel::distanceChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (VirtualAnchorViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&VirtualAnchorViewModel::gainChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (VirtualAnchorViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&VirtualAnchorViewModel::invertVesselChanged)) {
                *result = 5;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<VirtualAnchorViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< SDUGUITypes::GPSState*>(_v) = _t->gpsState(); break;
        case 1: *reinterpret_cast< SDUGUITypes::ControlModeAndAction*>(_v) = _t->mode(); break;
        case 2: *reinterpret_cast< float*>(_v) = _t->angle(); break;
        case 3: *reinterpret_cast< float*>(_v) = _t->distance(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->gain(); break;
        case 5: *reinterpret_cast< int*>(_v) = _t->invertVessel(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__VirtualAnchorViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::VirtualAnchorViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__VirtualAnchorViewModel.data,
    qt_meta_data_AVX3__VirtualAnchorViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__VirtualAnchorViewModel,
    nullptr
} };


const QMetaObject *AVX3::VirtualAnchorViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::VirtualAnchorViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__VirtualAnchorViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::VirtualAnchorViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 6;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void AVX3::VirtualAnchorViewModel::gpsStateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::VirtualAnchorViewModel::modeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::VirtualAnchorViewModel::angleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::VirtualAnchorViewModel::distanceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::VirtualAnchorViewModel::gainChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::VirtualAnchorViewModel::invertVesselChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

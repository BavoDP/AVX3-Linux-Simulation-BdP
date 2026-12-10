/****************************************************************************
** Meta object code from reading C++ file 'ThreeAxisFeedbackViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../ThreeAxisFeedbackViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ThreeAxisFeedbackViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__ThreeAxisFeedbackViewModel_t {
    QByteArrayData data[18];
    char stringdata0[243];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__ThreeAxisFeedbackViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__ThreeAxisFeedbackViewModel_t qt_meta_stringdata_AVX3__ThreeAxisFeedbackViewModel = {
    {
QT_MOC_LITERAL(0, 0, 32), // "AVX3::ThreeAxisFeedbackViewModel"
QT_MOC_LITERAL(1, 33, 15), // "gpsStateChanged"
QT_MOC_LITERAL(2, 49, 0), // ""
QT_MOC_LITERAL(3, 50, 11), // "modeChanged"
QT_MOC_LITERAL(4, 62, 10), // "yawChanged"
QT_MOC_LITERAL(5, 73, 16), // "magnitudeChanged"
QT_MOC_LITERAL(6, 90, 12), // "angleChanged"
QT_MOC_LITERAL(7, 103, 11), // "gainChanged"
QT_MOC_LITERAL(8, 115, 19), // "invertVesselChanged"
QT_MOC_LITERAL(9, 135, 8), // "gpsState"
QT_MOC_LITERAL(10, 144, 21), // "SDUGUITypes::GPSState"
QT_MOC_LITERAL(11, 166, 4), // "mode"
QT_MOC_LITERAL(12, 171, 33), // "SDUGUITypes::ControlModeAndAc..."
QT_MOC_LITERAL(13, 205, 3), // "yaw"
QT_MOC_LITERAL(14, 209, 9), // "magnitude"
QT_MOC_LITERAL(15, 219, 5), // "angle"
QT_MOC_LITERAL(16, 225, 4), // "gain"
QT_MOC_LITERAL(17, 230, 12) // "invertVessel"

    },
    "AVX3::ThreeAxisFeedbackViewModel\0"
    "gpsStateChanged\0\0modeChanged\0yawChanged\0"
    "magnitudeChanged\0angleChanged\0gainChanged\0"
    "invertVesselChanged\0gpsState\0"
    "SDUGUITypes::GPSState\0mode\0"
    "SDUGUITypes::ControlModeAndAction\0yaw\0"
    "magnitude\0angle\0gain\0invertVessel"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__ThreeAxisFeedbackViewModel[] = {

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
       9, 0x80000000 | 10, 0x00495009,
      11, 0x80000000 | 12, 0x00495009,
      13, QMetaType::Int, 0x00495001,
      14, QMetaType::Int, 0x00495001,
      15, QMetaType::Int, 0x00495001,
      16, QMetaType::Int, 0x00495001,
      17, QMetaType::Int, 0x00495001,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,
       5,
       6,

       0        // eod
};

void AVX3::ThreeAxisFeedbackViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ThreeAxisFeedbackViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->gpsStateChanged(); break;
        case 1: _t->modeChanged(); break;
        case 2: _t->yawChanged(); break;
        case 3: _t->magnitudeChanged(); break;
        case 4: _t->angleChanged(); break;
        case 5: _t->gainChanged(); break;
        case 6: _t->invertVesselChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ThreeAxisFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeAxisFeedbackViewModel::gpsStateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ThreeAxisFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeAxisFeedbackViewModel::modeChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ThreeAxisFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeAxisFeedbackViewModel::yawChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ThreeAxisFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeAxisFeedbackViewModel::magnitudeChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (ThreeAxisFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeAxisFeedbackViewModel::angleChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (ThreeAxisFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeAxisFeedbackViewModel::gainChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (ThreeAxisFeedbackViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ThreeAxisFeedbackViewModel::invertVesselChanged)) {
                *result = 6;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<ThreeAxisFeedbackViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< SDUGUITypes::GPSState*>(_v) = _t->gpsState(); break;
        case 1: *reinterpret_cast< SDUGUITypes::ControlModeAndAction*>(_v) = _t->mode(); break;
        case 2: *reinterpret_cast< int*>(_v) = _t->yaw(); break;
        case 3: *reinterpret_cast< int*>(_v) = _t->magnitude(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->angle(); break;
        case 5: *reinterpret_cast< int*>(_v) = _t->gain(); break;
        case 6: *reinterpret_cast< int*>(_v) = _t->invertVessel(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__ThreeAxisFeedbackViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::ThreeAxisFeedbackViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__ThreeAxisFeedbackViewModel.data,
    qt_meta_data_AVX3__ThreeAxisFeedbackViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__ThreeAxisFeedbackViewModel,
    nullptr
} };


const QMetaObject *AVX3::ThreeAxisFeedbackViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::ThreeAxisFeedbackViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__ThreeAxisFeedbackViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::ThreeAxisFeedbackViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void AVX3::ThreeAxisFeedbackViewModel::gpsStateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::ThreeAxisFeedbackViewModel::modeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::ThreeAxisFeedbackViewModel::yawChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::ThreeAxisFeedbackViewModel::magnitudeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::ThreeAxisFeedbackViewModel::angleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::ThreeAxisFeedbackViewModel::gainChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::ThreeAxisFeedbackViewModel::invertVesselChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

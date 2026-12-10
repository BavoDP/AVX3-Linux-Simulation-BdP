/****************************************************************************
** Meta object code from reading C++ file 'StandardControlSetViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../StandardControlSetViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'StandardControlSetViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__StandardControlSetViewModel_t {
    QByteArrayData data[22];
    char stringdata0[349];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__StandardControlSetViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__StandardControlSetViewModel_t qt_meta_stringdata_AVX3__StandardControlSetViewModel = {
    {
QT_MOC_LITERAL(0, 0, 33), // "AVX3::StandardControlSetViewM..."
QT_MOC_LITERAL(1, 34, 15), // "steeringChanged"
QT_MOC_LITERAL(2, 50, 0), // ""
QT_MOC_LITERAL(3, 51, 15), // "reverse0Changed"
QT_MOC_LITERAL(4, 67, 15), // "reverse1Changed"
QT_MOC_LITERAL(5, 83, 16), // "throttle0Changed"
QT_MOC_LITERAL(6, 100, 16), // "throttle1Changed"
QT_MOC_LITERAL(7, 117, 16), // "leverTypeChanged"
QT_MOC_LITERAL(8, 134, 23), // "leverOrientationChanged"
QT_MOC_LITERAL(9, 158, 16), // "combined0Changed"
QT_MOC_LITERAL(10, 175, 16), // "combined1Changed"
QT_MOC_LITERAL(11, 192, 8), // "steering"
QT_MOC_LITERAL(12, 201, 8), // "reverse0"
QT_MOC_LITERAL(13, 210, 8), // "reverse1"
QT_MOC_LITERAL(14, 219, 9), // "throttle0"
QT_MOC_LITERAL(15, 229, 9), // "throttle1"
QT_MOC_LITERAL(16, 239, 9), // "leverType"
QT_MOC_LITERAL(17, 249, 22), // "SDUGUITypes::LeverType"
QT_MOC_LITERAL(18, 272, 21), // "mixedLeverOrientation"
QT_MOC_LITERAL(19, 294, 34), // "SDUGUITypes::MixedLeverOrient..."
QT_MOC_LITERAL(20, 329, 9), // "combined0"
QT_MOC_LITERAL(21, 339, 9) // "combined1"

    },
    "AVX3::StandardControlSetViewModel\0"
    "steeringChanged\0\0reverse0Changed\0"
    "reverse1Changed\0throttle0Changed\0"
    "throttle1Changed\0leverTypeChanged\0"
    "leverOrientationChanged\0combined0Changed\0"
    "combined1Changed\0steering\0reverse0\0"
    "reverse1\0throttle0\0throttle1\0leverType\0"
    "SDUGUITypes::LeverType\0mixedLeverOrientation\0"
    "SDUGUITypes::MixedLeverOrientation\0"
    "combined0\0combined1"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__StandardControlSetViewModel[] = {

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
      11, QMetaType::Int, 0x00495001,
      12, QMetaType::Int, 0x00495001,
      13, QMetaType::Int, 0x00495001,
      14, QMetaType::Int, 0x00495001,
      15, QMetaType::Int, 0x00495001,
      16, 0x80000000 | 17, 0x00495009,
      18, 0x80000000 | 19, 0x00495009,
      20, QMetaType::Int, 0x00495001,
      21, QMetaType::Int, 0x00495001,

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

void AVX3::StandardControlSetViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<StandardControlSetViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->steeringChanged(); break;
        case 1: _t->reverse0Changed(); break;
        case 2: _t->reverse1Changed(); break;
        case 3: _t->throttle0Changed(); break;
        case 4: _t->throttle1Changed(); break;
        case 5: _t->leverTypeChanged(); break;
        case 6: _t->leverOrientationChanged(); break;
        case 7: _t->combined0Changed(); break;
        case 8: _t->combined1Changed(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::steeringChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::reverse0Changed)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::reverse1Changed)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::throttle0Changed)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::throttle1Changed)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::leverTypeChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::leverOrientationChanged)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::combined0Changed)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (StandardControlSetViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetViewModel::combined1Changed)) {
                *result = 8;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<StandardControlSetViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< int*>(_v) = _t->steering(); break;
        case 1: *reinterpret_cast< int*>(_v) = _t->reverse0(); break;
        case 2: *reinterpret_cast< int*>(_v) = _t->reverse1(); break;
        case 3: *reinterpret_cast< int*>(_v) = _t->throttle0(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->throttle1(); break;
        case 5: *reinterpret_cast< SDUGUITypes::LeverType*>(_v) = _t->leverType(); break;
        case 6: *reinterpret_cast< SDUGUITypes::MixedLeverOrientation*>(_v) = _t->mixedLeverOrientation(); break;
        case 7: *reinterpret_cast< int*>(_v) = _t->combined0(); break;
        case 8: *reinterpret_cast< int*>(_v) = _t->combined1(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__StandardControlSetViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::StandardControlSetViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__StandardControlSetViewModel.data,
    qt_meta_data_AVX3__StandardControlSetViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__StandardControlSetViewModel,
    nullptr
} };


const QMetaObject *AVX3::StandardControlSetViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::StandardControlSetViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__StandardControlSetViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::StandardControlSetViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void AVX3::StandardControlSetViewModel::steeringChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::StandardControlSetViewModel::reverse0Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::StandardControlSetViewModel::reverse1Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::StandardControlSetViewModel::throttle0Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::StandardControlSetViewModel::throttle1Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::StandardControlSetViewModel::leverTypeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::StandardControlSetViewModel::leverOrientationChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void AVX3::StandardControlSetViewModel::combined0Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void AVX3::StandardControlSetViewModel::combined1Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

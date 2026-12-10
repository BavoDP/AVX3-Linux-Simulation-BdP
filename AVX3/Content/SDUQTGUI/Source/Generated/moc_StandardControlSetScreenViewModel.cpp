/****************************************************************************
** Meta object code from reading C++ file 'StandardControlSetScreenViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../StandardControlSetScreenViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'StandardControlSetScreenViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__StandardControlSetScreenViewModel_t {
    QByteArrayData data[15];
    char stringdata0[277];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__StandardControlSetScreenViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__StandardControlSetScreenViewModel_t qt_meta_stringdata_AVX3__StandardControlSetScreenViewModel = {
    {
QT_MOC_LITERAL(0, 0, 39), // "AVX3::StandardControlSetScree..."
QT_MOC_LITERAL(1, 40, 16), // "leverTypeChanged"
QT_MOC_LITERAL(2, 57, 0), // ""
QT_MOC_LITERAL(3, 58, 28), // "mixedLeverOrientationChanged"
QT_MOC_LITERAL(4, 87, 26), // "swapReverseThrottleChanged"
QT_MOC_LITERAL(5, 114, 19), // "reevaluateLeverType"
QT_MOC_LITERAL(6, 134, 9), // "inControl"
QT_MOC_LITERAL(7, 144, 9), // "alignment"
QT_MOC_LITERAL(8, 154, 5), // "input"
QT_MOC_LITERAL(9, 160, 6), // "target"
QT_MOC_LITERAL(10, 167, 9), // "leverType"
QT_MOC_LITERAL(11, 177, 22), // "SDUGUITypes::LeverType"
QT_MOC_LITERAL(12, 200, 21), // "mixedLeverOrientation"
QT_MOC_LITERAL(13, 222, 34), // "SDUGUITypes::MixedLeverOrient..."
QT_MOC_LITERAL(14, 257, 19) // "swapReverseThrottle"

    },
    "AVX3::StandardControlSetScreenViewModel\0"
    "leverTypeChanged\0\0mixedLeverOrientationChanged\0"
    "swapReverseThrottleChanged\0"
    "reevaluateLeverType\0inControl\0alignment\0"
    "input\0target\0leverType\0SDUGUITypes::LeverType\0"
    "mixedLeverOrientation\0"
    "SDUGUITypes::MixedLeverOrientation\0"
    "swapReverseThrottle"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__StandardControlSetScreenViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       7,   38, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   34,    2, 0x06 /* Public */,
       3,    0,   35,    2, 0x06 /* Public */,
       4,    0,   36,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,   37,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,

 // properties: name, type, flags
       6, QMetaType::QObjectStar, 0x00095401,
       7, QMetaType::QObjectStar, 0x00095401,
       8, QMetaType::QObjectStar, 0x00095401,
       9, QMetaType::QObjectStar, 0x00095401,
      10, 0x80000000 | 11, 0x00495009,
      12, 0x80000000 | 13, 0x00495009,
      14, QMetaType::Int, 0x00495001,

 // properties: notify_signal_id
       0,
       0,
       0,
       0,
       0,
       1,
       2,

       0        // eod
};

void AVX3::StandardControlSetScreenViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<StandardControlSetScreenViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->leverTypeChanged(); break;
        case 1: _t->mixedLeverOrientationChanged(); break;
        case 2: _t->swapReverseThrottleChanged(); break;
        case 3: _t->reevaluateLeverType(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (StandardControlSetScreenViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetScreenViewModel::leverTypeChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (StandardControlSetScreenViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetScreenViewModel::mixedLeverOrientationChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (StandardControlSetScreenViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&StandardControlSetScreenViewModel::swapReverseThrottleChanged)) {
                *result = 2;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<StandardControlSetScreenViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QObject**>(_v) = _t->inControl(); break;
        case 1: *reinterpret_cast< QObject**>(_v) = _t->alignment(); break;
        case 2: *reinterpret_cast< QObject**>(_v) = _t->input(); break;
        case 3: *reinterpret_cast< QObject**>(_v) = _t->target(); break;
        case 4: *reinterpret_cast< SDUGUITypes::LeverType*>(_v) = _t->leverType(); break;
        case 5: *reinterpret_cast< SDUGUITypes::MixedLeverOrientation*>(_v) = _t->mixedLeverOrientation(); break;
        case 6: *reinterpret_cast< int*>(_v) = _t->swapReverseThrottle(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__StandardControlSetScreenViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::StandardControlSetScreenViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__StandardControlSetScreenViewModel.data,
    qt_meta_data_AVX3__StandardControlSetScreenViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__StandardControlSetScreenViewModel,
    nullptr
} };


const QMetaObject *AVX3::StandardControlSetScreenViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::StandardControlSetScreenViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__StandardControlSetScreenViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::StandardControlSetScreenViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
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
void AVX3::StandardControlSetScreenViewModel::leverTypeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::StandardControlSetScreenViewModel::mixedLeverOrientationChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::StandardControlSetScreenViewModel::swapReverseThrottleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

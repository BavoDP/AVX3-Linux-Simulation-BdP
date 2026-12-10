/****************************************************************************
** Meta object code from reading C++ file 'ShoreChargingViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../ShoreChargingViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ShoreChargingViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__ShoreChargingViewModel_t {
    QByteArrayData data[18];
    char stringdata0[298];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__ShoreChargingViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__ShoreChargingViewModel_t qt_meta_stringdata_AVX3__ShoreChargingViewModel = {
    {
QT_MOC_LITERAL(0, 0, 28), // "AVX3::ShoreChargingViewModel"
QT_MOC_LITERAL(1, 29, 18), // "systemCountChanged"
QT_MOC_LITERAL(2, 48, 0), // ""
QT_MOC_LITERAL(3, 49, 12), // "powerChanged"
QT_MOC_LITERAL(4, 62, 17), // "buttonTextChanged"
QT_MOC_LITERAL(5, 80, 24), // "buttonIsAvailableChanged"
QT_MOC_LITERAL(6, 105, 22), // "plugIsConnectedChanged"
QT_MOC_LITERAL(7, 128, 19), // "plugIsFaultyChanged"
QT_MOC_LITERAL(8, 148, 16), // "lockStateChanged"
QT_MOC_LITERAL(9, 165, 11), // "systemCount"
QT_MOC_LITERAL(10, 177, 5), // "power"
QT_MOC_LITERAL(11, 183, 10), // "QList<int>"
QT_MOC_LITERAL(12, 194, 10), // "buttonText"
QT_MOC_LITERAL(13, 205, 17), // "buttonIsAvailable"
QT_MOC_LITERAL(14, 223, 15), // "plugIsConnected"
QT_MOC_LITERAL(15, 239, 12), // "plugIsFaulty"
QT_MOC_LITERAL(16, 252, 9), // "lockState"
QT_MOC_LITERAL(17, 262, 35) // "SDUGUITypes::ShoreChargingLoc..."

    },
    "AVX3::ShoreChargingViewModel\0"
    "systemCountChanged\0\0powerChanged\0"
    "buttonTextChanged\0buttonIsAvailableChanged\0"
    "plugIsConnectedChanged\0plugIsFaultyChanged\0"
    "lockStateChanged\0systemCount\0power\0"
    "QList<int>\0buttonText\0buttonIsAvailable\0"
    "plugIsConnected\0plugIsFaulty\0lockState\0"
    "SDUGUITypes::ShoreChargingLockState"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__ShoreChargingViewModel[] = {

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
      10, 0x80000000 | 11, 0x00495009,
      12, QMetaType::QString, 0x00495001,
      13, QMetaType::Bool, 0x00495001,
      14, QMetaType::Bool, 0x00495001,
      15, QMetaType::Bool, 0x00495001,
      16, 0x80000000 | 17, 0x00495009,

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

void AVX3::ShoreChargingViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ShoreChargingViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->systemCountChanged(); break;
        case 1: _t->powerChanged(); break;
        case 2: _t->buttonTextChanged(); break;
        case 3: _t->buttonIsAvailableChanged(); break;
        case 4: _t->plugIsConnectedChanged(); break;
        case 5: _t->plugIsFaultyChanged(); break;
        case 6: _t->lockStateChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ShoreChargingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ShoreChargingViewModel::systemCountChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ShoreChargingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ShoreChargingViewModel::powerChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ShoreChargingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ShoreChargingViewModel::buttonTextChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (ShoreChargingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ShoreChargingViewModel::buttonIsAvailableChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (ShoreChargingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ShoreChargingViewModel::plugIsConnectedChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (ShoreChargingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ShoreChargingViewModel::plugIsFaultyChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (ShoreChargingViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ShoreChargingViewModel::lockStateChanged)) {
                *result = 6;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 1:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<int> >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<ShoreChargingViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< int*>(_v) = _t->systemCount(); break;
        case 1: *reinterpret_cast< QList<int>*>(_v) = _t->power(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->buttonText(); break;
        case 3: *reinterpret_cast< bool*>(_v) = _t->buttonIsAvailable(); break;
        case 4: *reinterpret_cast< bool*>(_v) = _t->plugIsConnected(); break;
        case 5: *reinterpret_cast< bool*>(_v) = _t->plugIsFaulty(); break;
        case 6: *reinterpret_cast< SDUGUITypes::ShoreChargingLockState*>(_v) = _t->lockState(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__ShoreChargingViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::ShoreChargingViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__ShoreChargingViewModel.data,
    qt_meta_data_AVX3__ShoreChargingViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__ShoreChargingViewModel,
    nullptr
} };


const QMetaObject *AVX3::ShoreChargingViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::ShoreChargingViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__ShoreChargingViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::ShoreChargingViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void AVX3::ShoreChargingViewModel::systemCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::ShoreChargingViewModel::powerChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::ShoreChargingViewModel::buttonTextChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::ShoreChargingViewModel::buttonIsAvailableChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::ShoreChargingViewModel::plugIsConnectedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::ShoreChargingViewModel::plugIsFaultyChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::ShoreChargingViewModel::lockStateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

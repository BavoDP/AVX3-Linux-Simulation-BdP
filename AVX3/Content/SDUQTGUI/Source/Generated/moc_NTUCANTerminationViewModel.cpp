/****************************************************************************
** Meta object code from reading C++ file 'NTUCANTerminationViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../NTUCANTerminationViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'NTUCANTerminationViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__NTUCANTerminationViewModel_t {
    QByteArrayData data[16];
    char stringdata0[289];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__NTUCANTerminationViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__NTUCANTerminationViewModel_t qt_meta_stringdata_AVX3__NTUCANTerminationViewModel = {
    {
QT_MOC_LITERAL(0, 0, 32), // "AVX3::NTUCANTerminationViewModel"
QT_MOC_LITERAL(1, 33, 12), // "titleChanged"
QT_MOC_LITERAL(2, 46, 0), // ""
QT_MOC_LITERAL(3, 47, 15), // "updatingChanged"
QT_MOC_LITERAL(4, 63, 18), // "ntusVisibleChanged"
QT_MOC_LITERAL(5, 82, 16), // "ntu0LabelChanged"
QT_MOC_LITERAL(6, 99, 30), // "ntu0CANTerminationStateChanged"
QT_MOC_LITERAL(7, 130, 16), // "ntu1LabelChanged"
QT_MOC_LITERAL(8, 147, 30), // "ntu1CANTerminationStateChanged"
QT_MOC_LITERAL(9, 178, 21), // "canTerminationSetting"
QT_MOC_LITERAL(10, 200, 8), // "updating"
QT_MOC_LITERAL(11, 209, 11), // "ntusVisible"
QT_MOC_LITERAL(12, 221, 9), // "ntu0Label"
QT_MOC_LITERAL(13, 231, 23), // "ntu0CANTerminationState"
QT_MOC_LITERAL(14, 255, 9), // "ntu1Label"
QT_MOC_LITERAL(15, 265, 23) // "ntu1CANTerminationState"

    },
    "AVX3::NTUCANTerminationViewModel\0"
    "titleChanged\0\0updatingChanged\0"
    "ntusVisibleChanged\0ntu0LabelChanged\0"
    "ntu0CANTerminationStateChanged\0"
    "ntu1LabelChanged\0ntu1CANTerminationStateChanged\0"
    "canTerminationSetting\0updating\0"
    "ntusVisible\0ntu0Label\0ntu0CANTerminationState\0"
    "ntu1Label\0ntu1CANTerminationState"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__NTUCANTerminationViewModel[] = {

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
       9, QMetaType::QObjectStar, 0x00095401,
      10, QMetaType::Bool, 0x00495001,
      11, QMetaType::Bool, 0x00495001,
      12, QMetaType::QString, 0x00495001,
      13, QMetaType::QString, 0x00495001,
      14, QMetaType::QString, 0x00495001,
      15, QMetaType::QString, 0x00495001,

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

void AVX3::NTUCANTerminationViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<NTUCANTerminationViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->titleChanged(); break;
        case 1: _t->updatingChanged(); break;
        case 2: _t->ntusVisibleChanged(); break;
        case 3: _t->ntu0LabelChanged(); break;
        case 4: _t->ntu0CANTerminationStateChanged(); break;
        case 5: _t->ntu1LabelChanged(); break;
        case 6: _t->ntu1CANTerminationStateChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (NTUCANTerminationViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&NTUCANTerminationViewModel::titleChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (NTUCANTerminationViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&NTUCANTerminationViewModel::updatingChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (NTUCANTerminationViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&NTUCANTerminationViewModel::ntusVisibleChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (NTUCANTerminationViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&NTUCANTerminationViewModel::ntu0LabelChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (NTUCANTerminationViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&NTUCANTerminationViewModel::ntu0CANTerminationStateChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (NTUCANTerminationViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&NTUCANTerminationViewModel::ntu1LabelChanged)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (NTUCANTerminationViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&NTUCANTerminationViewModel::ntu1CANTerminationStateChanged)) {
                *result = 6;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<NTUCANTerminationViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QObject**>(_v) = _t->canTerminationSetting(); break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->updating(); break;
        case 2: *reinterpret_cast< bool*>(_v) = _t->ntusVisible(); break;
        case 3: *reinterpret_cast< QString*>(_v) = _t->ntu0Label(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->ntu0CANTerminationState(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->ntu1Label(); break;
        case 6: *reinterpret_cast< QString*>(_v) = _t->ntu1CANTerminationState(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject AVX3::NTUCANTerminationViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__NTUCANTerminationViewModel.data,
    qt_meta_data_AVX3__NTUCANTerminationViewModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *AVX3::NTUCANTerminationViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::NTUCANTerminationViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__NTUCANTerminationViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::NTUCANTerminationViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void AVX3::NTUCANTerminationViewModel::titleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::NTUCANTerminationViewModel::updatingChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::NTUCANTerminationViewModel::ntusVisibleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::NTUCANTerminationViewModel::ntu0LabelChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::NTUCANTerminationViewModel::ntu0CANTerminationStateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::NTUCANTerminationViewModel::ntu1LabelChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::NTUCANTerminationViewModel::ntu1CANTerminationStateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

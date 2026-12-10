/****************************************************************************
** Meta object code from reading C++ file 'SoftwareCompatibilityViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../SoftwareCompatibilityViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'SoftwareCompatibilityViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__SoftwareCompatibilityViewModel_t {
    QByteArrayData data[6];
    char stringdata0[106];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__SoftwareCompatibilityViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__SoftwareCompatibilityViewModel_t qt_meta_stringdata_AVX3__SoftwareCompatibilityViewModel = {
    {
QT_MOC_LITERAL(0, 0, 36), // "AVX3::SoftwareCompatibilityVi..."
QT_MOC_LITERAL(1, 37, 13), // "resultChanged"
QT_MOC_LITERAL(2, 51, 0), // ""
QT_MOC_LITERAL(3, 52, 6), // "result"
QT_MOC_LITERAL(4, 59, 40), // "SDUGUITypes::SoftwareCompatib..."
QT_MOC_LITERAL(5, 100, 5) // "table"

    },
    "AVX3::SoftwareCompatibilityViewModel\0"
    "resultChanged\0\0result\0"
    "SDUGUITypes::SoftwareCompatibilityResult\0"
    "table"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__SoftwareCompatibilityViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       1,   14, // methods
       2,   20, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   19,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,

 // properties: name, type, flags
       3, 0x80000000 | 4, 0x00495009,
       5, QMetaType::QObjectStar, 0x00095401,

 // properties: notify_signal_id
       0,
       0,

       0        // eod
};

void AVX3::SoftwareCompatibilityViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<SoftwareCompatibilityViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->resultChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (SoftwareCompatibilityViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&SoftwareCompatibilityViewModel::resultChanged)) {
                *result = 0;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<SoftwareCompatibilityViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< SDUGUITypes::SoftwareCompatibilityResult*>(_v) = _t->result(); break;
        case 1: *reinterpret_cast< QObject**>(_v) = _t->table(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__SoftwareCompatibilityViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::SoftwareCompatibilityViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__SoftwareCompatibilityViewModel.data,
    qt_meta_data_AVX3__SoftwareCompatibilityViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__SoftwareCompatibilityViewModel,
    nullptr
} };


const QMetaObject *AVX3::SoftwareCompatibilityViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::SoftwareCompatibilityViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__SoftwareCompatibilityViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::SoftwareCompatibilityViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 1;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 2;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void AVX3::SoftwareCompatibilityViewModel::resultChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

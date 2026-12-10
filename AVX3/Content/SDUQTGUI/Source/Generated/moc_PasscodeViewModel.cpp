/****************************************************************************
** Meta object code from reading C++ file 'PasscodeViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../PasscodeViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PasscodeViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__PasscodeViewModel_t {
    QByteArrayData data[12];
    char stringdata0[133];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__PasscodeViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__PasscodeViewModel_t qt_meta_stringdata_AVX3__PasscodeViewModel = {
    {
QT_MOC_LITERAL(0, 0, 23), // "AVX3::PasscodeViewModel"
QT_MOC_LITERAL(1, 24, 12), // "digitChanged"
QT_MOC_LITERAL(2, 37, 0), // ""
QT_MOC_LITERAL(3, 38, 13), // "cursorChanged"
QT_MOC_LITERAL(4, 52, 17), // "showPromptChanged"
QT_MOC_LITERAL(5, 70, 5), // "digit"
QT_MOC_LITERAL(6, 76, 10), // "QList<int>"
QT_MOC_LITERAL(7, 87, 6), // "cursor"
QT_MOC_LITERAL(8, 94, 10), // "showPrompt"
QT_MOC_LITERAL(9, 105, 10), // "digitCount"
QT_MOC_LITERAL(10, 116, 5), // "title"
QT_MOC_LITERAL(11, 122, 10) // "promptText"

    },
    "AVX3::PasscodeViewModel\0digitChanged\0"
    "\0cursorChanged\0showPromptChanged\0digit\0"
    "QList<int>\0cursor\0showPrompt\0digitCount\0"
    "title\0promptText"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__PasscodeViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       6,   32, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   29,    2, 0x06 /* Public */,
       3,    0,   30,    2, 0x06 /* Public */,
       4,    0,   31,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       5, 0x80000000 | 6, 0x00495009,
       7, QMetaType::Int, 0x00495001,
       8, QMetaType::Bool, 0x00495001,
       9, QMetaType::Int, 0x00095401,
      10, QMetaType::QString, 0x00095401,
      11, QMetaType::QString, 0x00095401,

 // properties: notify_signal_id
       0,
       1,
       2,
       0,
       0,
       0,

       0        // eod
};

void AVX3::PasscodeViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PasscodeViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->digitChanged(); break;
        case 1: _t->cursorChanged(); break;
        case 2: _t->showPromptChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (PasscodeViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PasscodeViewModel::digitChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (PasscodeViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PasscodeViewModel::cursorChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (PasscodeViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&PasscodeViewModel::showPromptChanged)) {
                *result = 2;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<int> >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<PasscodeViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QList<int>*>(_v) = _t->digit(); break;
        case 1: *reinterpret_cast< int*>(_v) = _t->cursor(); break;
        case 2: *reinterpret_cast< bool*>(_v) = _t->showPrompt(); break;
        case 3: *reinterpret_cast< int*>(_v) = _t->digitCount(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->title(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->promptText(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject AVX3::PasscodeViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__PasscodeViewModel.data,
    qt_meta_data_AVX3__PasscodeViewModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *AVX3::PasscodeViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::PasscodeViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__PasscodeViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::PasscodeViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 3;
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
void AVX3::PasscodeViewModel::digitChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::PasscodeViewModel::cursorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::PasscodeViewModel::showPromptChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

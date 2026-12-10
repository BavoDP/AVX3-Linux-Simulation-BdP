/****************************************************************************
** Meta object code from reading C++ file 'AdjustmentViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../AdjustmentViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AdjustmentViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__AdjustmentViewModel_t {
    QByteArrayData data[15];
    char stringdata0[179];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__AdjustmentViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__AdjustmentViewModel_t qt_meta_stringdata_AVX3__AdjustmentViewModel = {
    {
QT_MOC_LITERAL(0, 0, 25), // "AVX3::AdjustmentViewModel"
QT_MOC_LITERAL(1, 26, 12), // "titleChanged"
QT_MOC_LITERAL(2, 39, 0), // ""
QT_MOC_LITERAL(3, 40, 11), // "typeChanged"
QT_MOC_LITERAL(4, 52, 12), // "valueChanged"
QT_MOC_LITERAL(5, 65, 11), // "textChanged"
QT_MOC_LITERAL(6, 77, 15), // "plusTextChanged"
QT_MOC_LITERAL(7, 93, 16), // "minusTextChanged"
QT_MOC_LITERAL(8, 110, 5), // "title"
QT_MOC_LITERAL(9, 116, 4), // "type"
QT_MOC_LITERAL(10, 121, 27), // "SDUGUITypes::AdjustmentType"
QT_MOC_LITERAL(11, 149, 5), // "value"
QT_MOC_LITERAL(12, 155, 4), // "text"
QT_MOC_LITERAL(13, 160, 8), // "plusText"
QT_MOC_LITERAL(14, 169, 9) // "minusText"

    },
    "AVX3::AdjustmentViewModel\0titleChanged\0"
    "\0typeChanged\0valueChanged\0textChanged\0"
    "plusTextChanged\0minusTextChanged\0title\0"
    "type\0SDUGUITypes::AdjustmentType\0value\0"
    "text\0plusText\0minusText"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__AdjustmentViewModel[] = {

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
       8, QMetaType::QString, 0x00495001,
       9, 0x80000000 | 10, 0x00495009,
      11, QMetaType::Int, 0x00495001,
      12, QMetaType::QString, 0x00495001,
      13, QMetaType::QString, 0x00495001,
      14, QMetaType::QString, 0x00495001,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,
       5,

       0        // eod
};

void AVX3::AdjustmentViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<AdjustmentViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->titleChanged(); break;
        case 1: _t->typeChanged(); break;
        case 2: _t->valueChanged(); break;
        case 3: _t->textChanged(); break;
        case 4: _t->plusTextChanged(); break;
        case 5: _t->minusTextChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (AdjustmentViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AdjustmentViewModel::titleChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (AdjustmentViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AdjustmentViewModel::typeChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (AdjustmentViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AdjustmentViewModel::valueChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (AdjustmentViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AdjustmentViewModel::textChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (AdjustmentViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AdjustmentViewModel::plusTextChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (AdjustmentViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AdjustmentViewModel::minusTextChanged)) {
                *result = 5;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<AdjustmentViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->title(); break;
        case 1: *reinterpret_cast< SDUGUITypes::AdjustmentType*>(_v) = _t->type(); break;
        case 2: *reinterpret_cast< int*>(_v) = _t->value(); break;
        case 3: *reinterpret_cast< QString*>(_v) = _t->text(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->plusText(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->minusText(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__AdjustmentViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::AdjustmentViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__AdjustmentViewModel.data,
    qt_meta_data_AVX3__AdjustmentViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__AdjustmentViewModel,
    nullptr
} };


const QMetaObject *AVX3::AdjustmentViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::AdjustmentViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__AdjustmentViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::AdjustmentViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void AVX3::AdjustmentViewModel::titleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::AdjustmentViewModel::typeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::AdjustmentViewModel::valueChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::AdjustmentViewModel::textChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::AdjustmentViewModel::plusTextChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::AdjustmentViewModel::minusTextChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

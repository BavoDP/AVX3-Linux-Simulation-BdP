/****************************************************************************
** Meta object code from reading C++ file 'TextListViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../TextListViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'TextListViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__TextListViewModel_t {
    QByteArrayData data[14];
    char stringdata0[192];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__TextListViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__TextListViewModel_t qt_meta_stringdata_AVX3__TextListViewModel = {
    {
QT_MOC_LITERAL(0, 0, 23), // "AVX3::TextListViewModel"
QT_MOC_LITERAL(1, 24, 12), // "titleChanged"
QT_MOC_LITERAL(2, 37, 0), // ""
QT_MOC_LITERAL(3, 38, 15), // "textListChanged"
QT_MOC_LITERAL(4, 54, 20), // "textListCountChanged"
QT_MOC_LITERAL(5, 75, 13), // "cursorChanged"
QT_MOC_LITERAL(6, 89, 10), // "background"
QT_MOC_LITERAL(7, 100, 27), // "SDUGUITypes::MenuBackground"
QT_MOC_LITERAL(8, 128, 12), // "itemsPerPage"
QT_MOC_LITERAL(9, 141, 5), // "title"
QT_MOC_LITERAL(10, 147, 8), // "textList"
QT_MOC_LITERAL(11, 156, 14), // "QList<QString>"
QT_MOC_LITERAL(12, 171, 13), // "textListCount"
QT_MOC_LITERAL(13, 185, 6) // "cursor"

    },
    "AVX3::TextListViewModel\0titleChanged\0"
    "\0textListChanged\0textListCountChanged\0"
    "cursorChanged\0background\0"
    "SDUGUITypes::MenuBackground\0itemsPerPage\0"
    "title\0textList\0QList<QString>\0"
    "textListCount\0cursor"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__TextListViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       6,   38, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   34,    2, 0x06 /* Public */,
       3,    0,   35,    2, 0x06 /* Public */,
       4,    0,   36,    2, 0x06 /* Public */,
       5,    0,   37,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       6, 0x80000000 | 7, 0x00095409,
       8, QMetaType::Int, 0x00095401,
       9, QMetaType::QString, 0x00495001,
      10, 0x80000000 | 11, 0x00495009,
      12, QMetaType::Int, 0x00495001,
      13, QMetaType::Int, 0x00495001,

 // properties: notify_signal_id
       0,
       0,
       0,
       1,
       2,
       3,

       0        // eod
};

void AVX3::TextListViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<TextListViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->titleChanged(); break;
        case 1: _t->textListChanged(); break;
        case 2: _t->textListCountChanged(); break;
        case 3: _t->cursorChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (TextListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TextListViewModel::titleChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (TextListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TextListViewModel::textListChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (TextListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TextListViewModel::textListCountChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (TextListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TextListViewModel::cursorChanged)) {
                *result = 3;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 3:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<QString> >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<TextListViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< SDUGUITypes::MenuBackground*>(_v) = _t->background(); break;
        case 1: *reinterpret_cast< int*>(_v) = _t->itemsPerPage(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->title(); break;
        case 3: *reinterpret_cast< QList<QString>*>(_v) = _t->textList(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->textListCount(); break;
        case 5: *reinterpret_cast< int*>(_v) = _t->cursor(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

static const QMetaObject::SuperData qt_meta_extradata_AVX3__TextListViewModel[] = {
    QMetaObject::SuperData::link<SDUGUITypes::staticMetaObject>(),
    nullptr
};

QT_INIT_METAOBJECT const QMetaObject AVX3::TextListViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__TextListViewModel.data,
    qt_meta_data_AVX3__TextListViewModel,
    qt_static_metacall,
    qt_meta_extradata_AVX3__TextListViewModel,
    nullptr
} };


const QMetaObject *AVX3::TextListViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::TextListViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__TextListViewModel.stringdata0))
        return static_cast<void*>(this);
    return ViewModel::qt_metacast(_clname);
}

int AVX3::TextListViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void AVX3::TextListViewModel::titleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::TextListViewModel::textListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::TextListViewModel::textListCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::TextListViewModel::cursorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

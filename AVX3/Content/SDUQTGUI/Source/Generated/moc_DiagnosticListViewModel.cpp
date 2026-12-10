/****************************************************************************
** Meta object code from reading C++ file 'DiagnosticListViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../DiagnosticListViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'DiagnosticListViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__DiagnosticListViewModel_t {
    QByteArrayData data[13];
    char stringdata0[187];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__DiagnosticListViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__DiagnosticListViewModel_t qt_meta_stringdata_AVX3__DiagnosticListViewModel = {
    {
QT_MOC_LITERAL(0, 0, 29), // "AVX3::DiagnosticListViewModel"
QT_MOC_LITERAL(1, 30, 12), // "titleChanged"
QT_MOC_LITERAL(2, 43, 0), // ""
QT_MOC_LITERAL(3, 44, 16), // "labelListChanged"
QT_MOC_LITERAL(4, 61, 16), // "valueListChanged"
QT_MOC_LITERAL(5, 78, 23), // "currentPageIndexChanged"
QT_MOC_LITERAL(6, 102, 16), // "pageCountChanged"
QT_MOC_LITERAL(7, 119, 5), // "title"
QT_MOC_LITERAL(8, 125, 9), // "labelList"
QT_MOC_LITERAL(9, 135, 14), // "QList<QString>"
QT_MOC_LITERAL(10, 150, 9), // "valueList"
QT_MOC_LITERAL(11, 160, 16), // "currentPageIndex"
QT_MOC_LITERAL(12, 177, 9) // "pageCount"

    },
    "AVX3::DiagnosticListViewModel\0"
    "titleChanged\0\0labelListChanged\0"
    "valueListChanged\0currentPageIndexChanged\0"
    "pageCountChanged\0title\0labelList\0"
    "QList<QString>\0valueList\0currentPageIndex\0"
    "pageCount"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__DiagnosticListViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       5,   44, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x06 /* Public */,
       3,    0,   40,    2, 0x06 /* Public */,
       4,    0,   41,    2, 0x06 /* Public */,
       5,    0,   42,    2, 0x06 /* Public */,
       6,    0,   43,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       7, QMetaType::QString, 0x00495001,
       8, 0x80000000 | 9, 0x00495009,
      10, 0x80000000 | 9, 0x00495009,
      11, QMetaType::Int, 0x00495001,
      12, QMetaType::Int, 0x00495001,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,

       0        // eod
};

void AVX3::DiagnosticListViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DiagnosticListViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->titleChanged(); break;
        case 1: _t->labelListChanged(); break;
        case 2: _t->valueListChanged(); break;
        case 3: _t->currentPageIndexChanged(); break;
        case 4: _t->pageCountChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DiagnosticListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiagnosticListViewModel::titleChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DiagnosticListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiagnosticListViewModel::labelListChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (DiagnosticListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiagnosticListViewModel::valueListChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (DiagnosticListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiagnosticListViewModel::currentPageIndexChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (DiagnosticListViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DiagnosticListViewModel::pageCountChanged)) {
                *result = 4;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 2:
        case 1:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<QString> >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<DiagnosticListViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->title(); break;
        case 1: *reinterpret_cast< QList<QString>*>(_v) = _t->labelList(); break;
        case 2: *reinterpret_cast< QList<QString>*>(_v) = _t->valueList(); break;
        case 3: *reinterpret_cast< int*>(_v) = _t->currentPageIndex(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->pageCount(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject AVX3::DiagnosticListViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<CollectionViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__DiagnosticListViewModel.data,
    qt_meta_data_AVX3__DiagnosticListViewModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *AVX3::DiagnosticListViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::DiagnosticListViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__DiagnosticListViewModel.stringdata0))
        return static_cast<void*>(this);
    return CollectionViewModel::qt_metacast(_clname);
}

int AVX3::DiagnosticListViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CollectionViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 5;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void AVX3::DiagnosticListViewModel::titleChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::DiagnosticListViewModel::labelListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::DiagnosticListViewModel::valueListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::DiagnosticListViewModel::currentPageIndexChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::DiagnosticListViewModel::pageCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

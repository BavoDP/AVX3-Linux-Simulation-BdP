/****************************************************************************
** Meta object code from reading C++ file 'JetSetupSummaryViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../JetSetupSummaryViewModel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'JetSetupSummaryViewModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AVX3__JetSetupSummaryViewModel_t {
    QByteArrayData data[19];
    char stringdata0[219];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AVX3__JetSetupSummaryViewModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AVX3__JetSetupSummaryViewModel_t qt_meta_stringdata_AVX3__JetSetupSummaryViewModel = {
    {
QT_MOC_LITERAL(0, 0, 30), // "AVX3::JetSetupSummaryViewModel"
QT_MOC_LITERAL(1, 31, 12), // "high0Changed"
QT_MOC_LITERAL(2, 44, 0), // ""
QT_MOC_LITERAL(3, 45, 11), // "mid0Changed"
QT_MOC_LITERAL(4, 57, 11), // "low0Changed"
QT_MOC_LITERAL(5, 69, 12), // "high1Changed"
QT_MOC_LITERAL(6, 82, 11), // "mid1Changed"
QT_MOC_LITERAL(7, 94, 11), // "low1Changed"
QT_MOC_LITERAL(8, 106, 19), // "deadbandPlusChanged"
QT_MOC_LITERAL(9, 126, 20), // "deadbandMinusChanged"
QT_MOC_LITERAL(10, 147, 5), // "high0"
QT_MOC_LITERAL(11, 153, 12), // "QList<qreal>"
QT_MOC_LITERAL(12, 166, 4), // "mid0"
QT_MOC_LITERAL(13, 171, 4), // "low0"
QT_MOC_LITERAL(14, 176, 5), // "high1"
QT_MOC_LITERAL(15, 182, 4), // "mid1"
QT_MOC_LITERAL(16, 187, 4), // "low1"
QT_MOC_LITERAL(17, 192, 12), // "deadbandPlus"
QT_MOC_LITERAL(18, 205, 13) // "deadbandMinus"

    },
    "AVX3::JetSetupSummaryViewModel\0"
    "high0Changed\0\0mid0Changed\0low0Changed\0"
    "high1Changed\0mid1Changed\0low1Changed\0"
    "deadbandPlusChanged\0deadbandMinusChanged\0"
    "high0\0QList<qreal>\0mid0\0low0\0high1\0"
    "mid1\0low1\0deadbandPlus\0deadbandMinus"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AVX3__JetSetupSummaryViewModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       8,   62, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       8,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x06 /* Public */,
       3,    0,   55,    2, 0x06 /* Public */,
       4,    0,   56,    2, 0x06 /* Public */,
       5,    0,   57,    2, 0x06 /* Public */,
       6,    0,   58,    2, 0x06 /* Public */,
       7,    0,   59,    2, 0x06 /* Public */,
       8,    0,   60,    2, 0x06 /* Public */,
       9,    0,   61,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
      10, 0x80000000 | 11, 0x00495009,
      12, 0x80000000 | 11, 0x00495009,
      13, 0x80000000 | 11, 0x00495009,
      14, 0x80000000 | 11, 0x00495009,
      15, 0x80000000 | 11, 0x00495009,
      16, 0x80000000 | 11, 0x00495009,
      17, 0x80000000 | 11, 0x00495009,
      18, 0x80000000 | 11, 0x00495009,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,
       5,
       6,
       7,

       0        // eod
};

void AVX3::JetSetupSummaryViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<JetSetupSummaryViewModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->high0Changed(); break;
        case 1: _t->mid0Changed(); break;
        case 2: _t->low0Changed(); break;
        case 3: _t->high1Changed(); break;
        case 4: _t->mid1Changed(); break;
        case 5: _t->low1Changed(); break;
        case 6: _t->deadbandPlusChanged(); break;
        case 7: _t->deadbandMinusChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::high0Changed)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::mid0Changed)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::low0Changed)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::high1Changed)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::mid1Changed)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::low1Changed)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::deadbandPlusChanged)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (JetSetupSummaryViewModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&JetSetupSummaryViewModel::deadbandMinusChanged)) {
                *result = 7;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 7:
        case 6:
        case 5:
        case 4:
        case 3:
        case 2:
        case 1:
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<qreal> >(); break;
        }
    }

#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<JetSetupSummaryViewModel *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QList<qreal>*>(_v) = _t->high0(); break;
        case 1: *reinterpret_cast< QList<qreal>*>(_v) = _t->mid0(); break;
        case 2: *reinterpret_cast< QList<qreal>*>(_v) = _t->low0(); break;
        case 3: *reinterpret_cast< QList<qreal>*>(_v) = _t->high1(); break;
        case 4: *reinterpret_cast< QList<qreal>*>(_v) = _t->mid1(); break;
        case 5: *reinterpret_cast< QList<qreal>*>(_v) = _t->low1(); break;
        case 6: *reinterpret_cast< QList<qreal>*>(_v) = _t->deadbandPlus(); break;
        case 7: *reinterpret_cast< QList<qreal>*>(_v) = _t->deadbandMinus(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject AVX3::JetSetupSummaryViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<CollectionViewModel::staticMetaObject>(),
    qt_meta_stringdata_AVX3__JetSetupSummaryViewModel.data,
    qt_meta_data_AVX3__JetSetupSummaryViewModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *AVX3::JetSetupSummaryViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AVX3::JetSetupSummaryViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AVX3__JetSetupSummaryViewModel.stringdata0))
        return static_cast<void*>(this);
    return CollectionViewModel::qt_metacast(_clname);
}

int AVX3::JetSetupSummaryViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CollectionViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 8;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void AVX3::JetSetupSummaryViewModel::high0Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AVX3::JetSetupSummaryViewModel::mid0Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AVX3::JetSetupSummaryViewModel::low0Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AVX3::JetSetupSummaryViewModel::high1Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AVX3::JetSetupSummaryViewModel::mid1Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void AVX3::JetSetupSummaryViewModel::low1Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void AVX3::JetSetupSummaryViewModel::deadbandPlusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void AVX3::JetSetupSummaryViewModel::deadbandMinusChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

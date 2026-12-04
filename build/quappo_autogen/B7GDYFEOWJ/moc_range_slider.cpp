/****************************************************************************
** Meta object code from reading C++ file 'range_slider.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/gui/range_slider.hpp"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'range_slider.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN11RangeSliderE_t {};
} // unnamed namespace

template <> constexpr inline auto RangeSlider::qt_create_metaobjectdata<qt_meta_tag_ZN11RangeSliderE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "RangeSlider",
        "lowerValueChanged",
        "",
        "aLowerValue",
        "upperValueChanged",
        "aUpperValue",
        "rangeChanged",
        "aMin",
        "aMax",
        "setLowerValue",
        "setUpperValue",
        "setMinimum",
        "aMinimum",
        "setMaximum",
        "aMaximum",
        "backgroundColorEnabled",
        "QColor",
        "backgroundColorDisabled",
        "trackColor",
        "remainderColor",
        "handleColor",
        "handleBorderColor",
        "handleHoverColor",
        "handleHoverBorderColor",
        "handlePressedColor",
        "handlePressedBorderColor",
        "trackHeight",
        "trackRadius",
        "handleSize",
        "handleRadius"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'lowerValueChanged'
        QtMocHelpers::SignalData<void(int)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Signal 'upperValueChanged'
        QtMocHelpers::SignalData<void(int)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 },
        }}),
        // Signal 'rangeChanged'
        QtMocHelpers::SignalData<void(int, int)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 7 }, { QMetaType::Int, 8 },
        }}),
        // Slot 'setLowerValue'
        QtMocHelpers::SlotData<void(int)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 },
        }}),
        // Slot 'setUpperValue'
        QtMocHelpers::SlotData<void(int)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 },
        }}),
        // Slot 'setMinimum'
        QtMocHelpers::SlotData<void(int)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 12 },
        }}),
        // Slot 'setMaximum'
        QtMocHelpers::SlotData<void(int)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 14 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'backgroundColorEnabled'
        QtMocHelpers::PropertyData<QColor>(15, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'backgroundColorDisabled'
        QtMocHelpers::PropertyData<QColor>(17, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'trackColor'
        QtMocHelpers::PropertyData<QColor>(18, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'remainderColor'
        QtMocHelpers::PropertyData<QColor>(19, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'handleColor'
        QtMocHelpers::PropertyData<QColor>(20, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'handleBorderColor'
        QtMocHelpers::PropertyData<QColor>(21, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'handleHoverColor'
        QtMocHelpers::PropertyData<QColor>(22, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'handleHoverBorderColor'
        QtMocHelpers::PropertyData<QColor>(23, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'handlePressedColor'
        QtMocHelpers::PropertyData<QColor>(24, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'handlePressedBorderColor'
        QtMocHelpers::PropertyData<QColor>(25, 0x80000000 | 16, QMC::DefaultPropertyFlags | QMC::Writable | QMC::EnumOrFlag | QMC::StdCppSet),
        // property 'trackHeight'
        QtMocHelpers::PropertyData<int>(26, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'trackRadius'
        QtMocHelpers::PropertyData<int>(27, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'handleSize'
        QtMocHelpers::PropertyData<int>(28, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'handleRadius'
        QtMocHelpers::PropertyData<int>(29, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<RangeSlider, qt_meta_tag_ZN11RangeSliderE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject RangeSlider::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11RangeSliderE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11RangeSliderE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN11RangeSliderE_t>.metaTypes,
    nullptr
} };

void RangeSlider::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<RangeSlider *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->lowerValueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->upperValueChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->rangeChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 3: _t->setLowerValue((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->setUpperValue((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->setMinimum((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->setMaximum((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (RangeSlider::*)(int )>(_a, &RangeSlider::lowerValueChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (RangeSlider::*)(int )>(_a, &RangeSlider::upperValueChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (RangeSlider::*)(int , int )>(_a, &RangeSlider::rangeChanged, 2))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QColor*>(_v) = _t->backgroundColorEnabled(); break;
        case 1: *reinterpret_cast<QColor*>(_v) = _t->backgroundColorDisabled(); break;
        case 2: *reinterpret_cast<QColor*>(_v) = _t->trackColor(); break;
        case 3: *reinterpret_cast<QColor*>(_v) = _t->remainderColor(); break;
        case 4: *reinterpret_cast<QColor*>(_v) = _t->handleColor(); break;
        case 5: *reinterpret_cast<QColor*>(_v) = _t->handleBorderColor(); break;
        case 6: *reinterpret_cast<QColor*>(_v) = _t->handleHoverColor(); break;
        case 7: *reinterpret_cast<QColor*>(_v) = _t->handleHoverBorderColor(); break;
        case 8: *reinterpret_cast<QColor*>(_v) = _t->handlePressedColor(); break;
        case 9: *reinterpret_cast<QColor*>(_v) = _t->handlePressedBorderColor(); break;
        case 10: *reinterpret_cast<int*>(_v) = _t->trackHeight(); break;
        case 11: *reinterpret_cast<int*>(_v) = _t->trackRadius(); break;
        case 12: *reinterpret_cast<int*>(_v) = _t->handleSize(); break;
        case 13: *reinterpret_cast<int*>(_v) = _t->handleRadius(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setBackgroundColorEnabled(*reinterpret_cast<QColor*>(_v)); break;
        case 1: _t->setBackgroundColorDisabled(*reinterpret_cast<QColor*>(_v)); break;
        case 2: _t->setTrackColor(*reinterpret_cast<QColor*>(_v)); break;
        case 3: _t->setRemainderColor(*reinterpret_cast<QColor*>(_v)); break;
        case 4: _t->setHandleColor(*reinterpret_cast<QColor*>(_v)); break;
        case 5: _t->setHandleBorderColor(*reinterpret_cast<QColor*>(_v)); break;
        case 6: _t->setHandleHoverColor(*reinterpret_cast<QColor*>(_v)); break;
        case 7: _t->setHandleHoverBorderColor(*reinterpret_cast<QColor*>(_v)); break;
        case 8: _t->setHandlePressedColor(*reinterpret_cast<QColor*>(_v)); break;
        case 9: _t->setHandlePressedBorderColor(*reinterpret_cast<QColor*>(_v)); break;
        case 10: _t->setTrackHeight(*reinterpret_cast<int*>(_v)); break;
        case 11: _t->setTrackRadius(*reinterpret_cast<int*>(_v)); break;
        case 12: _t->setHandleSize(*reinterpret_cast<int*>(_v)); break;
        case 13: _t->setHandleRadius(*reinterpret_cast<int*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *RangeSlider::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *RangeSlider::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11RangeSliderE_t>.strings))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int RangeSlider::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void RangeSlider::lowerValueChanged(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void RangeSlider::upperValueChanged(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void RangeSlider::rangeChanged(int _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1, _t2);
}
QT_WARNING_POP

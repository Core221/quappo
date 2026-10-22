/****************************************************************************
** Meta object code from reading C++ file 'mask.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../include/quappo/mask/mask.hpp"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mask.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_Mask_t {
    uint offsetsAndSizes[66];
    char stringdata0[5];
    char stringdata1[21];
    char stringdata2[1];
    char stringdata3[8];
    char stringdata4[6];
    char stringdata5[22];
    char stringdata6[11];
    char stringdata7[7];
    char stringdata8[24];
    char stringdata9[19];
    char stringdata10[6];
    char stringdata11[19];
    char stringdata12[26];
    char stringdata13[26];
    char stringdata14[21];
    char stringdata15[21];
    char stringdata16[34];
    char stringdata17[31];
    char stringdata18[36];
    char stringdata19[33];
    char stringdata20[28];
    char stringdata21[25];
    char stringdata22[28];
    char stringdata23[25];
    char stringdata24[25];
    char stringdata25[29];
    char stringdata26[28];
    char stringdata27[32];
    char stringdata28[27];
    char stringdata29[5];
    char stringdata30[34];
    char stringdata31[12];
    char stringdata32[34];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_Mask_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_Mask_t qt_meta_stringdata_Mask = {
    {
        QT_MOC_LITERAL(0, 4),  // "Mask"
        QT_MOC_LITERAL(5, 20),  // "mask_to_video_player"
        QT_MOC_LITERAL(26, 0),  // ""
        QT_MOC_LITERAL(27, 7),  // "cv::Mat"
        QT_MOC_LITERAL(35, 5),  // "image"
        QT_MOC_LITERAL(41, 21),  // "mask_settings_changed"
        QT_MOC_LITERAL(63, 10),  // "MaskConfig"
        QT_MOC_LITERAL(74, 6),  // "config"
        QT_MOC_LITERAL(81, 23),  // "mask_settings_requested"
        QT_MOC_LITERAL(105, 18),  // "on_hue_min_changed"
        QT_MOC_LITERAL(124, 5),  // "value"
        QT_MOC_LITERAL(130, 18),  // "on_hue_max_changed"
        QT_MOC_LITERAL(149, 25),  // "on_saturation_min_changed"
        QT_MOC_LITERAL(175, 25),  // "on_saturation_max_changed"
        QT_MOC_LITERAL(201, 20),  // "on_value_min_changed"
        QT_MOC_LITERAL(222, 20),  // "on_value_max_changed"
        QT_MOC_LITERAL(243, 33),  // "on_median_filter_selected_cha..."
        QT_MOC_LITERAL(277, 30),  // "on_median_filter_value_changed"
        QT_MOC_LITERAL(308, 35),  // "on_gaussian_filter_selected_c..."
        QT_MOC_LITERAL(344, 32),  // "on_gaussian_filter_value_changed"
        QT_MOC_LITERAL(377, 27),  // "on_opening_selected_changed"
        QT_MOC_LITERAL(405, 24),  // "on_opening_value_changed"
        QT_MOC_LITERAL(430, 27),  // "on_closing_selected_changed"
        QT_MOC_LITERAL(458, 24),  // "on_closing_value_changed"
        QT_MOC_LITERAL(483, 24),  // "on_size_selected_changed"
        QT_MOC_LITERAL(508, 28),  // "on_size_height_value_changed"
        QT_MOC_LITERAL(537, 27),  // "on_size_width_value_changed"
        QT_MOC_LITERAL(565, 31),  // "on_size_tolerance_value_changed"
        QT_MOC_LITERAL(597, 26),  // "on_background_mode_changed"
        QT_MOC_LITERAL(624, 4),  // "mode"
        QT_MOC_LITERAL(629, 33),  // "on_background_image_value_cha..."
        QT_MOC_LITERAL(663, 11),  // "std::string"
        QT_MOC_LITERAL(675, 33)   // "on_background_frame_value_cha..."
    },
    "Mask",
    "mask_to_video_player",
    "",
    "cv::Mat",
    "image",
    "mask_settings_changed",
    "MaskConfig",
    "config",
    "mask_settings_requested",
    "on_hue_min_changed",
    "value",
    "on_hue_max_changed",
    "on_saturation_min_changed",
    "on_saturation_max_changed",
    "on_value_min_changed",
    "on_value_max_changed",
    "on_median_filter_selected_changed",
    "on_median_filter_value_changed",
    "on_gaussian_filter_selected_changed",
    "on_gaussian_filter_value_changed",
    "on_opening_selected_changed",
    "on_opening_value_changed",
    "on_closing_selected_changed",
    "on_closing_value_changed",
    "on_size_selected_changed",
    "on_size_height_value_changed",
    "on_size_width_value_changed",
    "on_size_tolerance_value_changed",
    "on_background_mode_changed",
    "mode",
    "on_background_image_value_changed",
    "std::string",
    "on_background_frame_value_changed"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_Mask[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      24,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  158,    2, 0x06,    1 /* Public */,
       5,    1,  161,    2, 0x06,    3 /* Public */,
       8,    0,  164,    2, 0x06,    5 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       9,    1,  165,    2, 0x0a,    6 /* Public */,
      11,    1,  168,    2, 0x0a,    8 /* Public */,
      12,    1,  171,    2, 0x0a,   10 /* Public */,
      13,    1,  174,    2, 0x0a,   12 /* Public */,
      14,    1,  177,    2, 0x0a,   14 /* Public */,
      15,    1,  180,    2, 0x0a,   16 /* Public */,
      16,    1,  183,    2, 0x0a,   18 /* Public */,
      17,    1,  186,    2, 0x0a,   20 /* Public */,
      18,    1,  189,    2, 0x0a,   22 /* Public */,
      19,    1,  192,    2, 0x0a,   24 /* Public */,
      20,    1,  195,    2, 0x0a,   26 /* Public */,
      21,    1,  198,    2, 0x0a,   28 /* Public */,
      22,    1,  201,    2, 0x0a,   30 /* Public */,
      23,    1,  204,    2, 0x0a,   32 /* Public */,
      24,    1,  207,    2, 0x0a,   34 /* Public */,
      25,    1,  210,    2, 0x0a,   36 /* Public */,
      26,    1,  213,    2, 0x0a,   38 /* Public */,
      27,    1,  216,    2, 0x0a,   40 /* Public */,
      28,    1,  219,    2, 0x0a,   42 /* Public */,
      30,    1,  222,    2, 0x0a,   44 /* Public */,
      32,    1,  225,    2, 0x0a,   46 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 6,    7,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Bool,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Bool,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Bool,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Bool,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Bool,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   29,
    QMetaType::Void, 0x80000000 | 31,   10,
    QMetaType::Void, QMetaType::Int,   10,

       0        // eod
};

Q_CONSTINIT const QMetaObject Mask::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Mask.offsetsAndSizes,
    qt_meta_data_Mask,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_Mask_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Mask, std::true_type>,
        // method 'mask_to_video_player'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cv::Mat &, std::false_type>,
        // method 'mask_settings_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const MaskConfig &, std::false_type>,
        // method 'mask_settings_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_hue_min_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_hue_max_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_saturation_min_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_saturation_max_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_value_min_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_value_max_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_median_filter_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_median_filter_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_gaussian_filter_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_gaussian_filter_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_opening_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_opening_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_closing_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_closing_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_size_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_size_height_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_size_width_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_size_tolerance_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_background_mode_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_background_image_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_background_frame_value_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>
    >,
    nullptr
} };

void Mask::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Mask *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->mask_to_video_player((*reinterpret_cast< std::add_pointer_t<cv::Mat>>(_a[1]))); break;
        case 1: _t->mask_settings_changed((*reinterpret_cast< std::add_pointer_t<MaskConfig>>(_a[1]))); break;
        case 2: _t->mask_settings_requested(); break;
        case 3: _t->on_hue_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->on_hue_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 5: _t->on_saturation_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->on_saturation_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->on_value_min_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->on_value_max_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->on_median_filter_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->on_median_filter_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->on_gaussian_filter_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 12: _t->on_gaussian_filter_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 13: _t->on_opening_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 14: _t->on_opening_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 15: _t->on_closing_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 16: _t->on_closing_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 17: _t->on_size_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 18: _t->on_size_height_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 19: _t->on_size_width_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 20: _t->on_size_tolerance_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 21: _t->on_background_mode_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 22: _t->on_background_image_value_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 23: _t->on_background_frame_value_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Mask::*)(const cv::Mat & );
            if (_t _q_method = &Mask::mask_to_video_player; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Mask::*)(const MaskConfig & );
            if (_t _q_method = &Mask::mask_settings_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Mask::*)();
            if (_t _q_method = &Mask::mask_settings_requested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject *Mask::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Mask::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Mask.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Mask::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 24)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 24;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 24)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 24;
    }
    return _id;
}

// SIGNAL 0
void Mask::mask_to_video_player(const cv::Mat & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Mask::mask_settings_changed(const MaskConfig & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Mask::mask_settings_requested()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

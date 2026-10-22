/****************************************************************************
** Meta object code from reading C++ file 'tracker.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../include/quappo/tracker/tracker.hpp"
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'tracker.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_Tracker_t {
    uint offsetsAndSizes[64];
    char stringdata0[8];
    char stringdata1[17];
    char stringdata2[1];
    char stringdata3[12];
    char stringdata4[9];
    char stringdata5[6];
    char stringdata6[34];
    char stringdata7[12];
    char stringdata8[25];
    char stringdata9[6];
    char stringdata10[22];
    char stringdata11[34];
    char stringdata12[20];
    char stringdata13[31];
    char stringdata14[37];
    char stringdata15[19];
    char stringdata16[6];
    char stringdata17[27];
    char stringdata18[25];
    char stringdata19[10];
    char stringdata20[20];
    char stringdata21[9];
    char stringdata22[37];
    char stringdata23[21];
    char stringdata24[9];
    char stringdata25[35];
    char stringdata26[15];
    char stringdata27[27];
    char stringdata28[3];
    char stringdata29[25];
    char stringdata30[11];
    char stringdata31[7];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_Tracker_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_Tracker_t qt_meta_stringdata_Tracker = {
    {
        QT_MOC_LITERAL(0, 7),  // "Tracker"
        QT_MOC_LITERAL(8, 16),  // "coordinate_ready"
        QT_MOC_LITERAL(25, 0),  // ""
        QT_MOC_LITERAL(26, 11),  // "std::string"
        QT_MOC_LITERAL(38, 8),  // "video_id"
        QT_MOC_LITERAL(47, 5),  // "frame"
        QT_MOC_LITERAL(53, 33),  // "std::map<std::string,cv::Poin..."
        QT_MOC_LITERAL(87, 11),  // "coordinates"
        QT_MOC_LITERAL(99, 24),  // "tracker_progress_changed"
        QT_MOC_LITERAL(124, 5),  // "value"
        QT_MOC_LITERAL(130, 21),  // "tracker_state_changed"
        QT_MOC_LITERAL(152, 33),  // "tracker_requests_datasets_cha..."
        QT_MOC_LITERAL(186, 19),  // "all_videos_selected"
        QT_MOC_LITERAL(206, 30),  // "on_all_videos_selected_changed"
        QT_MOC_LITERAL(237, 36),  // "on_start_stop_tracker_button_..."
        QT_MOC_LITERAL(274, 18),  // "on_tracker_changed"
        QT_MOC_LITERAL(293, 5),  // "index"
        QT_MOC_LITERAL(299, 26),  // "on_sample_id_table_changed"
        QT_MOC_LITERAL(326, 24),  // "std::vector<std::string>"
        QT_MOC_LITERAL(351, 9),  // "sample_id"
        QT_MOC_LITERAL(361, 19),  // "on_progress_changed"
        QT_MOC_LITERAL(381, 8),  // "progress"
        QT_MOC_LITERAL(390, 36),  // "on_table_datasets_to_tracker_..."
        QT_MOC_LITERAL(427, 20),  // "std::vector<Dataset>"
        QT_MOC_LITERAL(448, 8),  // "datasets"
        QT_MOC_LITERAL(457, 34),  // "on_start_tracking_at_frame_ch..."
        QT_MOC_LITERAL(492, 14),  // "starting_frame"
        QT_MOC_LITERAL(507, 26),  // "on_dataset_cleared_changed"
        QT_MOC_LITERAL(534, 2),  // "id"
        QT_MOC_LITERAL(537, 24),  // "on_mask_settings_changed"
        QT_MOC_LITERAL(562, 10),  // "MaskConfig"
        QT_MOC_LITERAL(573, 6)   // "config"
    },
    "Tracker",
    "coordinate_ready",
    "",
    "std::string",
    "video_id",
    "frame",
    "std::map<std::string,cv::Point2f>",
    "coordinates",
    "tracker_progress_changed",
    "value",
    "tracker_state_changed",
    "tracker_requests_datasets_changed",
    "all_videos_selected",
    "on_all_videos_selected_changed",
    "on_start_stop_tracker_button_clicked",
    "on_tracker_changed",
    "index",
    "on_sample_id_table_changed",
    "std::vector<std::string>",
    "sample_id",
    "on_progress_changed",
    "progress",
    "on_table_datasets_to_tracker_changed",
    "std::vector<Dataset>",
    "datasets",
    "on_start_tracking_at_frame_changed",
    "starting_frame",
    "on_dataset_cleared_changed",
    "id",
    "on_mask_settings_changed",
    "MaskConfig",
    "config"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_Tracker[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    3,   92,    2, 0x06,    1 /* Public */,
       8,    1,   99,    2, 0x06,    5 /* Public */,
      10,    1,  102,    2, 0x06,    7 /* Public */,
      11,    1,  105,    2, 0x06,    9 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      13,    1,  108,    2, 0x0a,   11 /* Public */,
      14,    0,  111,    2, 0x0a,   13 /* Public */,
      15,    1,  112,    2, 0x0a,   14 /* Public */,
      17,    2,  115,    2, 0x0a,   16 /* Public */,
      20,    2,  120,    2, 0x0a,   19 /* Public */,
      22,    1,  125,    2, 0x0a,   22 /* Public */,
      25,    2,  128,    2, 0x0a,   24 /* Public */,
      27,    1,  133,    2, 0x0a,   27 /* Public */,
      29,    1,  136,    2, 0x0a,   29 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3, QMetaType::Int, 0x80000000 | 6,    4,    5,    7,
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void, QMetaType::Bool,    9,
    QMetaType::Void, QMetaType::Bool,   12,

 // slots: parameters
    QMetaType::Void, QMetaType::Bool,    9,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   16,
    QMetaType::Void, 0x80000000 | 3, 0x80000000 | 18,    4,   19,
    QMetaType::Void, 0x80000000 | 3, QMetaType::Double,    4,   21,
    QMetaType::Void, 0x80000000 | 23,   24,
    QMetaType::Void, 0x80000000 | 3, QMetaType::Int,    4,   26,
    QMetaType::Void, 0x80000000 | 3,   28,
    QMetaType::Void, 0x80000000 | 30,   31,

       0        // eod
};

Q_CONSTINIT const QMetaObject Tracker::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Tracker.offsetsAndSizes,
    qt_meta_data_Tracker,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_Tracker_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Tracker, std::true_type>,
        // method 'coordinate_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::map<std::string,cv::Point2f> &, std::false_type>,
        // method 'tracker_progress_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'tracker_state_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'tracker_requests_datasets_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_all_videos_selected_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_start_stop_tracker_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_tracker_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_sample_id_table_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::vector<std::string> &, std::false_type>,
        // method 'on_progress_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'on_table_datasets_to_tracker_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::vector<Dataset> &, std::false_type>,
        // method 'on_start_tracking_at_frame_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_dataset_cleared_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const std::string &, std::false_type>,
        // method 'on_mask_settings_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const MaskConfig &, std::false_type>
    >,
    nullptr
} };

void Tracker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Tracker *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->coordinate_ready((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<std::map<std::string,cv::Point2f>>>(_a[3]))); break;
        case 1: _t->tracker_progress_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->tracker_state_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->tracker_requests_datasets_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->on_all_videos_selected_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->on_start_stop_tracker_button_clicked(); break;
        case 6: _t->on_tracker_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->on_sample_id_table_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<std::vector<std::string>>>(_a[2]))); break;
        case 8: _t->on_progress_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2]))); break;
        case 9: _t->on_table_datasets_to_tracker_changed((*reinterpret_cast< std::add_pointer_t<std::vector<Dataset>>>(_a[1]))); break;
        case 10: _t->on_start_tracking_at_frame_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 11: _t->on_dataset_cleared_changed((*reinterpret_cast< std::add_pointer_t<std::string>>(_a[1]))); break;
        case 12: _t->on_mask_settings_changed((*reinterpret_cast< std::add_pointer_t<MaskConfig>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Tracker::*)(const std::string & , int , const std::map<std::string,cv::Point2f> & );
            if (_t _q_method = &Tracker::coordinate_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Tracker::*)(int );
            if (_t _q_method = &Tracker::tracker_progress_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Tracker::*)(bool );
            if (_t _q_method = &Tracker::tracker_state_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Tracker::*)(bool );
            if (_t _q_method = &Tracker::tracker_requests_datasets_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
    }
}

const QMetaObject *Tracker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Tracker::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Tracker.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Tracker::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void Tracker::coordinate_ready(const std::string & _t1, int _t2, const std::map<std::string,cv::Point2f> & _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Tracker::tracker_progress_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Tracker::tracker_state_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void Tracker::tracker_requests_datasets_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

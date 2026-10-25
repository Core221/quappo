/****************************************************************************
** Meta object code from reading C++ file 'tracker.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/tracker/tracker.hpp"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'tracker.hpp' doesn't include <QObject>."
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
struct qt_meta_tag_ZN7TrackerE_t {};
} // unnamed namespace

template <> constexpr inline auto Tracker::qt_create_metaobjectdata<qt_meta_tag_ZN7TrackerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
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

    QtMocHelpers::UintData qt_methods {
        // Signal 'coordinate_ready'
        QtMocHelpers::SignalData<void(const std::string &, int, const std::map<std::string,cv::Point2f> &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { QMetaType::Int, 5 }, { 0x80000000 | 6, 7 },
        }}),
        // Signal 'tracker_progress_changed'
        QtMocHelpers::SignalData<void(int)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 9 },
        }}),
        // Signal 'tracker_state_changed'
        QtMocHelpers::SignalData<void(bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'tracker_requests_datasets_changed'
        QtMocHelpers::SignalData<void(bool)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 12 },
        }}),
        // Slot 'on_all_videos_selected_changed'
        QtMocHelpers::SlotData<void(bool)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Slot 'on_start_stop_tracker_button_clicked'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_tracker_changed'
        QtMocHelpers::SlotData<void(int)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 16 },
        }}),
        // Slot 'on_sample_id_table_changed'
        QtMocHelpers::SlotData<void(const std::string &, const std::vector<std::string> &)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 18, 19 },
        }}),
        // Slot 'on_progress_changed'
        QtMocHelpers::SlotData<void(const std::string &, double)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { QMetaType::Double, 21 },
        }}),
        // Slot 'on_table_datasets_to_tracker_changed'
        QtMocHelpers::SlotData<void(const std::vector<Dataset> &)>(22, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 23, 24 },
        }}),
        // Slot 'on_start_tracking_at_frame_changed'
        QtMocHelpers::SlotData<void(const std::string &, int)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { QMetaType::Int, 26 },
        }}),
        // Slot 'on_dataset_cleared_changed'
        QtMocHelpers::SlotData<void(const std::string &)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 28 },
        }}),
        // Slot 'on_mask_settings_changed'
        QtMocHelpers::SlotData<void(const MaskConfig &)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 30, 31 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Tracker, qt_meta_tag_ZN7TrackerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Tracker::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7TrackerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7TrackerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN7TrackerE_t>.metaTypes,
    nullptr
} };

void Tracker::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Tracker *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->coordinate_ready((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<std::map<std::string,cv::Point2f>>>(_a[3]))); break;
        case 1: _t->tracker_progress_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->tracker_state_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->tracker_requests_datasets_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->on_all_videos_selected_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->on_start_stop_tracker_button_clicked(); break;
        case 6: _t->on_tracker_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->on_sample_id_table_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<std::vector<std::string>>>(_a[2]))); break;
        case 8: _t->on_progress_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2]))); break;
        case 9: _t->on_table_datasets_to_tracker_changed((*reinterpret_cast<std::add_pointer_t<std::vector<Dataset>>>(_a[1]))); break;
        case 10: _t->on_start_tracking_at_frame_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 11: _t->on_dataset_cleared_changed((*reinterpret_cast<std::add_pointer_t<std::string>>(_a[1]))); break;
        case 12: _t->on_mask_settings_changed((*reinterpret_cast<std::add_pointer_t<MaskConfig>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Tracker::*)(const std::string & , int , const std::map<std::string,cv::Point2f> & )>(_a, &Tracker::coordinate_ready, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Tracker::*)(int )>(_a, &Tracker::tracker_progress_changed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Tracker::*)(bool )>(_a, &Tracker::tracker_state_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Tracker::*)(bool )>(_a, &Tracker::tracker_requests_datasets_changed, 3))
            return;
    }
}

const QMetaObject *Tracker::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Tracker::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7TrackerE_t>.strings))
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
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void Tracker::coordinate_ready(const std::string & _t1, int _t2, const std::map<std::string,cv::Point2f> & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2, _t3);
}

// SIGNAL 1
void Tracker::tracker_progress_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void Tracker::tracker_state_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void Tracker::tracker_requests_datasets_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}
QT_WARNING_POP

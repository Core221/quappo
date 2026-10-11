/****************************************************************************
** Meta object code from reading C++ file 'video_player.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../include/quappo/video_player.hpp"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'video_player.hpp' doesn't include <QObject>."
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
struct qt_meta_tag_ZN11VideoPlayerE_t {};
} // unnamed namespace

template <> constexpr inline auto VideoPlayer::qt_create_metaobjectdata<qt_meta_tag_ZN11VideoPlayerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "VideoPlayer",
        "coordinates_requested",
        "",
        "current_frame",
        "tail_length",
        "current_frame_changed",
        "value",
        "current_time_changed",
        "fps_changed",
        "total_time_changed",
        "total_frames_changed",
        "video_frame_ready",
        "QImage",
        "image",
        "mask_frame_ready",
        "tail_changed",
        "video_player_state_changed",
        "state",
        "on_seek_frame",
        "on_reset_button_clicked",
        "on_skip_frames",
        "on_play_pause_button_clicked",
        "on_playback_speed_changed",
        "on_pipette_button_clicked",
        "on_rectangle_button_clicked",
        "on_tail_changed",
        "on_show_all_button_clicked",
        "on_mask_to_video_player",
        "on_coordinates_ready",
        "QList<QPointF>",
        "coordinates",
        "on_video_path_changed",
        "text",
        "on_mask_settings_changed",
        "MaskConfig",
        "config"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'coordinates_requested'
        QtMocHelpers::SignalData<void(int, int)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 3 }, { QMetaType::Int, 4 },
        }}),
        // Signal 'current_frame_changed'
        QtMocHelpers::SignalData<void(int)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Signal 'current_time_changed'
        QtMocHelpers::SignalData<void(double)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Signal 'fps_changed'
        QtMocHelpers::SignalData<void(double)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Signal 'total_time_changed'
        QtMocHelpers::SignalData<void(double)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Signal 'total_frames_changed'
        QtMocHelpers::SignalData<void(int)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Signal 'video_frame_ready'
        QtMocHelpers::SignalData<void(const QImage &)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 12, 13 },
        }}),
        // Signal 'mask_frame_ready'
        QtMocHelpers::SignalData<void(const QImage &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 12, 13 },
        }}),
        // Signal 'tail_changed'
        QtMocHelpers::SignalData<void(int)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Signal 'video_player_state_changed'
        QtMocHelpers::SignalData<void(bool)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 17 },
        }}),
        // Slot 'on_seek_frame'
        QtMocHelpers::SlotData<void(int)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Slot 'on_reset_button_clicked'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_skip_frames'
        QtMocHelpers::SlotData<void(int)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Slot 'on_play_pause_button_clicked'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_playback_speed_changed'
        QtMocHelpers::SlotData<void(double)>(22, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Slot 'on_pipette_button_clicked'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_rectangle_button_clicked'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_tail_changed'
        QtMocHelpers::SlotData<void(int)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 6 },
        }}),
        // Slot 'on_show_all_button_clicked'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'on_mask_to_video_player'
        QtMocHelpers::SlotData<void(const QImage &)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 12, 13 },
        }}),
        // Slot 'on_coordinates_ready'
        QtMocHelpers::SlotData<void(const QVector<QPointF> &)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 29, 30 },
        }}),
        // Slot 'on_video_path_changed'
        QtMocHelpers::SlotData<void(const QString &)>(31, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 32 },
        }}),
        // Slot 'on_mask_settings_changed'
        QtMocHelpers::SlotData<void(const MaskConfig &)>(33, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 34, 35 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<VideoPlayer, qt_meta_tag_ZN11VideoPlayerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject VideoPlayer::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11VideoPlayerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11VideoPlayerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN11VideoPlayerE_t>.metaTypes,
    nullptr
} };

void VideoPlayer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<VideoPlayer *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->coordinates_requested((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 1: _t->current_frame_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->current_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 3: _t->fps_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 4: _t->total_time_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 5: _t->total_frames_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->video_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 7: _t->mask_frame_ready((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 8: _t->tail_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->video_player_state_changed((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->on_seek_frame((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->on_reset_button_clicked(); break;
        case 12: _t->on_skip_frames((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 13: _t->on_play_pause_button_clicked(); break;
        case 14: _t->on_playback_speed_changed((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 15: _t->on_pipette_button_clicked(); break;
        case 16: _t->on_rectangle_button_clicked(); break;
        case 17: _t->on_tail_changed((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->on_show_all_button_clicked(); break;
        case 19: _t->on_mask_to_video_player((*reinterpret_cast<std::add_pointer_t<QImage>>(_a[1]))); break;
        case 20: _t->on_coordinates_ready((*reinterpret_cast<std::add_pointer_t<QList<QPointF>>>(_a[1]))); break;
        case 21: _t->on_video_path_changed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 22: _t->on_mask_settings_changed((*reinterpret_cast<std::add_pointer_t<MaskConfig>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(int , int )>(_a, &VideoPlayer::coordinates_requested, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(int )>(_a, &VideoPlayer::current_frame_changed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(double )>(_a, &VideoPlayer::current_time_changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(double )>(_a, &VideoPlayer::fps_changed, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(double )>(_a, &VideoPlayer::total_time_changed, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(int )>(_a, &VideoPlayer::total_frames_changed, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(const QImage & )>(_a, &VideoPlayer::video_frame_ready, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(const QImage & )>(_a, &VideoPlayer::mask_frame_ready, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(int )>(_a, &VideoPlayer::tail_changed, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (VideoPlayer::*)(bool )>(_a, &VideoPlayer::video_player_state_changed, 9))
            return;
    }
}

const QMetaObject *VideoPlayer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *VideoPlayer::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11VideoPlayerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int VideoPlayer::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 23)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 23;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 23)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 23;
    }
    return _id;
}

// SIGNAL 0
void VideoPlayer::coordinates_requested(int _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2);
}

// SIGNAL 1
void VideoPlayer::current_frame_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void VideoPlayer::current_time_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void VideoPlayer::fps_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void VideoPlayer::total_time_changed(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void VideoPlayer::total_frames_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void VideoPlayer::video_frame_ready(const QImage & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void VideoPlayer::mask_frame_ready(const QImage & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void VideoPlayer::tail_changed(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void VideoPlayer::video_player_state_changed(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}
QT_WARNING_POP

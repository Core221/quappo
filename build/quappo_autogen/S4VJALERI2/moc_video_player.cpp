/****************************************************************************
** Meta object code from reading C++ file 'video_player.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../include/quappo/video_player.hpp"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'video_player.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_VideoPlayer_t {
    uint offsetsAndSizes[70];
    char stringdata0[12];
    char stringdata1[22];
    char stringdata2[1];
    char stringdata3[14];
    char stringdata4[12];
    char stringdata5[22];
    char stringdata6[6];
    char stringdata7[21];
    char stringdata8[12];
    char stringdata9[19];
    char stringdata10[21];
    char stringdata11[18];
    char stringdata12[6];
    char stringdata13[17];
    char stringdata14[13];
    char stringdata15[27];
    char stringdata16[6];
    char stringdata17[14];
    char stringdata18[24];
    char stringdata19[15];
    char stringdata20[29];
    char stringdata21[26];
    char stringdata22[26];
    char stringdata23[28];
    char stringdata24[16];
    char stringdata25[27];
    char stringdata26[24];
    char stringdata27[21];
    char stringdata28[15];
    char stringdata29[12];
    char stringdata30[22];
    char stringdata31[5];
    char stringdata32[25];
    char stringdata33[11];
    char stringdata34[7];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_VideoPlayer_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_VideoPlayer_t qt_meta_stringdata_VideoPlayer = {
    {
        QT_MOC_LITERAL(0, 11),  // "VideoPlayer"
        QT_MOC_LITERAL(12, 21),  // "coordinates_requested"
        QT_MOC_LITERAL(34, 0),  // ""
        QT_MOC_LITERAL(35, 13),  // "current_frame"
        QT_MOC_LITERAL(49, 11),  // "tail_length"
        QT_MOC_LITERAL(61, 21),  // "current_frame_changed"
        QT_MOC_LITERAL(83, 5),  // "value"
        QT_MOC_LITERAL(89, 20),  // "current_time_changed"
        QT_MOC_LITERAL(110, 11),  // "fps_changed"
        QT_MOC_LITERAL(122, 18),  // "total_time_changed"
        QT_MOC_LITERAL(141, 20),  // "total_frames_changed"
        QT_MOC_LITERAL(162, 17),  // "video_frame_ready"
        QT_MOC_LITERAL(180, 5),  // "image"
        QT_MOC_LITERAL(186, 16),  // "mask_frame_ready"
        QT_MOC_LITERAL(203, 12),  // "tail_changed"
        QT_MOC_LITERAL(216, 26),  // "video_player_state_changed"
        QT_MOC_LITERAL(243, 5),  // "state"
        QT_MOC_LITERAL(249, 13),  // "on_seek_frame"
        QT_MOC_LITERAL(263, 23),  // "on_reset_button_clicked"
        QT_MOC_LITERAL(287, 14),  // "on_skip_frames"
        QT_MOC_LITERAL(302, 28),  // "on_play_pause_button_clicked"
        QT_MOC_LITERAL(331, 25),  // "on_playback_speed_changed"
        QT_MOC_LITERAL(357, 25),  // "on_pipette_button_clicked"
        QT_MOC_LITERAL(383, 27),  // "on_rectangle_button_clicked"
        QT_MOC_LITERAL(411, 15),  // "on_tail_changed"
        QT_MOC_LITERAL(427, 26),  // "on_show_all_button_clicked"
        QT_MOC_LITERAL(454, 23),  // "on_mask_to_video_player"
        QT_MOC_LITERAL(478, 20),  // "on_coordinates_ready"
        QT_MOC_LITERAL(499, 14),  // "QList<QPointF>"
        QT_MOC_LITERAL(514, 11),  // "coordinates"
        QT_MOC_LITERAL(526, 21),  // "on_video_path_changed"
        QT_MOC_LITERAL(548, 4),  // "text"
        QT_MOC_LITERAL(553, 24),  // "on_mask_settings_changed"
        QT_MOC_LITERAL(578, 10),  // "MaskConfig"
        QT_MOC_LITERAL(589, 6)   // "config"
    },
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
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_VideoPlayer[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      23,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      10,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,  152,    2, 0x06,    1 /* Public */,
       5,    1,  157,    2, 0x06,    4 /* Public */,
       7,    1,  160,    2, 0x06,    6 /* Public */,
       8,    1,  163,    2, 0x06,    8 /* Public */,
       9,    1,  166,    2, 0x06,   10 /* Public */,
      10,    1,  169,    2, 0x06,   12 /* Public */,
      11,    1,  172,    2, 0x06,   14 /* Public */,
      13,    1,  175,    2, 0x06,   16 /* Public */,
      14,    1,  178,    2, 0x06,   18 /* Public */,
      15,    1,  181,    2, 0x06,   20 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      17,    1,  184,    2, 0x0a,   22 /* Public */,
      18,    0,  187,    2, 0x0a,   24 /* Public */,
      19,    1,  188,    2, 0x0a,   25 /* Public */,
      20,    0,  191,    2, 0x0a,   27 /* Public */,
      21,    1,  192,    2, 0x0a,   28 /* Public */,
      22,    0,  195,    2, 0x0a,   30 /* Public */,
      23,    0,  196,    2, 0x0a,   31 /* Public */,
      24,    1,  197,    2, 0x0a,   32 /* Public */,
      25,    0,  200,    2, 0x0a,   34 /* Public */,
      26,    1,  201,    2, 0x0a,   35 /* Public */,
      27,    1,  204,    2, 0x0a,   37 /* Public */,
      30,    1,  207,    2, 0x0a,   39 /* Public */,
      32,    1,  210,    2, 0x0a,   41 /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    3,    4,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Double,    6,
    QMetaType::Void, QMetaType::Double,    6,
    QMetaType::Void, QMetaType::Double,    6,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::QImage,   12,
    QMetaType::Void, QMetaType::QImage,   12,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Bool,   16,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,    6,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QImage,   12,
    QMetaType::Void, 0x80000000 | 28,   29,
    QMetaType::Void, QMetaType::QString,   31,
    QMetaType::Void, 0x80000000 | 33,   34,

       0        // eod
};

Q_CONSTINIT const QMetaObject VideoPlayer::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_VideoPlayer.offsetsAndSizes,
    qt_meta_data_VideoPlayer,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_VideoPlayer_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<VideoPlayer, std::true_type>,
        // method 'coordinates_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'current_frame_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'current_time_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'fps_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'total_time_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'total_frames_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'video_frame_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'mask_frame_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'tail_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'video_player_state_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'on_seek_frame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_reset_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_skip_frames'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_play_pause_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_playback_speed_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'on_pipette_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_rectangle_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_tail_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'on_show_all_button_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_mask_to_video_player'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'on_coordinates_ready'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVector<QPointF> &, std::false_type>,
        // method 'on_video_path_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'on_mask_settings_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const MaskConfig &, std::false_type>
    >,
    nullptr
} };

void VideoPlayer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<VideoPlayer *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->coordinates_requested((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 1: _t->current_frame_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->current_time_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 3: _t->fps_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 4: _t->total_time_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 5: _t->total_frames_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->video_frame_ready((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 7: _t->mask_frame_ready((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 8: _t->tail_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->video_player_state_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->on_seek_frame((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->on_reset_button_clicked(); break;
        case 12: _t->on_skip_frames((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 13: _t->on_play_pause_button_clicked(); break;
        case 14: _t->on_playback_speed_changed((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 15: _t->on_pipette_button_clicked(); break;
        case 16: _t->on_rectangle_button_clicked(); break;
        case 17: _t->on_tail_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->on_show_all_button_clicked(); break;
        case 19: _t->on_mask_to_video_player((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 20: _t->on_coordinates_ready((*reinterpret_cast< std::add_pointer_t<QList<QPointF>>>(_a[1]))); break;
        case 21: _t->on_video_path_changed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 22: _t->on_mask_settings_changed((*reinterpret_cast< std::add_pointer_t<MaskConfig>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 20:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<QPointF> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (VideoPlayer::*)(int , int );
            if (_t _q_method = &VideoPlayer::coordinates_requested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(int );
            if (_t _q_method = &VideoPlayer::current_frame_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(double );
            if (_t _q_method = &VideoPlayer::current_time_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(double );
            if (_t _q_method = &VideoPlayer::fps_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(double );
            if (_t _q_method = &VideoPlayer::total_time_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(int );
            if (_t _q_method = &VideoPlayer::total_frames_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(const QImage & );
            if (_t _q_method = &VideoPlayer::video_frame_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(const QImage & );
            if (_t _q_method = &VideoPlayer::mask_frame_ready; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(int );
            if (_t _q_method = &VideoPlayer::tail_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (VideoPlayer::*)(bool );
            if (_t _q_method = &VideoPlayer::video_player_state_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 9;
                return;
            }
        }
    }
}

const QMetaObject *VideoPlayer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *VideoPlayer::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_VideoPlayer.stringdata0))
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
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 23)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 23;
    }
    return _id;
}

// SIGNAL 0
void VideoPlayer::coordinates_requested(int _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void VideoPlayer::current_frame_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void VideoPlayer::current_time_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void VideoPlayer::fps_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void VideoPlayer::total_time_changed(double _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void VideoPlayer::total_frames_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void VideoPlayer::video_frame_ready(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void VideoPlayer::mask_frame_ready(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void VideoPlayer::tail_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void VideoPlayer::video_player_state_changed(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

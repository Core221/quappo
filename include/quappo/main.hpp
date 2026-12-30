#pragma once

#include <QObject>

#include "quappo/gui/gui.hpp"
#include "quappo/mask/mask.hpp"
#include "quappo/mask/mask_config.hpp"
#include "quappo/table/table.hpp"
#include "quappo/tracker/tracker.hpp"
#include "quappo/video_player.hpp"

class Main : public QObject {
    Q_OBJECT

  public:
    explicit Main(QObject *parent = nullptr);
    ~Main() override;

  private:
    Gui *gui_;
    VideoPlayer *video_player_;
    Mask *mask_;
    MaskConfig mask_config_;
    Tracker *tracker_;
    Table *table_;

    void connect_gui_to_video_player();
    void connect_gui_to_mask();
    void connect_gui_to_tracker();
    void connect_gui_to_table();
    void connect_components();
};

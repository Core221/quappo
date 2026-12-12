
#include "quappo/gui/current_frame_delegate.hpp"

CurrentFrameDelegate::CurrentFrameDelegate(QObject *parent)
    : QStyledItemDelegate(parent), current_frame_(0) {}

void CurrentFrameDelegate::initStyleOption(QStyleOptionViewItem *option,
                                           const QModelIndex &index) const {
    QStyledItemDelegate::initStyleOption(option, index);

    if (index.row() == current_frame_) {
        // option->font.setBold(true);
    }
}

void CurrentFrameDelegate::set_current_frame_color(const QColor &color) {
    current_frame_color_ = color;
}

void CurrentFrameDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                 const QModelIndex &index) const {
    QStyledItemDelegate::paint(painter, option, index);

    const bool is_current = index.row() == current_frame_;
    const bool is_selected = option.state & QStyle::State_Selected;
    if (is_current && !is_selected) {
        painter->save();
        painter->fillRect(QRect(option.rect.left(), option.rect.top(), 5, option.rect.height()),
                          current_frame_color_);
        painter->restore();
    }
}

void CurrentFrameDelegate::set_current_frame(int frame) {
    current_frame_ = frame;
}

int CurrentFrameDelegate::get_current_frame() {
    return current_frame_;
}
#pragma once

#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>
#include <QModelIndex>
#include <QColor>
#include <QPainter>

class CurrentFrameDelegate : public QStyledItemDelegate
{
public:
    explicit CurrentFrameDelegate(QObject* parent = nullptr);

    void set_current_frame_color(const QColor& color);

    void set_current_frame(int frame);
    int get_current_frame();

protected:
    void initStyleOption( QStyleOptionViewItem* option, const QModelIndex& index) const override;
    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;

private:
    QColor current_frame_color_;
    int current_frame_;
};


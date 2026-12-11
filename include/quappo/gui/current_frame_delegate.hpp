#pragma once

#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>
#include <QModelIndex>

class CurrentFrameDelegate : public QStyledItemDelegate
{
public:
    explicit CurrentFrameDelegate(QObject* parent = nullptr);

    void set_current_frame(int frame);
    int get_current_frame();

protected:
    void initStyleOption( QStyleOptionViewItem* option, const QModelIndex& index) const override;

private:
    int current_frame_;
};


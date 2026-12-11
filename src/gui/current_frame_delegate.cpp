
#include "quappo/gui/current_frame_delegate.hpp"

CurrentFrameDelegate::CurrentFrameDelegate(QObject* parent): 
    QStyledItemDelegate(parent),
    current_frame_(0)
{
}



void CurrentFrameDelegate::initStyleOption(QStyleOptionViewItem* option,const QModelIndex& index) const
{
    QStyledItemDelegate::initStyleOption(option, index);

    if (index.row() == current_frame_)
    {
        option->font.setBold(true);
        //option->font.setPointSize(option->font.pointSize() + 2);
    }

    
}


void CurrentFrameDelegate::set_current_frame(int frame)
{
    current_frame_ = frame;
}

int CurrentFrameDelegate::get_current_frame()
{
    return current_frame_;
}
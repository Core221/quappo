#include "quappo/gui/editable_header.hpp"

#include <QLineEdit>
#include <QMouseEvent>
#include <QKeyEvent>

EditableHeader::EditableHeader(Qt::Orientation orientation, QWidget* parent)
    : QHeaderView(orientation, parent)
{
}

void EditableHeader::mouseDoubleClickEvent(QMouseEvent* event)
{
    const int section = logicalIndexAt(event->pos());

    if (section >= 2)
        start_editing(section);
}

void EditableHeader::start_editing(int section)
{
    if (editor_)
        finish_editing();

    editing_section_ = section;

    editor_ = new QLineEdit(this);
    editor_->setText(model()->headerData(section, Qt::Horizontal, Qt::DisplayRole).toString());
    editor_->selectAll();

    const int x = sectionViewportPosition(section);
    const int width = sectionSize(section);

    editor_->setGeometry(x, 0, width, height());
    editor_->show();
    editor_->setFocus();

    connect(editor_, &QLineEdit::returnPressed,
            this, &EditableHeader::finish_editing);
}

void EditableHeader::finish_editing()
{
    if (!editor_)
        return;

    const QString id = editor_->text();

    if (!id.isEmpty())
        emit sample_id_changed(editing_section_ - 2, id);

    editor_->deleteLater();
    editor_ = nullptr;
    editing_section_ = -1;
}

void EditableHeader::cancel_editing()
{
    if (!editor_)
        return;

    editor_->deleteLater();
    editor_ = nullptr;
    editing_section_ = -1;
}

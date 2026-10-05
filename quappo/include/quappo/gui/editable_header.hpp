#pragma once

#include <QHeaderView>

class QLineEdit;

class EditableHeader : public QHeaderView
{
    Q_OBJECT

public:
    explicit EditableHeader(Qt::Orientation orientation, QWidget* parent = nullptr);

signals:
    void sample_id_changed(int index, const QString& id);

protected:
    void mouseDoubleClickEvent(QMouseEvent* event) override;

private:
    void start_editing(int section);
    void finish_editing();
    void cancel_editing();

    QLineEdit* editor_ = nullptr;
    int editing_section_ = -1;
};

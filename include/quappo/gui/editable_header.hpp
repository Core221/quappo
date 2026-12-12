#pragma once

#include <QAction>
#include <QContextMenuEvent>
#include <QHeaderView>
#include <QMenu>


class QLineEdit;

class EditableHeader : public QHeaderView {
    Q_OBJECT

  public:
    explicit EditableHeader(Qt::Orientation orientation, QWidget *parent = nullptr);

  signals:
    void sample_id_changed(int index, const QString &id);
    void sample_added_changed(int index, bool place_right);
    void sample_removed_changed(int index);

  protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

  private:
    void start_editing(int section);
    void finish_editing();
    void cancel_editing();

    QLineEdit *editor_ = nullptr;
    int editing_section_ = -1;
};

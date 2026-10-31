#pragma once

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QColor>

class RangeSlider : public QWidget
{
    Q_OBJECT
    Q_ENUMS(RangeSliderTypes)
    

public:
    enum Option {
        NoHandle = 0x0,
        LeftHandle = 0x1,
        RightHandle = 0x2,
        DoubleHandles = LeftHandle | RightHandle
    };
    Q_DECLARE_FLAGS(Options, Option)
    Q_PROPERTY(QColor backgroundColorEnabled
           READ backgroundColorEnabled
           WRITE setBackgroundColorEnabled)

    Q_PROPERTY(QColor backgroundColorDisabled
            READ backgroundColorDisabled
            WRITE setBackgroundColorDisabled)

    Q_PROPERTY(QColor trackColor
           READ trackColor
           WRITE setTrackColor)

    Q_PROPERTY(QColor remainderColor
            READ remainderColor
            WRITE setRemainderColor)

    Q_PROPERTY(QColor handleColor
            READ handleColor
            WRITE setHandleColor)

    Q_PROPERTY(QColor handleBorderColor
            READ handleBorderColor
            WRITE setHandleBorderColor)

    Q_PROPERTY(QColor handleHoverColor
            READ handleHoverColor
            WRITE setHandleHoverColor)

    Q_PROPERTY(QColor handleHoverBorderColor
            READ handleHoverBorderColor
            WRITE setHandleHoverBorderColor)

    Q_PROPERTY(QColor handlePressedColor
            READ handlePressedColor
            WRITE setHandlePressedColor)

    Q_PROPERTY(QColor handlePressedBorderColor
            READ handlePressedBorderColor
            WRITE setHandlePressedBorderColor)

    Q_PROPERTY(int trackHeight
            READ trackHeight
            WRITE setTrackHeight)

    Q_PROPERTY(int trackRadius
            READ trackRadius
            WRITE setTrackRadius)

    Q_PROPERTY(int handleSize
            READ handleSize
            WRITE setHandleSize)

    Q_PROPERTY(int handleRadius
            READ handleRadius
            WRITE setHandleRadius)

    RangeSlider( QWidget* aParent = Q_NULLPTR);
    RangeSlider( Qt::Orientation ori, Options t = DoubleHandles, QWidget* aParent = Q_NULLPTR);

    QSize minimumSizeHint() const override;

    int GetMinimun() const;
    void SetMinimum(int aMinimum);

    int GetMaximun() const;
    void SetMaximum(int aMaximum);

    int GetLowerValue() const;
    void SetLowerValue(int aLowerValue);

    int GetUpperValue() const;
    void SetUpperValue(int aUpperValue);

    void SetRange(int aMinimum, int aMaximum);
    
    void setOrientation(Qt::Orientation orientation);
    Qt::Orientation getOrientation() const;

    QColor backgroundColorEnabled() const;
    void setBackgroundColorEnabled(const QColor& color);

    QColor backgroundColorDisabled() const;
    void setBackgroundColorDisabled(const QColor& color);

    QColor trackColor() const;
    void setTrackColor(const QColor& color);

    QColor remainderColor() const;
    void setRemainderColor(const QColor& color);

    QColor handleColor() const;
    void setHandleColor(const QColor& color);

    QColor handleBorderColor() const;
    void setHandleBorderColor(const QColor& color);

    QColor handleHoverColor() const;
    void setHandleHoverColor(const QColor& color);

    QColor handleHoverBorderColor() const;
    void setHandleHoverBorderColor(const QColor& color);

    QColor handlePressedColor() const;
    void setHandlePressedColor(const QColor& color);

    QColor handlePressedBorderColor() const;
    void setHandlePressedBorderColor(const QColor& color);

    int trackHeight() const;
    void setTrackHeight(int height);

    int trackRadius() const;
    void setTrackRadius(int radius);

    int handleSize() const;
    void setHandleSize(int size);

    int handleRadius() const;
    void setHandleRadius(int radius);

protected:
    void paintEvent(QPaintEvent* aEvent) override;
    void mousePressEvent(QMouseEvent* aEvent) override;
    void mouseMoveEvent(QMouseEvent* aEvent) override;
    void mouseReleaseEvent(QMouseEvent* aEvent) override;
    void changeEvent(QEvent* aEvent) override;

    QRectF firstHandleRect() const;
    QRectF secondHandleRect() const;
    QRectF handleRect(int aValue) const;

signals:
    void lowerValueChanged(int aLowerValue);
    void upperValueChanged(int aUpperValue);
    void rangeChanged(int aMin, int aMax);

public slots:
    void setLowerValue(int aLowerValue);
    void setUpperValue(int aUpperValue);
    void setMinimum(int aMinimum);
    void setMaximum(int aMaximum);

private:
    Q_DISABLE_COPY(RangeSlider)
    float currentPercentage();
    int validLength() const;

    int mMinimum;
    int mMaximum;
    int mLowerValue;
    int mUpperValue;
    bool mFirstHandlePressed;
    bool mSecondHandlePressed;
    int mInterval;
    int mDelta;
    QColor mBackgroudColorEnabled;
    QColor mBackgroudColorDisabled;
    QColor mBackgroudColor;
    Qt::Orientation orientation;
    Options type;
    QColor mTrackColor;
    QColor mRemainderColor;

    QColor mHandleColor;
    QColor mHandleBorderColor;

    QColor mHandleHoverColor;
    QColor mHandleHoverBorderColor;

    QColor mHandlePressedColor;
    QColor mHandlePressedBorderColor;

    int mTrackHeight;
    int mTrackRadius;
    int mHandleSize;
    int mHandleRadius;
    
};

Q_DECLARE_OPERATORS_FOR_FLAGS(RangeSlider::Options)
#ifndef QCUSTOMPLOT_H
#define QCUSTOMPLOT_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QTimer>
#include <QVector>
#include <QPointF>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QColor>
#include <QRect>
#include <QDebug>

class QCPGraph;
class QCPAxis;
class QCPLegend;

// 简化的QCustomPlot类
class QCustomPlot : public QWidget
{
    Q_OBJECT

public:
    enum Interaction {
        iRangeDrag = 0x001,
        iRangeZoom = 0x002,
        iMultiSelect = 0x004,
        iSelectPlottables = 0x008,
        iSelectAxes = 0x010,
        iSelectLegend = 0x020,
        iSelectItems = 0x040,
        iSelectOther = 0x080
    };
    Q_DECLARE_FLAGS(Interactions, Interaction)

    explicit QCustomPlot(QWidget *parent = nullptr);
    ~QCustomPlot();

    // 图形管理
    QCPGraph* addGraph(QCPAxis *keyAxis = nullptr, QCPAxis *valueAxis = nullptr);
    QCPGraph* graph(int index) const;
    int graphCount() const;

    // 坐标轴
    QCPAxis *xAxis;
    QCPAxis *yAxis;
    QCPAxis *xAxis2;
    QCPAxis *yAxis2;

    // 图例
    QCPLegend *legend;

    // 交互设置
    void setInteractions(const Interactions &interactions);
    Interactions interactions() const;
    
    // 背景设置
    void setBackground(const QBrush &brush);
    void setBackground(const QColor &color);
    void setBackground(const QPixmap &pixmap);

public slots:
    void replot();
    void rescaleAxes();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    QVector<QCPGraph*> mGraphs;
    Interactions mInteractions;
    bool mDragging;
    QPoint mDragStart;
    double mXRange, mYRange;
    double mXMin, mXMax, mYMin, mYMax;
    QBrush mBackgroundBrush;

    void updateAxesRanges();
    void drawBackground(QPainter *painter);
    void drawAxes(QPainter *painter);
    void drawGraphs(QPainter *painter);
    void drawLegend(QPainter *painter);
    
    friend class QCPAxis;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QCustomPlot::Interactions)

// 坐标轴类
class QCPAxis : public QObject
{

public:
    enum AlignmentFlag {
        AlignLeft = 0x01,
        AlignRight = 0x02,
        AlignTop = 0x04,
        AlignBottom = 0x08
    };

    explicit QCPAxis(QCustomPlot *parentPlot, Qt::Alignment alignment);

    void setRange(double lower, double upper, Qt::AlignmentFlag align = Qt::AlignCenter);
    void setLabel(const QString &str);
    QString label() const;

    double range() const { return mRangeUpper - mRangeLower; }
    double rangeLower() const { return mRangeLower; }
    double rangeUpper() const { return mRangeUpper; }

private:
    QCustomPlot *mParentPlot;
    Qt::Alignment mAlignment;
    double mRangeLower, mRangeUpper;
    QString mLabel;

    friend class QCustomPlot;
};

// 图形类
class QCPGraph : public QObject
{

public:
    explicit QCPGraph(QCPAxis *keyAxis, QCPAxis *valueAxis);

    void addData(double key, double value);
    void setData(const QVector<double> &keys, const QVector<double> &values);
    void clearData();

    void setPen(const QPen &pen);
    QPen pen() const { return mPen; }

    void setName(const QString &name);
    QString name() const { return mName; }

    void setBrush(const QBrush &brush);
    QBrush brush() const { return mBrush; }

    void setVisible(bool visible);
    bool visible() const { return mVisible; }

    int dataCount() const { return mDataKeys.size(); }
    void getKeyValueRange(double &keyMin, double &keyMax, double &valueMin, double &valueMax) const;

private:
    QCPAxis *mKeyAxis, *mValueAxis;
    QVector<double> mDataKeys, mDataValues;
    QPen mPen;
    QBrush mBrush;
    QString mName;
    bool mVisible;

    friend class QCustomPlot;
};

// 图例类
class QCPLegend : public QObject
{

public:
    explicit QCPLegend(QCustomPlot *parentPlot);

    void setVisible(bool visible);
    bool visible() const { return mVisible; }

    void setFont(const QFont &font);
    QFont font() const { return mFont; }

private:
    QCustomPlot *mParentPlot;
    bool mVisible;
    QFont mFont;

    friend class QCustomPlot;
};

#endif // QCUSTOMPLOT_H

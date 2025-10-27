#include "qcustomplot.h"
#include <QtMath>
#include <QApplication>

// QCustomPlot 实现
QCustomPlot::QCustomPlot(QWidget *parent)
    : QWidget(parent)
    , mInteractions(iRangeDrag | iRangeZoom)
    , mDragging(false)
    , mXRange(10.0)
    , mYRange(100.0)
    , mXMin(0.0)
    , mXMax(10.0)
    , mYMin(0.0)
    , mYMax(100.0)
    , mBackgroundBrush(Qt::white)
{
    setMinimumSize(400, 300);
    setAttribute(Qt::WA_OpaquePaintEvent, true);
    setMouseTracking(true);

    // 创建坐标轴
    xAxis = new QCPAxis(this, Qt::AlignBottom);
    yAxis = new QCPAxis(this, Qt::AlignLeft);
    xAxis2 = new QCPAxis(this, Qt::AlignTop);
    yAxis2 = new QCPAxis(this, Qt::AlignRight);

    // 创建图例
    legend = new QCPLegend(this);

    // 设置默认范围
    xAxis->setRange(0, 10);
    yAxis->setRange(0, 100);
}

QCustomPlot::~QCustomPlot()
{
    qDeleteAll(mGraphs);
}

QCPGraph* QCustomPlot::addGraph(QCPAxis *keyAxis, QCPAxis *valueAxis)
{
    if (!keyAxis) keyAxis = xAxis;
    if (!valueAxis) valueAxis = yAxis;

    QCPGraph *graph = new QCPGraph(keyAxis, valueAxis);
    mGraphs.append(graph);
    
    // 设置默认颜色
    static QColor colors[] = {Qt::red, Qt::green, Qt::blue, Qt::cyan, Qt::magenta, Qt::yellow};
    int colorIndex = mGraphs.size() % 6;
    graph->setPen(QPen(colors[colorIndex], 2));
    
    return graph;
}

QCPGraph* QCustomPlot::graph(int index) const
{
    if (index >= 0 && index < mGraphs.size())
        return mGraphs[index];
    return nullptr;
}

int QCustomPlot::graphCount() const
{
    return mGraphs.size();
}

void QCustomPlot::setInteractions(const Interactions &interactions)
{
    mInteractions = interactions;
}

QCustomPlot::Interactions QCustomPlot::interactions() const
{
    return mInteractions;
}

void QCustomPlot::setBackground(const QBrush &brush)
{
    mBackgroundBrush = brush;
    update();
}

void QCustomPlot::setBackground(const QColor &color)
{
    setBackground(QBrush(color));
}

void QCustomPlot::setBackground(const QPixmap &pixmap)
{
    setBackground(QBrush(pixmap));
}

void QCustomPlot::replot()
{
    update();
}

void QCustomPlot::rescaleAxes()
{
    if (mGraphs.isEmpty()) return;

    double keyMin = 1e10, keyMax = -1e10;
    double valueMin = 1e10, valueMax = -1e10;

    foreach (QCPGraph *graph, mGraphs) {
        double gKeyMin, gKeyMax, gValueMin, gValueMax;
        graph->getKeyValueRange(gKeyMin, gKeyMax, gValueMin, gValueMax);
        
        if (gKeyMin < keyMin) keyMin = gKeyMin;
        if (gKeyMax > keyMax) keyMax = gKeyMax;
        if (gValueMin < valueMin) valueMin = gValueMin;
        if (gValueMax > valueMax) valueMax = gValueMax;
    }

    if (keyMin < keyMax) {
        mXMin = keyMin;
        mXMax = keyMax;
        mXRange = keyMax - keyMin;
    }
    
    if (valueMin < valueMax) {
        mYMin = valueMin;
        mYMax = valueMax;
        mYRange = valueMax - valueMin;
    }
}

void QCustomPlot::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawBackground(&painter);
    drawAxes(&painter);
    drawGraphs(&painter);
    if (legend->visible()) {
        drawLegend(&painter);
    }
}

void QCustomPlot::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && (mInteractions & iRangeDrag)) {
        mDragging = true;
        mDragStart = event->pos();
    }
}

void QCustomPlot::mouseMoveEvent(QMouseEvent *event)
{
    if (mDragging && (mInteractions & iRangeDrag)) {
        QPoint delta = event->pos() - mDragStart;
        
        // 计算拖拽距离对应的数据范围变化
        double xDelta = -delta.x() * mXRange / width();
        double yDelta = delta.y() * mYRange / height();
        
        mXMin += xDelta;
        mXMax += xDelta;
        mYMin += yDelta;
        mYMax += yDelta;
        
        mDragStart = event->pos();
        update();
    }
}

void QCustomPlot::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        mDragging = false;
    }
}

void QCustomPlot::wheelEvent(QWheelEvent *event)
{
    if (mInteractions & iRangeZoom) {
        double factor = event->angleDelta().y() > 0 ? 0.9 : 1.1;
        
        double xCenter = mXMin + mXRange * 0.5;
        double yCenter = mYMin + mYRange * 0.5;
        
        mXRange *= factor;
        mYRange *= factor;
        
        mXMin = xCenter - mXRange * 0.5;
        mXMax = xCenter + mXRange * 0.5;
        mYMin = yCenter - mYRange * 0.5;
        mYMax = yCenter + mYRange * 0.5;
        
        update();
    }
}

void QCustomPlot::drawBackground(QPainter *painter)
{
    painter->fillRect(rect(), mBackgroundBrush);
    
    // 绘制网格（适应深色背景）
    painter->setPen(QPen(QColor(255, 255, 255, 80), 1, Qt::DotLine));
    
    // 垂直网格线
    for (int i = 1; i < 10; ++i) {
        int x = width() * i / 10;
        painter->drawLine(x, 0, x, height());
    }
    
    // 水平网格线
    for (int i = 1; i < 10; ++i) {
        int y = height() * i / 10;
        painter->drawLine(0, y, width(), y);
    }
}

void QCustomPlot::drawAxes(QPainter *painter)
{
    painter->setPen(QPen(Qt::white, 2));
    
    // 绘制坐标轴
    painter->drawLine(0, height(), width(), height()); // X轴
    painter->drawLine(0, 0, 0, height()); // Y轴
    
    // 绘制刻度和标签
    painter->setPen(QPen(Qt::white, 1));
    painter->setFont(QFont("Arial", 8));
    
    // X轴刻度和时间标签
    for (int i = 0; i <= 10; ++i) {
        int x = width() * i / 10;
        painter->drawLine(x, height() - 5, x, height());
        
        double value = mXMin + (mXMax - mXMin) * i / 10.0;
        QString text = QString::number(value, 'f', 1) + "s";
        
        // 绘制文字背景
        QRect textRect = painter->fontMetrics().boundingRect(text);
        textRect.moveCenter(QPoint(x, height() - 15));
        painter->fillRect(textRect.adjusted(-2, -1, 2, 1), QColor(0x18, 0x24, 0x42, 180));
        
        // 绘制文字
        painter->drawText(x - 15, height() - 15, text);
    }
    
    // Y轴刻度和单位标签
    for (int i = 0; i <= 10; ++i) {
        int y = height() - height() * i / 10;
        painter->drawLine(0, y, 5, y);  // 改为向右绘制刻度线
        
        double value = mYMin + (mYMax - mYMin) * i / 10.0;
        QString text = QString::number(value, 'f', 0) + "%";
        
        // 绘制文字背景
        QRect textRect = painter->fontMetrics().boundingRect(text);
        textRect.moveCenter(QPoint(25, y));
        painter->fillRect(textRect.adjusted(-2, -1, 2, 1), QColor(0x18, 0x24, 0x42, 180));
        
        // 绘制文字
        painter->drawText(10, y + 5, text);
    }
    
    // 绘制坐标轴标签（在图表内部）
    painter->setFont(QFont("Arial", 10, QFont::Bold));
    painter->setPen(QPen(Qt::white, 1));
    
    // X轴标签（在图表底部内侧）
    QString xLabel = "时间 (秒)";
    QRect xLabelRect = painter->fontMetrics().boundingRect(xLabel);
    xLabelRect.moveCenter(QPoint(width()/2, height() - 30));
    painter->fillRect(xLabelRect.adjusted(-5, -2, 5, 2), QColor(0x18, 0x24, 0x42, 200));
    painter->drawText(width()/2 - 30, height() - 30, xLabel);
    
    // Y轴标签（在图表左侧内侧，垂直显示）
    painter->save();
    painter->translate(30, height()/2);
    painter->rotate(-90);
    QString yLabel = "数值 (%)";
    QRect yLabelRect = painter->fontMetrics().boundingRect(yLabel);
    yLabelRect.moveCenter(QPoint(0, 0));
    painter->fillRect(yLabelRect.adjusted(-5, -2, 5, 2), QColor(0x18, 0x24, 0x42, 200));
    painter->drawText(-40, 0, yLabel);
    painter->restore();
}

void QCustomPlot::drawGraphs(QPainter *painter)
{
    foreach (QCPGraph *graph, mGraphs) {
        if (graph->dataCount() < 2 || !graph->visible()) continue;
        
        painter->setPen(graph->pen());
        
        QVector<QPointF> points;
        for (int i = 0; i < graph->dataCount(); ++i) {
            double key = graph->mDataKeys[i];
            double value = graph->mDataValues[i];
            
            // 转换为屏幕坐标
            double x = (key - mXMin) / mXRange * width();
            double y = height() - (value - mYMin) / mYRange * height();
            
            points.append(QPointF(x, y));
        }
        
        // 绘制折线
        for (int i = 1; i < points.size(); ++i) {
            painter->drawLine(points[i-1], points[i]);
        }
        
        // 绘制数据点
        painter->setBrush(graph->pen().color());
        foreach (const QPointF &point, points) {
            painter->drawEllipse(point, 3, 3);
        }
    }
}

void QCustomPlot::drawLegend(QPainter *painter)
{
    if (mGraphs.isEmpty()) return;
    
    int legendWidth = 120;
    int legendHeight = mGraphs.size() * 25 + 10;
    int legendX = width() - legendWidth - 10;
    int legendY = 10;
    
    // 绘制图例背景（深色主题）
    painter->fillRect(legendX, legendY, legendWidth, legendHeight, QColor(24, 36, 66, 200));
    painter->setPen(QPen(Qt::white, 1));
    painter->drawRect(legendX, legendY, legendWidth, legendHeight);
    
    // 绘制图例项
    painter->setFont(legend->font());
    int visibleIndex = 0;
    for (int i = 0; i < mGraphs.size(); ++i) {
        QCPGraph *graph = mGraphs[i];
        if (!graph->visible()) continue;
        
        int itemY = legendY + 15 + visibleIndex * 25;
        
        // 绘制颜色线
        painter->setPen(QPen(graph->pen().color(), 3));
        painter->drawLine(legendX + 10, itemY, legendX + 30, itemY);
        
        // 绘制文字（白色字体适应深色背景）
        painter->setPen(QPen(Qt::white, 1));
        painter->drawText(legendX + 35, itemY + 5, graph->name());
        
        visibleIndex++;
    }
}

// QCPAxis 实现
QCPAxis::QCPAxis(QCustomPlot *parentPlot, Qt::Alignment alignment)
    : QObject(parentPlot)
    , mParentPlot(parentPlot)
    , mAlignment(alignment)
    , mRangeLower(0.0)
    , mRangeUpper(10.0)
{
}

void QCPAxis::setRange(double lower, double upper, Qt::AlignmentFlag align)
{
    Q_UNUSED(align)
    mRangeLower = lower;
    mRangeUpper = upper;
    
    if (mAlignment & Qt::AlignBottom || mAlignment & Qt::AlignTop) {
        mParentPlot->mXMin = lower;
        mParentPlot->mXMax = upper;
        mParentPlot->mXRange = upper - lower;
    } else {
        mParentPlot->mYMin = lower;
        mParentPlot->mYMax = upper;
        mParentPlot->mYRange = upper - lower;
    }
}

void QCPAxis::setLabel(const QString &str)
{
    mLabel = str;
}

QString QCPAxis::label() const
{
    return mLabel;
}

// QCPGraph 实现
QCPGraph::QCPGraph(QCPAxis *keyAxis, QCPAxis *valueAxis)
    : QObject(keyAxis)
    , mKeyAxis(keyAxis)
    , mValueAxis(valueAxis)
    , mPen(QPen(Qt::blue, 2))
    , mBrush(Qt::NoBrush)
    , mVisible(true)
{
}

void QCPGraph::addData(double key, double value)
{
    mDataKeys.append(key);
    mDataValues.append(value);
}

void QCPGraph::setData(const QVector<double> &keys, const QVector<double> &values)
{
    mDataKeys = keys;
    mDataValues = values;
}

void QCPGraph::clearData()
{
    mDataKeys.clear();
    mDataValues.clear();
}

void QCPGraph::setPen(const QPen &pen)
{
    mPen = pen;
}

void QCPGraph::setName(const QString &name)
{
    mName = name;
}

void QCPGraph::setBrush(const QBrush &brush)
{
    mBrush = brush;
}

void QCPGraph::setVisible(bool visible)
{
    mVisible = visible;
}

void QCPGraph::getKeyValueRange(double &keyMin, double &keyMax, double &valueMin, double &valueMax) const
{
    if (mDataKeys.isEmpty()) {
        keyMin = keyMax = valueMin = valueMax = 0;
        return;
    }
    
    keyMin = keyMax = mDataKeys.first();
    valueMin = valueMax = mDataValues.first();
    
    for (int i = 1; i < mDataKeys.size(); ++i) {
        if (mDataKeys[i] < keyMin) keyMin = mDataKeys[i];
        if (mDataKeys[i] > keyMax) keyMax = mDataKeys[i];
        if (mDataValues[i] < valueMin) valueMin = mDataValues[i];
        if (mDataValues[i] > valueMax) valueMax = mDataValues[i];
    }
}

// QCPLegend 实现
QCPLegend::QCPLegend(QCustomPlot *parentPlot)
    : QObject(parentPlot)
    , mParentPlot(parentPlot)
    , mVisible(false)
    , mFont("Arial", 9)
{
}

void QCPLegend::setVisible(bool visible)
{
    mVisible = visible;
}

void QCPLegend::setFont(const QFont &font)
{
    mFont = font;
}


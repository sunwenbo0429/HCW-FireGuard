#ifndef JDTMYPUSHBUTTON_H
#define JDTMYPUSHBUTTON_H

#include <QObject>
#include <QWidget>
#include <QPushButton>
#include <QPainter>
#include <QTimer>
#include <QEvent>
#include <QDebug>

class JdtMyPushButton : public QPushButton
{
    Q_OBJECT
public:
    explicit JdtMyPushButton(QWidget *parent = nullptr);

    // 添加设置大小的函数
    void setSwitchSize(int width, int height);
    
    // 添加程序控制开关状态的方法
    void setRight();  // 设置开关到右侧（开启状态）
    void setLeft();   // 设置开关到左侧（关闭状态）

    int Move_Pos_X; //内圆滑动过程中圆心的移动X坐标
    int Move_Pos_Y; //内圆滑动过程中圆心的移动Y坐标 实际Y坐标保持不变
    int Event_Flag=0;//定义一个事件标志位
    bool Move_Flag=false; //用于判断圆心是否进行滑动
    bool Right_Pos_Flag=false;//用于记录圆心按钮所在的位置 true表示按钮在右边
    bool Left_Pos_Flag=true; //用于记录圆心按钮所在的位置 true表示按钮在在左边
    QTimer *Move_Left_To_Right_Timer;//滑动进度条从左向右的运动的定时器
    QTimer *Move_Right_To_Left_Timer;//滑动进度条从右边向左运动的定时器
    QColor BackgrdColor=QColor(0,0,0);
    int Width=60;  // 默认宽度
    int Height=30; // 默认高度

    void paintEvent(QPaintEvent *);
    void drawBorderOut(QPainter *painter);//进度条的外轮廓
    void drawBorderInLeft(QPainter *painter);
    void drawBorderInRight(QPainter *painter);
    void drawCircleLeftBig(QPainter *painter);
    void drawCircleRightBig(QPainter *painter);
    void drawCircleLeft_To_RightMove(QPainter *painter);
    void drawCircleRight_To_LeftMove(QPainter *painter);
    bool event(QEvent *event);

signals:

};
#endif // JDTMYPUSHBUTTON_H

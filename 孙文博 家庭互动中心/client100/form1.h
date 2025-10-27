#ifndef FORM1_H
#define FORM1_H

#include <QWidget>
#include <QTimer>
#include <QDate>
#include <QMap>

namespace Ui {
class Form1;
}

class Form1 : public QWidget
{
    Q_OBJECT

public:
    explicit Form1(QWidget *parent = nullptr);
    ~Form1();

private slots:
    // 日程管理相关槽函数
    void onAddScheduleClicked();
    void onDeleteScheduleClicked();
    void onQueryScheduleClicked();
    void onUpdateScheduleClicked();
    void onDateSelectionChanged(int index);
    void onCalendarSelectionChanged(const QDate &date);

    // 时钟更新槽函数
    void updateTime();



private:
    Ui::Form1 *ui;
    QTimer *m_timer;  // 定时器，用于时钟更新
    QMap<QDate, QString> m_schedules;  // 存储日程数据

    // 初始化函数
    void initUI();
    void initDateComboBox();
    void initClock();
    void refreshMonthlySchedule();
    void updateComboBoxFromCalendar(const QDate &date);

};

#endif // FORM1_H

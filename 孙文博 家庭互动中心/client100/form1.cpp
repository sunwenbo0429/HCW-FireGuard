#include "form1.h"
#include "ui_form1.h"
#include <QDebug>
#include <QMessageBox>
#include <QDateTime>
#include <QTime>

Form1::Form1(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Form1),
    m_timer(nullptr)
{
    ui->setupUi(this);

    // 初始化界面和功能
    initUI();
    initDateComboBox();
    initClock();

    // 设置当前日期为默认选中
    QDate currentDate = QDate::currentDate();
    ui->calendarWidget->setSelectedDate(currentDate);
    updateComboBoxFromCalendar(currentDate);

    // 初始显示当月日程
    refreshMonthlySchedule();
}

Form1::~Form1()
{
    if (m_timer) {
        m_timer->stop();
        delete m_timer;
    }
    delete ui;
}

// 初始化界面样式和控件属性
void Form1::initUI()
{
    // 设置窗口为独立对话框
    setWindowTitle("日程管理");
    setWindowFlags(Qt::Dialog
                  | Qt::WindowTitleHint
                  | Qt::WindowSystemMenuHint
                  | Qt::WindowCloseButtonHint);

    // 设置按钮文本
    ui->pushButton->setText("添加");
    ui->pushButton_2->setText("删除");
    ui->pushButton_3->setText("查询");
    ui->pushButton_4->setText("更新");

    // 设置文本编辑区为只读
    ui->textEdit->setReadOnly(true);

    // 关联信号与槽
    connect(ui->pushButton, &QPushButton::clicked, this, &Form1::onAddScheduleClicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &Form1::onDeleteScheduleClicked);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &Form1::onQueryScheduleClicked);
    connect(ui->pushButton_4, &QPushButton::clicked, this, &Form1::onUpdateScheduleClicked);
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &Form1::onDateSelectionChanged);
    connect(ui->calendarWidget, &QCalendarWidget::clicked,
            this, &Form1::onCalendarSelectionChanged);
}

// 初始化日期下拉列表
void Form1::initDateComboBox()
{
    ui->comboBox->clear();

    QDate currentDate = QDate::currentDate();
    int year = currentDate.year();
    int month = currentDate.month();
    int daysInMonth = currentDate.daysInMonth();

    for (int day = 1; day <= daysInMonth; ++day) {
        QDate date(year, month, day);
        QString dateStr = date.toString("yyyy-MM-dd");
        QString dayOfWeek;

        switch (date.dayOfWeek()) {
            case 1: dayOfWeek="一"; break;
            case 2: dayOfWeek="二"; break;
            case 3: dayOfWeek="三"; break;
            case 4: dayOfWeek="四"; break;
            case 5: dayOfWeek="五"; break;
            case 6: dayOfWeek="六"; break;
            case 7: dayOfWeek="七"; break;
        }

        ui->comboBox->addItem(QString("%1 （%2）").arg(dateStr).arg(dayOfWeek), date);
    }
}

// 初始化LCD时钟
void Form1::initClock()
{
    // 配置LCD显示
    ui->lcdNumber->setDigitCount(19);  // 足够显示完整日期时间
    ui->lcdNumber->setMode(QLCDNumber::Dec);
    ui->lcdNumber->setSegmentStyle(QLCDNumber::Flat);
    ui->lcdNumber->setStyleSheet("background-color: #f0f0f0;");

    // 初始化定时器
    m_timer = new QTimer(this);
    m_timer->setInterval(1000);  // 每秒更新一次
    connect(m_timer, &QTimer::timeout, this, &Form1::updateTime);
    m_timer->start();

    // 立即更新一次时间
    updateTime();
}

// 更新LCD时钟显示
void Form1::updateTime()
{
    QDateTime current = QDateTime::currentDateTime();
    // 格式: 年-月-日 时:分:秒 星期
    QString timeStr = current.toString("yyyy-MM-dd HH:mm:ss dddd");
    ui->lcdNumber->display(timeStr);
}

// 刷新当月日程显示
void Form1::refreshMonthlySchedule()
{
    ui->textEdit->clear();

    QDate currentDate = QDate::currentDate();
    int year = currentDate.year();
    int month = currentDate.month();
    int daysInMonth = currentDate.daysInMonth();

    ui->textEdit->append(QString("===== %1年%2月日程安排 =====").arg(year).arg(month));
    ui->textEdit->append("");

    for (int day = 1; day <= daysInMonth; ++day) {
        QDate date(year, month, day);
        QString dayOfWeek;

        switch (date.dayOfWeek()) {
            case 1: dayOfWeek = "周一"; break;
            case 2: dayOfWeek = "周二"; break;
            case 3: dayOfWeek = "周三"; break;
            case 4: dayOfWeek = "周四"; break;
            case 5: dayOfWeek = "周五"; break;
            case 6: dayOfWeek = "周六"; break;
            case 7: dayOfWeek = "周日"; break;
        }

        QString dateStr = date.toString("yyyy-MM-dd");
        QString schedule = m_schedules.contains(date) ? m_schedules[date] : "无安排";

        ui->textEdit->append(QString("%1 （%2）: %3").arg(dateStr).arg(dayOfWeek).arg(schedule));
    }
}

// 同步日历和下拉列表的选择
void Form1::updateComboBoxFromCalendar(const QDate &date)
{
    int index = ui->comboBox->findData(date);
    if (index != -1) {
        ui->comboBox->setCurrentIndex(index);
    }
}

// 添加日程
void Form1::onAddScheduleClicked()
{
    QDate selectedDate = ui->comboBox->currentData().toDate();
    QString scheduleText = ui->lineEdit_2->text().trimmed();

    if (scheduleText.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入日程内容！");
        return;
    }

    if (m_schedules.contains(selectedDate)) {
        QMessageBox::information(this, "提示", "该日期已有日程，将更新为新内容");
    }

    m_schedules[selectedDate] = scheduleText;
    ui->lineEdit_2->clear();
    refreshMonthlySchedule();
    QMessageBox::information(this, "成功", "日程添加成功！");
}

// 删除日程
void Form1::onDeleteScheduleClicked()
{
    QDate selectedDate = ui->comboBox->currentData().toDate();

    if (!m_schedules.contains(selectedDate)) {
        QMessageBox::information(this, "提示", "该日期没有日程可删除");
        return;
    }

    m_schedules.remove(selectedDate);
    ui->lineEdit_2->clear();
    refreshMonthlySchedule();
    QMessageBox::information(this, "成功", "日程删除成功！");
}

// 查询日程
void Form1::onQueryScheduleClicked()
{
    QDate selectedDate = ui->comboBox->currentData().toDate();

    if (m_schedules.contains(selectedDate)) {
        ui->lineEdit_2->setText(m_schedules[selectedDate]);
        QMessageBox::information(this, "查询结果",
                                QString("%1 的日程：\n%2")
                                .arg(selectedDate.toString("yyyy-MM-dd"))
                                .arg(m_schedules[selectedDate]));
    } else {
        ui->lineEdit_2->clear();
        QMessageBox::information(this, "查询结果",
                                QString("%1 没有安排日程").arg(selectedDate.toString("yyyy-MM-dd")));
    }
}

// 更新日程
void Form1::onUpdateScheduleClicked()
{
    QDate selectedDate = ui->comboBox->currentData().toDate();
    QString newSchedule = ui->lineEdit_2->text().trimmed();

    if (newSchedule.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入新的日程内容！");
        return;
    }

    if (!m_schedules.contains(selectedDate)) {
        QMessageBox::information(this, "提示", "该日期没有日程，将创建新日程");
    }

    m_schedules[selectedDate] = newSchedule;
    refreshMonthlySchedule();
    QMessageBox::information(this, "成功", "日程更新成功！");
}

// 下拉列表日期选择变化
void Form1::onDateSelectionChanged(int index)
{
    if (index >= 0) {
        QDate selectedDate = ui->comboBox->itemData(index).toDate();
        ui->calendarWidget->setSelectedDate(selectedDate);

        if (m_schedules.contains(selectedDate)) {
            ui->lineEdit_2->setText(m_schedules[selectedDate]);
        } else {
            ui->lineEdit_2->clear();
        }
    }
}

// 日历日期选择变化
void Form1::onCalendarSelectionChanged(const QDate &date)
{
    updateComboBoxFromCalendar(date);

    if (m_schedules.contains(date)) {
        ui->lineEdit_2->setText(m_schedules[date]);
    } else {
        ui->lineEdit_2->clear();
    }
}

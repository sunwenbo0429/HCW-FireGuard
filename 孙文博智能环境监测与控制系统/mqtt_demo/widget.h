#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "QtMqtt/qmqttclient.h"
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    QMqttClient *q_client;
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void onConnect();
    void disConnect();
    void onMessageReceived(const QByteArray &message, const QMqttTopicName &topic);

private slots:
    void on_connectButton_clicked();

    void on_subButton_clicked();

    void on_fanonButton_clicked();

    void on_fanoffButton_clicked();

    void on_beeponButton_clicked();

    void on_beepoffButton_clicked();

    void on_ledonButton_clicked();

    void on_ledoffButton_clicked();

    void on_motonButton_clicked();

    void on_motoffButton_clicked();

    void on_subButton_2_clicked();

private:
    Ui::Widget *ui;
};
#endif // WIDGET_H

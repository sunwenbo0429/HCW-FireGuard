/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 6.6.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QGridLayout *gridLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_scroll;
    QSplitter *splitter;
    QWidget *widget_ceng1;
    QVBoxLayout *verticalLayout_12;
    QSpacerItem *verticalSpacer;
    QWidget *widget_title;
    QHBoxLayout *horizontalLayout_7;
    QSpacerItem *horizontalSpacer_20;
    QLabel *label_ceng1_title;
    QSpacerItem *horizontalSpacer_21;
    QSpacerItem *verticalSpacer_2;
    QWidget *widget_ceng2;
    QGridLayout *gridLayout_2;
    QWidget *widget_mqtt;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox_mqtt_config;
    QGridLayout *gridLayout_mqtt;
    QLabel *label_mqtt_title;
    QLabel *label_server;
    QLineEdit *lineEdit_server;
    QLabel *label_port;
    QSpinBox *spinBox_port;
    QLabel *label_username;
    QLineEdit *lineEdit_username;
    QLabel *label_password;
    QLineEdit *lineEdit_password;
    QPushButton *pushButton_connect;
    QPushButton *pushButton_disconnect;
    QPushButton *pushButton_send_test;
    QLabel *label_status_title;
    QLabel *label_mqtt_status;
    QGroupBox *groupBox_mqtt_messages;
    QVBoxLayout *verticalLayout_mqtt_messages;
    QLabel *label_mqtt_messages_title;
    QTextEdit *textEdit_mqtt_messages;
    QWidget *widget_send_message;
    QHBoxLayout *horizontalLayout_send;
    QLineEdit *lineEdit_send_topic;
    QLineEdit *lineEdit_send_message;
    QPushButton *pushButton_send_message;
    QPushButton *pushButton_data;
    QPushButton *pushButton_pic;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QWidget *page_2;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName("Widget");
        Widget->resize(902, 721);
        Widget->setMaximumSize(QSize(16777215, 16777215));
        gridLayout = new QGridLayout(Widget);
        gridLayout->setObjectName("gridLayout");
        scrollArea = new QScrollArea(Widget);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAsNeeded);
        scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAsNeeded);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 900, 1200));
        verticalLayout_scroll = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_scroll->setObjectName("verticalLayout_scroll");
        splitter = new QSplitter(scrollAreaWidgetContents);
        splitter->setObjectName("splitter");
        splitter->setOrientation(Qt::Orientation::Vertical);
        widget_ceng1 = new QWidget(splitter);
        widget_ceng1->setObjectName("widget_ceng1");
        verticalLayout_12 = new QVBoxLayout(widget_ceng1);
        verticalLayout_12->setObjectName("verticalLayout_12");
        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_12->addItem(verticalSpacer);

        widget_title = new QWidget(widget_ceng1);
        widget_title->setObjectName("widget_title");
        horizontalLayout_7 = new QHBoxLayout(widget_title);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        horizontalSpacer_20 = new QSpacerItem(311, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_20);

        label_ceng1_title = new QLabel(widget_title);
        label_ceng1_title->setObjectName("label_ceng1_title");

        horizontalLayout_7->addWidget(label_ceng1_title);

        horizontalSpacer_21 = new QSpacerItem(310, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_7->addItem(horizontalSpacer_21);


        verticalLayout_12->addWidget(widget_title);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_12->addItem(verticalSpacer_2);

        splitter->addWidget(widget_ceng1);
        widget_ceng2 = new QWidget(splitter);
        widget_ceng2->setObjectName("widget_ceng2");
        gridLayout_2 = new QGridLayout(widget_ceng2);
        gridLayout_2->setObjectName("gridLayout_2");
        widget_mqtt = new QWidget(widget_ceng2);
        widget_mqtt->setObjectName("widget_mqtt");
        verticalLayout = new QVBoxLayout(widget_mqtt);
        verticalLayout->setObjectName("verticalLayout");
        groupBox_mqtt_config = new QGroupBox(widget_mqtt);
        groupBox_mqtt_config->setObjectName("groupBox_mqtt_config");
        groupBox_mqtt_config->setMinimumSize(QSize(0, 200));
        gridLayout_mqtt = new QGridLayout(groupBox_mqtt_config);
        gridLayout_mqtt->setObjectName("gridLayout_mqtt");
        label_mqtt_title = new QLabel(groupBox_mqtt_config);
        label_mqtt_title->setObjectName("label_mqtt_title");
        label_mqtt_title->setAlignment(Qt::AlignCenter);
        label_mqtt_title->setStyleSheet(QString::fromUtf8("font-weight: bold; font-size: 12pt; padding: 5px;"));

        gridLayout_mqtt->addWidget(label_mqtt_title, 0, 0, 1, 5);

        label_server = new QLabel(groupBox_mqtt_config);
        label_server->setObjectName("label_server");

        gridLayout_mqtt->addWidget(label_server, 1, 0, 1, 1);

        lineEdit_server = new QLineEdit(groupBox_mqtt_config);
        lineEdit_server->setObjectName("lineEdit_server");

        gridLayout_mqtt->addWidget(lineEdit_server, 1, 1, 1, 1);

        label_port = new QLabel(groupBox_mqtt_config);
        label_port->setObjectName("label_port");

        gridLayout_mqtt->addWidget(label_port, 1, 2, 1, 1);

        spinBox_port = new QSpinBox(groupBox_mqtt_config);
        spinBox_port->setObjectName("spinBox_port");
        spinBox_port->setMinimum(1);
        spinBox_port->setMaximum(65535);
        spinBox_port->setValue(1883);

        gridLayout_mqtt->addWidget(spinBox_port, 1, 3, 1, 1);

        label_username = new QLabel(groupBox_mqtt_config);
        label_username->setObjectName("label_username");

        gridLayout_mqtt->addWidget(label_username, 2, 0, 1, 1);

        lineEdit_username = new QLineEdit(groupBox_mqtt_config);
        lineEdit_username->setObjectName("lineEdit_username");

        gridLayout_mqtt->addWidget(lineEdit_username, 2, 1, 1, 1);

        label_password = new QLabel(groupBox_mqtt_config);
        label_password->setObjectName("label_password");

        gridLayout_mqtt->addWidget(label_password, 2, 2, 1, 1);

        lineEdit_password = new QLineEdit(groupBox_mqtt_config);
        lineEdit_password->setObjectName("lineEdit_password");
        lineEdit_password->setEchoMode(QLineEdit::EchoMode::Password);

        gridLayout_mqtt->addWidget(lineEdit_password, 2, 3, 1, 1);

        pushButton_connect = new QPushButton(groupBox_mqtt_config);
        pushButton_connect->setObjectName("pushButton_connect");

        gridLayout_mqtt->addWidget(pushButton_connect, 3, 0, 1, 1);

        pushButton_disconnect = new QPushButton(groupBox_mqtt_config);
        pushButton_disconnect->setObjectName("pushButton_disconnect");
        pushButton_disconnect->setEnabled(false);

        gridLayout_mqtt->addWidget(pushButton_disconnect, 3, 1, 1, 1);

        pushButton_send_test = new QPushButton(groupBox_mqtt_config);
        pushButton_send_test->setObjectName("pushButton_send_test");
        pushButton_send_test->setEnabled(false);

        gridLayout_mqtt->addWidget(pushButton_send_test, 3, 2, 1, 2);

        label_status_title = new QLabel(groupBox_mqtt_config);
        label_status_title->setObjectName("label_status_title");

        gridLayout_mqtt->addWidget(label_status_title, 4, 0, 1, 1);

        label_mqtt_status = new QLabel(groupBox_mqtt_config);
        label_mqtt_status->setObjectName("label_mqtt_status");
        label_mqtt_status->setStyleSheet(QString::fromUtf8("QLabel { color: red; font-weight: bold; }"));

        gridLayout_mqtt->addWidget(label_mqtt_status, 4, 1, 1, 3);


        verticalLayout->addWidget(groupBox_mqtt_config);

        groupBox_mqtt_messages = new QGroupBox(widget_mqtt);
        groupBox_mqtt_messages->setObjectName("groupBox_mqtt_messages");
        groupBox_mqtt_messages->setMinimumSize(QSize(0, 280));
        verticalLayout_mqtt_messages = new QVBoxLayout(groupBox_mqtt_messages);
        verticalLayout_mqtt_messages->setObjectName("verticalLayout_mqtt_messages");
        label_mqtt_messages_title = new QLabel(groupBox_mqtt_messages);
        label_mqtt_messages_title->setObjectName("label_mqtt_messages_title");
        label_mqtt_messages_title->setAlignment(Qt::AlignCenter);
        label_mqtt_messages_title->setStyleSheet(QString::fromUtf8("font-weight: bold; font-size: 12pt; padding: 5px;"));

        verticalLayout_mqtt_messages->addWidget(label_mqtt_messages_title);

        textEdit_mqtt_messages = new QTextEdit(groupBox_mqtt_messages);
        textEdit_mqtt_messages->setObjectName("textEdit_mqtt_messages");
        textEdit_mqtt_messages->setMinimumSize(QSize(0, 180));
        textEdit_mqtt_messages->setMaximumSize(QSize(16777215, 350));
        textEdit_mqtt_messages->setReadOnly(true);
        textEdit_mqtt_messages->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        textEdit_mqtt_messages->setLineWrapMode(QTextEdit::WidgetWidth);

        verticalLayout_mqtt_messages->addWidget(textEdit_mqtt_messages);

        widget_send_message = new QWidget(groupBox_mqtt_messages);
        widget_send_message->setObjectName("widget_send_message");
        horizontalLayout_send = new QHBoxLayout(widget_send_message);
        horizontalLayout_send->setObjectName("horizontalLayout_send");
        lineEdit_send_topic = new QLineEdit(widget_send_message);
        lineEdit_send_topic->setObjectName("lineEdit_send_topic");

        horizontalLayout_send->addWidget(lineEdit_send_topic);

        lineEdit_send_message = new QLineEdit(widget_send_message);
        lineEdit_send_message->setObjectName("lineEdit_send_message");

        horizontalLayout_send->addWidget(lineEdit_send_message);

        pushButton_send_message = new QPushButton(widget_send_message);
        pushButton_send_message->setObjectName("pushButton_send_message");
        pushButton_send_message->setEnabled(false);

        horizontalLayout_send->addWidget(pushButton_send_message);


        verticalLayout_mqtt_messages->addWidget(widget_send_message);


        verticalLayout->addWidget(groupBox_mqtt_messages);


        gridLayout_2->addWidget(widget_mqtt, 0, 0, 1, 2);

        pushButton_data = new QPushButton(widget_ceng2);
        pushButton_data->setObjectName("pushButton_data");
        pushButton_data->setMinimumSize(QSize(430, 80));

        gridLayout_2->addWidget(pushButton_data, 1, 1, 1, 1);

        pushButton_pic = new QPushButton(widget_ceng2);
        pushButton_pic->setObjectName("pushButton_pic");
        pushButton_pic->setMinimumSize(QSize(430, 80));

        gridLayout_2->addWidget(pushButton_pic, 1, 0, 1, 1);

        splitter->addWidget(widget_ceng2);
        stackedWidget = new QStackedWidget(splitter);
        stackedWidget->setObjectName("stackedWidget");
        page = new QWidget();
        page->setObjectName("page");
        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        stackedWidget->addWidget(page_2);
        splitter->addWidget(stackedWidget);

        verticalLayout_scroll->addWidget(splitter);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout->addWidget(scrollArea, 0, 0, 1, 1);


        retranslateUi(Widget);

        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "Widget", nullptr));
        label_ceng1_title->setText(QCoreApplication::translate("Widget", "\345\215\261\351\231\251\345\223\201\344\273\223\345\202\250\346\231\272\350\203\275\346\266\210\351\230\262\351\242\204\350\255\246\347\263\273\347\273\237\346\216\247\345\210\266\351\235\242\346\235\277", nullptr));
        groupBox_mqtt_config->setTitle(QString());
        label_mqtt_title->setText(QCoreApplication::translate("Widget", "MQTT\350\277\236\346\216\245\346\216\247\345\210\266", nullptr));
        label_server->setText(QCoreApplication::translate("Widget", "\346\234\215\345\212\241\345\231\250:", nullptr));
        lineEdit_server->setText(QCoreApplication::translate("Widget", "localhost", nullptr));
        label_port->setText(QCoreApplication::translate("Widget", "\347\253\257\345\217\243:", nullptr));
        label_username->setText(QCoreApplication::translate("Widget", "\347\224\250\346\210\267\345\220\215:", nullptr));
        lineEdit_username->setText(QCoreApplication::translate("Widget", "MQTT1", nullptr));
        label_password->setText(QCoreApplication::translate("Widget", "\345\257\206\347\240\201:", nullptr));
        lineEdit_password->setText(QCoreApplication::translate("Widget", "abc123", nullptr));
        pushButton_connect->setText(QCoreApplication::translate("Widget", "\350\277\236\346\216\245", nullptr));
        pushButton_disconnect->setText(QCoreApplication::translate("Widget", "\346\226\255\345\274\200", nullptr));
        pushButton_send_test->setText(QCoreApplication::translate("Widget", "\345\217\221\351\200\201\346\265\213\350\257\225\346\225\260\346\215\256", nullptr));
        label_status_title->setText(QCoreApplication::translate("Widget", "\347\212\266\346\200\201:", nullptr));
        label_mqtt_status->setText(QCoreApplication::translate("Widget", "\346\234\252\350\277\236\346\216\245", nullptr));
        groupBox_mqtt_messages->setTitle(QString());
        label_mqtt_messages_title->setText(QCoreApplication::translate("Widget", "MQTT\346\266\210\346\201\257", nullptr));
        textEdit_mqtt_messages->setPlaceholderText(QCoreApplication::translate("Widget", "\347\255\211\345\276\205MQTT\346\266\210\346\201\257...", nullptr));
        lineEdit_send_topic->setPlaceholderText(QCoreApplication::translate("Widget", "\344\270\273\351\242\230 (\344\276\213\345\246\202: test1)", nullptr));
        lineEdit_send_message->setPlaceholderText(QCoreApplication::translate("Widget", "\346\266\210\346\201\257\345\206\205\345\256\271", nullptr));
        pushButton_send_message->setText(QCoreApplication::translate("Widget", "\345\217\221\351\200\201", nullptr));
        pushButton_data->setText(QCoreApplication::translate("Widget", "\345\233\276\345\275\242\346\230\276\347\244\272", nullptr));
        pushButton_pic->setText(QCoreApplication::translate("Widget", "\346\225\260\346\215\256\346\230\276\347\244\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H

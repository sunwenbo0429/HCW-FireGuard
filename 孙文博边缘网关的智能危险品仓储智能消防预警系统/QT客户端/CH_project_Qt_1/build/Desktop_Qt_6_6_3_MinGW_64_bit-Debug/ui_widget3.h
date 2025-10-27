/********************************************************************************
** Form generated from reading UI file 'widget3.ui'
**
** Created by: Qt User Interface Compiler version 6.6.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET3_H
#define UI_WIDGET3_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_widget3
{
public:
    QGridLayout *gridLayout;
    QWidget *widget_tu1;
    QVBoxLayout *verticalLayout;
    QLabel *label_title;
    QWidget *widget_controls_buttons;
    QHBoxLayout *horizontalLayout_buttons;
    QSpacerItem *horizontalSpacer_left;
    QPushButton *pushButton_start;
    QPushButton *pushButton_stop;
    QPushButton *pushButton_reset;
    QLabel *label_interval;
    QSpinBox *spinBox_interval;
    QLabel *label_status;
    QSpacerItem *horizontalSpacer_right;
    QLabel *label_tu01;
    QGroupBox *groupBox_control;
    QHBoxLayout *horizontalLayout_main;
    QGroupBox *groupBox_line1;
    QVBoxLayout *verticalLayout_line1;
    QHBoxLayout *horizontalLayout_color1;
    QLabel *label_color1;
    QPushButton *pushButton_color1;
    QHBoxLayout *horizontalLayout_style1;
    QLabel *label_style1;
    QComboBox *comboBox_style1;
    QHBoxLayout *horizontalLayout_width1;
    QLabel *label_width1;
    QSpinBox *spinBox_width1;
    QGroupBox *groupBox_line2;
    QVBoxLayout *verticalLayout_line2;
    QHBoxLayout *horizontalLayout_color2;
    QLabel *label_color2;
    QPushButton *pushButton_color2;
    QHBoxLayout *horizontalLayout_style2;
    QLabel *label_style2;
    QComboBox *comboBox_style2;
    QHBoxLayout *horizontalLayout_width2;
    QLabel *label_width2;
    QSpinBox *spinBox_width2;
    QGroupBox *groupBox_line3;
    QVBoxLayout *verticalLayout_line3;
    QHBoxLayout *horizontalLayout_color3;
    QLabel *label_color3;
    QPushButton *pushButton_color3;
    QHBoxLayout *horizontalLayout_style3;
    QLabel *label_style3;
    QComboBox *comboBox_style3;
    QHBoxLayout *horizontalLayout_width3;
    QLabel *label_width3;
    QSpinBox *spinBox_width3;

    void setupUi(QWidget *widget3)
    {
        if (widget3->objectName().isEmpty())
            widget3->setObjectName("widget3");
        widget3->resize(819, 561);
        gridLayout = new QGridLayout(widget3);
        gridLayout->setObjectName("gridLayout");
        widget_tu1 = new QWidget(widget3);
        widget_tu1->setObjectName("widget_tu1");
        verticalLayout = new QVBoxLayout(widget_tu1);
        verticalLayout->setObjectName("verticalLayout");
        label_title = new QLabel(widget_tu1);
        label_title->setObjectName("label_title");
        label_title->setMinimumSize(QSize(0, 45));
        label_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(label_title);

        widget_controls_buttons = new QWidget(widget_tu1);
        widget_controls_buttons->setObjectName("widget_controls_buttons");
        widget_controls_buttons->setMinimumSize(QSize(0, 50));
        horizontalLayout_buttons = new QHBoxLayout(widget_controls_buttons);
        horizontalLayout_buttons->setObjectName("horizontalLayout_buttons");
        horizontalSpacer_left = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_buttons->addItem(horizontalSpacer_left);

        pushButton_start = new QPushButton(widget_controls_buttons);
        pushButton_start->setObjectName("pushButton_start");
        pushButton_start->setMinimumSize(QSize(60, 30));

        horizontalLayout_buttons->addWidget(pushButton_start);

        pushButton_stop = new QPushButton(widget_controls_buttons);
        pushButton_stop->setObjectName("pushButton_stop");
        pushButton_stop->setMinimumSize(QSize(60, 30));

        horizontalLayout_buttons->addWidget(pushButton_stop);

        pushButton_reset = new QPushButton(widget_controls_buttons);
        pushButton_reset->setObjectName("pushButton_reset");
        pushButton_reset->setMinimumSize(QSize(60, 30));

        horizontalLayout_buttons->addWidget(pushButton_reset);

        label_interval = new QLabel(widget_controls_buttons);
        label_interval->setObjectName("label_interval");

        horizontalLayout_buttons->addWidget(label_interval);

        spinBox_interval = new QSpinBox(widget_controls_buttons);
        spinBox_interval->setObjectName("spinBox_interval");
        spinBox_interval->setMinimumSize(QSize(70, 30));
        spinBox_interval->setMinimum(50);
        spinBox_interval->setMaximum(2000);
        spinBox_interval->setSingleStep(50);
        spinBox_interval->setValue(100);

        horizontalLayout_buttons->addWidget(spinBox_interval);

        label_status = new QLabel(widget_controls_buttons);
        label_status->setObjectName("label_status");

        horizontalLayout_buttons->addWidget(label_status);

        horizontalSpacer_right = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_buttons->addItem(horizontalSpacer_right);


        verticalLayout->addWidget(widget_controls_buttons);

        label_tu01 = new QLabel(widget_tu1);
        label_tu01->setObjectName("label_tu01");
        label_tu01->setMinimumSize(QSize(0, 320));

        verticalLayout->addWidget(label_tu01);

        groupBox_control = new QGroupBox(widget_tu1);
        groupBox_control->setObjectName("groupBox_control");
        horizontalLayout_main = new QHBoxLayout(groupBox_control);
        horizontalLayout_main->setObjectName("horizontalLayout_main");
        groupBox_line1 = new QGroupBox(groupBox_control);
        groupBox_line1->setObjectName("groupBox_line1");
        verticalLayout_line1 = new QVBoxLayout(groupBox_line1);
        verticalLayout_line1->setObjectName("verticalLayout_line1");
        horizontalLayout_color1 = new QHBoxLayout();
        horizontalLayout_color1->setObjectName("horizontalLayout_color1");
        label_color1 = new QLabel(groupBox_line1);
        label_color1->setObjectName("label_color1");

        horizontalLayout_color1->addWidget(label_color1);

        pushButton_color1 = new QPushButton(groupBox_line1);
        pushButton_color1->setObjectName("pushButton_color1");

        horizontalLayout_color1->addWidget(pushButton_color1);


        verticalLayout_line1->addLayout(horizontalLayout_color1);

        horizontalLayout_style1 = new QHBoxLayout();
        horizontalLayout_style1->setObjectName("horizontalLayout_style1");
        label_style1 = new QLabel(groupBox_line1);
        label_style1->setObjectName("label_style1");

        horizontalLayout_style1->addWidget(label_style1);

        comboBox_style1 = new QComboBox(groupBox_line1);
        comboBox_style1->addItem(QString());
        comboBox_style1->addItem(QString());
        comboBox_style1->addItem(QString());
        comboBox_style1->addItem(QString());
        comboBox_style1->setObjectName("comboBox_style1");

        horizontalLayout_style1->addWidget(comboBox_style1);


        verticalLayout_line1->addLayout(horizontalLayout_style1);

        horizontalLayout_width1 = new QHBoxLayout();
        horizontalLayout_width1->setObjectName("horizontalLayout_width1");
        label_width1 = new QLabel(groupBox_line1);
        label_width1->setObjectName("label_width1");

        horizontalLayout_width1->addWidget(label_width1);

        spinBox_width1 = new QSpinBox(groupBox_line1);
        spinBox_width1->setObjectName("spinBox_width1");
        spinBox_width1->setMinimum(1);
        spinBox_width1->setMaximum(10);
        spinBox_width1->setValue(2);

        horizontalLayout_width1->addWidget(spinBox_width1);


        verticalLayout_line1->addLayout(horizontalLayout_width1);


        horizontalLayout_main->addWidget(groupBox_line1);

        groupBox_line2 = new QGroupBox(groupBox_control);
        groupBox_line2->setObjectName("groupBox_line2");
        verticalLayout_line2 = new QVBoxLayout(groupBox_line2);
        verticalLayout_line2->setObjectName("verticalLayout_line2");
        horizontalLayout_color2 = new QHBoxLayout();
        horizontalLayout_color2->setObjectName("horizontalLayout_color2");
        label_color2 = new QLabel(groupBox_line2);
        label_color2->setObjectName("label_color2");

        horizontalLayout_color2->addWidget(label_color2);

        pushButton_color2 = new QPushButton(groupBox_line2);
        pushButton_color2->setObjectName("pushButton_color2");

        horizontalLayout_color2->addWidget(pushButton_color2);


        verticalLayout_line2->addLayout(horizontalLayout_color2);

        horizontalLayout_style2 = new QHBoxLayout();
        horizontalLayout_style2->setObjectName("horizontalLayout_style2");
        label_style2 = new QLabel(groupBox_line2);
        label_style2->setObjectName("label_style2");

        horizontalLayout_style2->addWidget(label_style2);

        comboBox_style2 = new QComboBox(groupBox_line2);
        comboBox_style2->addItem(QString());
        comboBox_style2->addItem(QString());
        comboBox_style2->addItem(QString());
        comboBox_style2->addItem(QString());
        comboBox_style2->setObjectName("comboBox_style2");

        horizontalLayout_style2->addWidget(comboBox_style2);


        verticalLayout_line2->addLayout(horizontalLayout_style2);

        horizontalLayout_width2 = new QHBoxLayout();
        horizontalLayout_width2->setObjectName("horizontalLayout_width2");
        label_width2 = new QLabel(groupBox_line2);
        label_width2->setObjectName("label_width2");

        horizontalLayout_width2->addWidget(label_width2);

        spinBox_width2 = new QSpinBox(groupBox_line2);
        spinBox_width2->setObjectName("spinBox_width2");
        spinBox_width2->setMinimum(1);
        spinBox_width2->setMaximum(10);
        spinBox_width2->setValue(2);

        horizontalLayout_width2->addWidget(spinBox_width2);


        verticalLayout_line2->addLayout(horizontalLayout_width2);


        horizontalLayout_main->addWidget(groupBox_line2);

        groupBox_line3 = new QGroupBox(groupBox_control);
        groupBox_line3->setObjectName("groupBox_line3");
        verticalLayout_line3 = new QVBoxLayout(groupBox_line3);
        verticalLayout_line3->setObjectName("verticalLayout_line3");
        horizontalLayout_color3 = new QHBoxLayout();
        horizontalLayout_color3->setObjectName("horizontalLayout_color3");
        label_color3 = new QLabel(groupBox_line3);
        label_color3->setObjectName("label_color3");

        horizontalLayout_color3->addWidget(label_color3);

        pushButton_color3 = new QPushButton(groupBox_line3);
        pushButton_color3->setObjectName("pushButton_color3");

        horizontalLayout_color3->addWidget(pushButton_color3);


        verticalLayout_line3->addLayout(horizontalLayout_color3);

        horizontalLayout_style3 = new QHBoxLayout();
        horizontalLayout_style3->setObjectName("horizontalLayout_style3");
        label_style3 = new QLabel(groupBox_line3);
        label_style3->setObjectName("label_style3");

        horizontalLayout_style3->addWidget(label_style3);

        comboBox_style3 = new QComboBox(groupBox_line3);
        comboBox_style3->addItem(QString());
        comboBox_style3->addItem(QString());
        comboBox_style3->addItem(QString());
        comboBox_style3->addItem(QString());
        comboBox_style3->setObjectName("comboBox_style3");

        horizontalLayout_style3->addWidget(comboBox_style3);


        verticalLayout_line3->addLayout(horizontalLayout_style3);

        horizontalLayout_width3 = new QHBoxLayout();
        horizontalLayout_width3->setObjectName("horizontalLayout_width3");
        label_width3 = new QLabel(groupBox_line3);
        label_width3->setObjectName("label_width3");

        horizontalLayout_width3->addWidget(label_width3);

        spinBox_width3 = new QSpinBox(groupBox_line3);
        spinBox_width3->setObjectName("spinBox_width3");
        spinBox_width3->setMinimum(1);
        spinBox_width3->setMaximum(10);
        spinBox_width3->setValue(2);

        horizontalLayout_width3->addWidget(spinBox_width3);


        verticalLayout_line3->addLayout(horizontalLayout_width3);


        horizontalLayout_main->addWidget(groupBox_line3);


        verticalLayout->addWidget(groupBox_control);


        gridLayout->addWidget(widget_tu1, 0, 0, 1, 1);


        retranslateUi(widget3);

        QMetaObject::connectSlotsByName(widget3);
    } // setupUi

    void retranslateUi(QWidget *widget3)
    {
        widget3->setWindowTitle(QCoreApplication::translate("widget3", "Form", nullptr));
        label_title->setText(QCoreApplication::translate("widget3", "\346\231\272\350\203\275\344\274\240\346\204\237\345\231\250\346\225\260\346\215\256\345\256\236\346\227\266\347\233\221\346\216\247", nullptr));
        pushButton_start->setText(QCoreApplication::translate("widget3", "\345\274\200\345\247\213", nullptr));
        pushButton_stop->setText(QCoreApplication::translate("widget3", "\345\201\234\346\255\242", nullptr));
        pushButton_reset->setText(QCoreApplication::translate("widget3", "\351\207\215\347\275\256", nullptr));
        label_interval->setText(QCoreApplication::translate("widget3", "\351\227\264\351\232\224:", nullptr));
        spinBox_interval->setSuffix(QCoreApplication::translate("widget3", "ms", nullptr));
        label_status->setText(QCoreApplication::translate("widget3", "\347\212\266\346\200\201: \345\267\262\345\201\234\346\255\242", nullptr));
        label_tu01->setText(QCoreApplication::translate("widget3", "TextLabel", nullptr));
        groupBox_control->setTitle(QCoreApplication::translate("widget3", "\346\212\230\347\272\277\345\261\236\346\200\247\346\216\247\345\210\266\351\235\242\346\235\277", nullptr));
        groupBox_line1->setTitle(QCoreApplication::translate("widget3", "\346\270\251\345\272\246\344\274\240\346\204\237\345\231\250", nullptr));
        label_color1->setText(QCoreApplication::translate("widget3", "\351\242\234\350\211\262:", nullptr));
        pushButton_color1->setText(QCoreApplication::translate("widget3", "\351\200\211\346\213\251\351\242\234\350\211\262", nullptr));
        label_style1->setText(QCoreApplication::translate("widget3", "\346\240\267\345\274\217:", nullptr));
        comboBox_style1->setItemText(0, QCoreApplication::translate("widget3", "\345\256\236\347\272\277", nullptr));
        comboBox_style1->setItemText(1, QCoreApplication::translate("widget3", "\350\231\232\347\272\277", nullptr));
        comboBox_style1->setItemText(2, QCoreApplication::translate("widget3", "\347\202\271\347\272\277", nullptr));
        comboBox_style1->setItemText(3, QCoreApplication::translate("widget3", "\347\202\271\345\210\222\347\272\277", nullptr));

        label_width1->setText(QCoreApplication::translate("widget3", "\345\256\275\345\272\246:", nullptr));
        groupBox_line2->setTitle(QCoreApplication::translate("widget3", "\346\271\277\345\272\246\344\274\240\346\204\237\345\231\250", nullptr));
        label_color2->setText(QCoreApplication::translate("widget3", "\351\242\234\350\211\262:", nullptr));
        pushButton_color2->setText(QCoreApplication::translate("widget3", "\351\200\211\346\213\251\351\242\234\350\211\262", nullptr));
        label_style2->setText(QCoreApplication::translate("widget3", "\346\240\267\345\274\217:", nullptr));
        comboBox_style2->setItemText(0, QCoreApplication::translate("widget3", "\345\256\236\347\272\277", nullptr));
        comboBox_style2->setItemText(1, QCoreApplication::translate("widget3", "\350\231\232\347\272\277", nullptr));
        comboBox_style2->setItemText(2, QCoreApplication::translate("widget3", "\347\202\271\347\272\277", nullptr));
        comboBox_style2->setItemText(3, QCoreApplication::translate("widget3", "\347\202\271\345\210\222\347\272\277", nullptr));

        label_width2->setText(QCoreApplication::translate("widget3", "\345\256\275\345\272\246:", nullptr));
        groupBox_line3->setTitle(QCoreApplication::translate("widget3", "\344\270\211\345\220\210\344\270\200\344\274\240\346\204\237\345\231\250", nullptr));
        label_color3->setText(QCoreApplication::translate("widget3", "\351\242\234\350\211\262:", nullptr));
        pushButton_color3->setText(QCoreApplication::translate("widget3", "\351\200\211\346\213\251\351\242\234\350\211\262", nullptr));
        label_style3->setText(QCoreApplication::translate("widget3", "\346\240\267\345\274\217:", nullptr));
        comboBox_style3->setItemText(0, QCoreApplication::translate("widget3", "\345\256\236\347\272\277", nullptr));
        comboBox_style3->setItemText(1, QCoreApplication::translate("widget3", "\350\231\232\347\272\277", nullptr));
        comboBox_style3->setItemText(2, QCoreApplication::translate("widget3", "\347\202\271\347\272\277", nullptr));
        comboBox_style3->setItemText(3, QCoreApplication::translate("widget3", "\347\202\271\345\210\222\347\272\277", nullptr));

        label_width3->setText(QCoreApplication::translate("widget3", "\345\256\275\345\272\246:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class widget3: public Ui_widget3 {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET3_H

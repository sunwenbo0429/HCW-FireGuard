#include "form2.h"
#include "ui_form2.h"

Form2::Form2(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Form2)
{
    ui->setupUi(this);
    setWindowTitle("FIH协议");
    setWindowFlags(Qt::Dialog
                  | Qt::WindowTitleHint
                  | Qt::WindowSystemMenuHint
                  | Qt::WindowCloseButtonHint);
}

Form2::~Form2()
{
    delete ui;
}

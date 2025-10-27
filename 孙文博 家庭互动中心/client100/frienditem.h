#ifndef FRIENDITEM_H
#define FRIENDITEM_H

#include <QWidget>

namespace Ui {
class friendItem;
}

class friendItem : public QWidget
{
    Q_OBJECT

public:
    explicit friendItem(QWidget *parent = 0);
    // 设置头像（已有）
    void setHeadImage(QString imgpath);
    // 新增：设置联系人名称
    void setFriendName(const QString& name);
    // 新增：设置联系人状态（在线/离线）
    void setFriendStatus(bool isOnline);

    QString getFriendName()const;
    ~friendItem();

private:
    Ui::friendItem *ui;
};

#endif // FRIENDITEM_H

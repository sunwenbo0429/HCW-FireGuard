#ifndef MYQLABEL_H
#define MYQLABEL_H

#include <QObject>
#include <QLabel>

class myQlabel : public QLabel
{
    Q_OBJECT
public:
    myQlabel();
    explicit myQlabel(QWidget *parent);

protected:
    void resizeEvent(QResizeEvent* event);
};

#endif // MYQLABEL_H

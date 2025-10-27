#include "mythread.h"

myThread::myThread(QObject *parent)
    : QThread(parent)
{
    screen = QApplication::primaryScreen();// 获取当前设备中，默认的屏幕设备，并用screen管理
    stopped=false;
}

void myThread::stopping()
{
    stopped=true;
}

void myThread::reset()
{
    stopped=false;
}

void myThread::run()
{
    this->reset();
    while(1){
        QPixmap pic = screen->grabWindow(0);
        emit sndDesk(pic);
        this->usleep(50);
        //this->sleep(1);
        if(this->stopped==true){
            break;
        }
    }
    emit threadstopped();
}

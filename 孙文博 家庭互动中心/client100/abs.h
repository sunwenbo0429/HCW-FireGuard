#ifndef ABS_H
#define ABS_H

#include <QObject>
#include <QAbstractVideoSurface>
#include <QCamera>
#include <QCameraInfo>
#include <QDebug>
#include <QImage>



class Abs : public QAbstractVideoSurface
{
    Q_OBJECT
public:
    Abs(QObject* parent = nullptr);
void setTargetUser(const QString& user); // 新增：设置目标用户
    virtual bool present(const QVideoFrame &frame);

    virtual QList<QVideoFrame::PixelFormat> supportedPixelFormats(QAbstractVideoBuffer::HandleType type = QAbstractVideoBuffer::NoHandle) const;
    void camera_start();
    void camera_stop();

signals:
    // 在 Abs 类的 signals 部分
   void sndImage(QImage& image);
private:
    QCamera* camera;
    QString targetUser; // 新增：存储目标用户


};

#endif // ABS_H

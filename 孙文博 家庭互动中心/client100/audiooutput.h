#ifndef AUDIOOUTPUT_H
#define AUDIOOUTPUT_H

#include <QObject>
#include <QAudioFormat>
#include <QAudioInput>
#include <QAudioOutput>
#include <QDebug>

// 这个类是用来输出音频数据的

class AudioOutput : public QObject
{
    Q_OBJECT
public:
    explicit AudioOutput(QObject *parent = nullptr);
    void outPutVoice(const QByteArray& arr);
private:
    QAudioOutput* output;
    QIODevice* io;

signals:

};

#endif // AUDIOOUTPUT_H

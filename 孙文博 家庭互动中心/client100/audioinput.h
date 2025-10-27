#ifndef AUDIOINPUT_H
#define AUDIOINPUT_H

#include <QAudioFormat>
#include <QAudioInput>
#include <QAudioOutput>
#include <QObject>
#include <QDebug>

class AudioInput:public QObject
{
    Q_OBJECT
public:
    AudioInput(QObject* parent = nullptr);
    QAudioInput* input;
    QIODevice* io;
    void start();
    void stop();
public slots:
    void onReadyRead();

signals:
    void sndVoice(const QByteArray& arr);
};

#endif // AUDIOINPUT_H

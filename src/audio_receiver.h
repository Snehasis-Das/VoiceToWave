#pragma once

#include <QWidget>
#include <QAudioSource>
#include <QAudioFormat>
#include <QMediaDevices>
#include <QIODevice>

class AudioReceiver : public QWidget{
    Q_OBJECT

    public:
    AudioReceiver(QWidget* parent = nullptr);

    void startReceiver();
    void stopReceiver();

    signals:
    void dataReady(const QByteArray& data);

    private:
    QAudioSource* source;
    QIODevice* io;
    bool running;
};
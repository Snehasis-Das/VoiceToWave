#include "audio_receiver.h"

AudioReceiver::AudioReceiver(QWidget* parent) : QWidget(parent)
{
    source = nullptr;
    io = nullptr;
    running = false;
}

void AudioReceiver::startReceiver()
{
    if(running)
        return;
    
    QAudioDevice device = QMediaDevices::defaultAudioInput();
    QAudioFormat format = device.preferredFormat();
    source = new QAudioSource(device,format);

    io = source->start();

    if(!io)
        return;
    
    connect(io,&QIODevice::readyRead,this,[this](){
        QByteArray data = io->readAll();
        emit dataReady(data);
    });

    running = true;
}

void AudioReceiver::stopReceiver()
{
    if(!running)
        return;
    
    if(source){
        source->stop();
        source->deleteLater();
        source = nullptr;
    }

    io = nullptr;
    running = false;
}

#include "audio_viewer.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <vector>

AudioViewer::AudioViewer(QWidget *parent) : QWidget(parent)
{
    receiver = new AudioReceiver();

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    mic = new QLabel("Mic is Off",this);
    mic->setMaximumHeight(50);
    mainLayout->addWidget(mic);

    canvas = new Canvas(this);
    mainLayout->addWidget(canvas);

    volumeBar = new QProgressBar(this);
    volumeBar->setRange(0,100);
    volumeBar->setValue(0);
    mainLayout->addWidget(volumeBar);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    QPushButton* start = new QPushButton("Start");
    QPushButton* stop = new QPushButton("Stop");

    buttonLayout->addWidget(start);
    buttonLayout->addWidget(stop);

    mainLayout->addLayout(buttonLayout);

    connect(start,&QPushButton::clicked,receiver,&AudioReceiver::startReceiver);
    connect(start,&QPushButton::clicked,this,[this](){
        mic->setText("Mic is On");
        volumeBar->setValue(0);
    });
    connect(stop,&QPushButton::clicked,receiver,&AudioReceiver::stopReceiver);
    connect(stop,&QPushButton::clicked,this,[this](){
        mic->setText("Mic is Off");
        volumeBar->setValue(0);
    });
    connect(receiver,&AudioReceiver::dataReady,this,&AudioViewer::processData);

}

void AudioViewer::processData(const QByteArray &data)
{
    std::vector<float> wavedata;
    const float* samples = reinterpret_cast<const float*>(data.constData());
    int count = data.size() / sizeof(float);

    double sumSq = 0;
    for(int i=0;i<count;i++){
        double s = samples[i];
        sumSq += s * s;
        wavedata.push_back(std::max(-1.0f,std::min(1.0f,samples[i]*30)));
    }
    double rms = std::sqrt(sumSq/count);

    int level = static_cast<int>(std::min(1.0,rms*30.0) * 100);
    volumeBar->setValue(level);

    canvas->drawAudio(wavedata);
}

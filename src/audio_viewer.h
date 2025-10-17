#pragma once

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include "audio_receiver.h"
#include "canvas.h"

class AudioViewer : public QWidget {
    Q_OBJECT

    public:
    AudioViewer(QWidget* parent = nullptr);

    private slots:
    void processData(const QByteArray& data);

    private:
    AudioReceiver* receiver;
    Canvas* canvas;
    QProgressBar* volumeBar;
    QLabel* mic;
};
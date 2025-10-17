#pragma once

#include <QWidget>
#include <vector>

class Canvas : public QWidget{
    Q_OBJECT

    public:
    Canvas(QWidget* parent);
    void drawAudio(std::vector<float>& data);

    protected:
    void paintEvent(QPaintEvent* event) override;

    private:
    std::vector<float> currentData;
};
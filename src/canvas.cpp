#include "canvas.h"
#include <QPainter>

Canvas::Canvas(QWidget *parent) : QWidget(parent)
{
    currentData = {0};
}


void Canvas::paintEvent(QPaintEvent* event) {
    QPainter p(this);
    p.fillRect(rect(), Qt::black);

    int width = this->width();
    int height = this->height();
    int size = currentData.size();

    p.setPen(Qt::white);
    p.drawLine(0,height/2,width,height/2);
    p.drawLine(width/2,0,width/2,height);

    if (size < 2) return;

    p.setPen(QColor::fromRgb(0,255,0));

    double step = static_cast<double>(width) / (size - 1);
    double centerY = height / 2.0;

    double x = 0;
    double prevY = (currentData[0] * 0.5 + 0.5) * height;

    for (int i = 1; i < size; ++i) {
        double y = (currentData[i] * 0.5 + 0.5) * height;
        p.drawLine(QPointF(x, prevY), QPointF(x + step, y));
        x += step;
        prevY = y;
    }
}

void Canvas::drawAudio(std::vector<float>& data){
    currentData = data;
    if(currentData.size()==0)
        currentData = {0};
    update();
}
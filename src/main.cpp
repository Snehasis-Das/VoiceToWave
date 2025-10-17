#include <QApplication>
#include "audio_viewer.h"

int main(int argc,char *argv[]){
    QApplication app(argc,argv);

    AudioViewer viewer;
    viewer.showMaximized();

    return app.exec();
}
#include <QApplication>
#include "formwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    FormWindow window;
    window.show();

    // Цикл событий обязателен: без него resizeEvent не доставляется.
    return app.exec();
}
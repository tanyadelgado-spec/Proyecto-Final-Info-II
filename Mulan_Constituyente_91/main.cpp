#include "mainwindow.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("InformaticaII"));
    QCoreApplication::setApplicationName(QStringLiteral("MulanConstituyente91"));
    QFile qss(QStringLiteral(":/UI/estilo.qss"));
    if (qss.open(QIODevice::ReadOnly)) a.setStyleSheet(QString::fromUtf8(qss.readAll()));
    mainWindow w;
    w.show();
    return QApplication::exec();
}


#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QTimer>
#include "moviminetoparticula.h"
#include "obstaculo.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void actualizarSimulacion();
    void on_btnDisparar_clicked();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    QTimer *timer;
    moviminetoparticula *jugador1;
    moviminetoparticula *jugador2;

    moviminetoparticula *proyectil;

    QList<obstaculo*> obstaculos;
    int turno;
    bool balaEnAire;

    double dt;
    double h_limit;
    double w_limit;

    void cambiarTurno();
    void reiniciarEscena();
};
#endif // MAINWINDOW_H

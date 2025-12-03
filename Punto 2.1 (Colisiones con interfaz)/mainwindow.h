#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <QTimer>
#include <vector>
#include "moviminetoparticula.h"
#include "obstaculo.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void actualizarSimulacion();

private:
    QTimer *timer;
    std::vector<Obstaculo> obstaculos;
    std::vector<movimientoParticula> particulas;

    double widthBox;
    double heightBox;
    double e;

    double distancia(double x1, double y1, double x2, double y2);
};

#endif // MAINWINDOW_H

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <cmath>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    w_limit = 1000;
    h_limit = 600;

    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, w_limit, h_limit);
    ui->graphicsView->setScene(scene);

    ui->graphicsView->setGeometry(50, 50, w_limit + 10, h_limit + 10);

    dt = 0.05;
    turno = 1;
    balaEnAire = false;
    proyectil = nullptr;

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(actualizarSimulacion()));
    reiniciarEscena();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete scene;
}

void MainWindow::reiniciarEscena()
{
    scene->clear();
    obstaculos.clear();

    jugador1 = new moviminetoparticula(50, h_limit - 40, 0, 0, 50, 20, Qt::blue);
    scene->addItem(jugador1);
    jugador2 = new moviminetoparticula(w_limit - 50, h_limit - 40, 0, 0, 50, 20, Qt::red);
    scene->addItem(jugador2);
    obstaculos.append(new obstaculo(w_limit/2 - 25, h_limit - 200, 50, 200, 500));
    obstaculos.append(new obstaculo(200, 300, 80, 20, 100));
    obstaculos.append(new obstaculo(800, 300, 80, 20, 100));

    for(auto obs : obstaculos) scene->addItem(obs);

    timer->start(30);
}

void MainWindow::on_btnDisparar_clicked()
{
    if(balaEnAire) return;
    double angulo = ui->spinAngulo->value();
    double velocidad = ui->spinVelocidad->value();
    double rad = angulo * M_PI / 180.0;
    double v0x = velocidad * cos(rad);
    double v0y = -velocidad * sin(rad);
    double xInit, yInit;

    if(turno == 1) {
        xInit = jugador1->getPosx() + 30;
        yInit = jugador1->getPosy();
    }
    else {
        xInit = jugador2->getPosx() - 30;
        yInit = jugador2->getPosy();
        v0x = -v0x;
    }
    QColor colorBala = (turno == 1) ? Qt::blue : Qt::red;
    proyectil = new moviminetoparticula(xInit, yInit, v0x, v0y, 10, 10, colorBala);
    scene->addItem(proyectil);
    balaEnAire = true;
    ui->btnDisparar->setEnabled(false);
}

void MainWindow::actualizarSimulacion()
{
    if(balaEnAire && proyectil != nullptr) {
        proyectil->aplicarAceleracion(dt);
        proyectil->calcularPosicion(dt);
        bool impacto = false;
        if(proyectil->getPosy() > h_limit || proyectil->getPosx() > w_limit || proyectil->getPosx() < 0) {
            impacto = true;
        }
        for(auto obs : obstaculos) {
            if(proyectil->collidesWithItem(obs)) {
                double vTotal = sqrt(pow(proyectil->getVelx(), 2) + pow(proyectil->getVely(), 2));
                if(obs->recibirDano(vTotal)) {
                    scene->removeItem(obs);
                    obstaculos.removeOne(obs);
                    delete obs;
                }
                impacto = true;
                break;
            }
        }
        if(turno == 1) {
            if(proyectil->collidesWithItem(jugador2)) {
                QMessageBox::information(this, "Fin del Juego", "¡JUGADOR 1 GANA!");
                impacto = true;
                reiniciarEscena();
                return;
            }
        }
        else {
            if(proyectil->collidesWithItem(jugador1)) {
                QMessageBox::information(this, "Fin del Juego", "¡JUGADOR 2 GANA!");
                impacto = true;
                reiniciarEscena();
                return;
            }
        }
        if(impacto) {
            scene->removeItem(proyectil);
            delete proyectil;
            proyectil = nullptr;
            balaEnAire = false;
            cambiarTurno();
        }
    }
}

void MainWindow::cambiarTurno()
{
    if(turno == 1) {
        turno = 2;
        ui->lblTurno->setText("Turno: JUGADOR 2 (Dispara a la Izquierda)");
    } else {
        turno = 1;
        ui->lblTurno->setText("Turno: JUGADOR 1 (Dispara a la Derecha)");
    }
    ui->btnDisparar->setEnabled(true); // Reactivar botón
}

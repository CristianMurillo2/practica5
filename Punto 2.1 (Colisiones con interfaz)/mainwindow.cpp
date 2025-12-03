#include "mainwindow.h"
#include <cmath>
#include <algorithm>

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    widthBox = 800.0;
    heightBox = 800.0;
    setFixedSize(widthBox, heightBox);
    e = 0.7;

    obstaculos.push_back(Obstaculo(200, 200, 80, 80));
    obstaculos.push_back(Obstaculo(520, 200, 80, 80));
    obstaculos.push_back(Obstaculo(200, 520, 80, 80));
    obstaculos.push_back(Obstaculo(520, 520, 80, 80));

    // (x, y, vx, vy, masa, radio)
    particulas.push_back(movimientoParticula(40, 40, 60, 90, 50.0, 15.0));
    particulas.push_back(movimientoParticula(720, 40, -60, 90, 50.0, 15.0));
    particulas.push_back(movimientoParticula(40, 720, 60, -90, 50.0, 15.0));
    particulas.push_back(movimientoParticula(720, 720, -60, -90, 50.0, 15.0));

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::actualizarSimulacion);
    timer->start(20);
}

MainWindow::~MainWindow() {}

double MainWindow::distancia(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), Qt::white);

    painter.setBrush(Qt::gray);
    painter.setPen(Qt::black);
    for(const auto &obs : obstaculos) {
        painter.drawRect(obs.getX(), obs.getY(), obs.getW(), obs.getH());
    }
    painter.setBrush(Qt::red);
    painter.setPen(Qt::black);
    for(const auto &p : particulas) {
        painter.drawEllipse(QPointF(p.getPosx(), p.getPosy()), p.getRadio(), p.getRadio());
    }
}

void MainWindow::actualizarSimulacion()
{
    for (size_t i = 0; i < particulas.size(); i++) {
        particulas[i].calcularPosicion();
        particulas[i].aplicarAceleracion();

        // colisiones con bordes
        if (particulas[i].getPosx() - particulas[i].getRadio() < 0) {
            particulas[i].setVelx(-particulas[i].getVelx());
            particulas[i].setPosx(particulas[i].getRadio());
        }
        if (particulas[i].getPosx() + particulas[i].getRadio() > widthBox) {
            particulas[i].setVelx(-particulas[i].getVelx());
            particulas[i].setPosx(widthBox - particulas[i].getRadio());
        }
        if (particulas[i].getPosy() - particulas[i].getRadio() < 0) {
            particulas[i].setVely(-particulas[i].getVely());
            particulas[i].setPosy(particulas[i].getRadio());
        }
        if (particulas[i].getPosy() + particulas[i].getRadio() > heightBox) {
            particulas[i].setVely(-particulas[i].getVely());
            particulas[i].setPosy(heightBox - particulas[i].getRadio());
        }

        // colisiones con obstaculos
        for (const auto& obs : obstaculos) {
            double pX = particulas[i].getPosx();
            double pY = particulas[i].getPosy();
            double pR = particulas[i].getRadio();
            double oX = obs.getX();
            double oY = obs.getY();
            double oW = obs.getW();
            double oH = obs.getH();

            if (pX + pR > oX && pX - pR < oX + oW &&
                pY + pR > oY && pY - pR < oY + oH) {

                double solapamientoIzq = (pX + pR) - oX;
                double solapamientoDer = (oX + oW) - (pX - pR);
                double solapamientoArr = (pY + pR) - oY;
                double salapamientoAba = (oY + oH) - (pY - pR);

                double minSolapX = min(solapamientoIzq, solapamientoDer);
                double minSolapY = min(solapamientoArr, salapamientoAba);

                if (minSolapX < minSolapY) {
                    particulas[i].setVelx(-particulas[i].getVelx() * e);
                    if (solapamientoIzq < solapamientoDer) particulas[i].setPosx(oX - pR);
                    else particulas[i].setPosx(oX + oW + pR);
                } else {
                    particulas[i].setVely(-particulas[i].getVely() * e);
                    if (solapamientoArr < salapamientoAba) particulas[i].setPosy(oY - pR);
                    else particulas[i].setPosy(oY + oH + pR);
                }
            }
        }
    }

    // colisiones entre particulas
    for (size_t i = 0; i < particulas.size(); i++) {
        for (size_t j = i + 1; j < particulas.size(); ) {
            double d = distancia(particulas[i].getPosx(), particulas[i].getPosy(),
                                 particulas[j].getPosx(), particulas[j].getPosy());

            if (d < (particulas[i].getRadio() + particulas[j].getRadio())) {
                double m1 = particulas[i].getMasa();
                double m2 = particulas[j].getMasa();
                double M = m1 + m2;

                double v1x = particulas[i].getVelx(); double v1y = particulas[i].getVely();
                double v2x = particulas[j].getVelx(); double v2y = particulas[j].getVely();

                double vf_x = (m1*v1x + m2*v2x) / M;
                double vf_y = (m1*v1y + m2*v2y) / M;

                double newX = (particulas[i].getPosx() + particulas[j].getPosx()) / 2.0;
                double newY = (particulas[i].getPosy() + particulas[j].getPosy()) / 2.0;
                double newRadio = sqrt(pow(particulas[i].getRadio(),2) + pow(particulas[j].getRadio(),2));

                particulas[i] = movimientoParticula(newX, newY, vf_x, vf_y, M, newRadio);

                particulas.erase(particulas.begin() + j);

            } else {
                j++;
            }
        }
    }
    update();
}

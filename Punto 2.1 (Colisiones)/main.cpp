#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include "moviminetoparticula.h"
#include "obstaculo.h"

using namespace std;

double distancia(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}
/*
px, py, pr son posiciones
ox, py, ow, oh son las propiedades de las cajas
Solapamiento: penetrasion en un bloque
 */


int main()
{
    ofstream fout("simulacion.txt");
    double widthBox = 200.0;
    double heightBox = 200.0;

    double e = 0.7;

    //obstaculos
    vector<Obstaculo> obstaculos;
    obstaculos.push_back(Obstaculo(50, 50, 20, 20));
    obstaculos.push_back(Obstaculo(130, 50, 20, 20));
    obstaculos.push_back(Obstaculo(50, 130, 20, 20));
    obstaculos.push_back(Obstaculo(130, 130, 20, 20));

    vector<movimientoParticula> particulas;

    // (x, y, vx, vy, masa, radio)
    particulas.push_back(movimientoParticula(10, 10, 20, 30, 10.0, 2.0));
    particulas.push_back(movimientoParticula(180, 10, -20, 30, 10.0, 2.0));
    particulas.push_back(movimientoParticula(10, 180, 20, -30, 10.0, 2.0));
    particulas.push_back(movimientoParticula(180, 180, -20, -30, 10.0, 2.0));

    fout << "Tiempo\t";
    for (size_t i = 0; i < particulas.size(); ++i) {
        fout << "P" << i+1 << "_X\tP" << i+1 << "_Y\t";
    }
    fout << endl;

    double tiempo_simulado = 0.0;
    double dt = 0.05;

    while (tiempo_simulado < 100.0) {
        fout << tiempo_simulado << "\t";
        for (size_t i = 0; i < particulas.size(); i++) {
            fout << particulas[i].getPosx() << "\t" << particulas[i].getPosy() << "\t";
        }
        fout << endl;

        for (size_t i = 0; i < particulas.size(); i++) {
            particulas[i].calcularPosicion();
            particulas[i].aplicarAceleracion();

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
        for (size_t i = 0; i < particulas.size(); i++) {
            for (size_t j = i + 1; j < particulas.size(); ) {
                double d = distancia(particulas[i].getPosx(), particulas[i].getPosy(),
                                     particulas[j].getPosx(), particulas[j].getPosy());

                if (d < (particulas[i].getRadio() + particulas[j].getRadio())) {
                    //Fusion
                    double m1 = particulas[i].getMasa();
                    double m2 = particulas[j].getMasa();
                    double M = m1 + m2;

                    // Conservacion del momento lineal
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

        tiempo_simulado += dt;
    }

    fout.close();
    cout << "Simulacion finalizada. Datos guardados en simulacion.txt" << endl;
    return 0;
}

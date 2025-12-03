#ifndef MOVIMIENTOPARTICULA_H
#define MOVIMIENTOPARTICULA_H

#include <cmath>

class movimientoParticula
{
private:
    double posx, posy;
    double velx, vely;
    double masa;
    double radio;
    double tiempo;
    double g;

public:
    movimientoParticula();
    movimientoParticula(double x, double y, double vx, double vy, double m, double r);

    void calcularPosicion();
    void aplicarAceleracion();

    double getVelx() const;
    double getVely() const;
    double getPosx() const;
    double getPosy() const;
    double getMasa() const;
    double getRadio() const;

    void setVelx(double v);
    void setVely(double v);
    void setPosx(double p);
    void setPosy(double p);

    // ELIMINADO: QRectF boundingRect() const override;
    // ELIMINADO: void paint(...) override;
};

#endif // MOVIMIENTOPARTICULA_H

#include "moviminetoparticula.h"

movimientoParticula::movimientoParticula()
{
}

movimientoParticula::movimientoParticula(double x, double y, double vx, double vy, double m, double r)
{
    posx = x;
    posy = y;
    velx = vx;
    vely = vy;
    masa = m;
    radio = r;
    tiempo = 0.05;
    g = 0;
}

double movimientoParticula::getPosx() const { return posx; }
double movimientoParticula::getPosy() const { return posy; }
double movimientoParticula::getVelx() const { return velx; }
double movimientoParticula::getVely() const { return vely; }
double movimientoParticula::getMasa() const { return masa; }
double movimientoParticula::getRadio() const { return radio; }

void movimientoParticula::setVelx(double v) { velx = v; }
void movimientoParticula::setVely(double v) { vely = v; }

void movimientoParticula::setPosx(double p) { posx = p; }
void movimientoParticula::setPosy(double p) { posy = p; }

void movimientoParticula::aplicarAceleracion()
{
    vely += g * tiempo;
}

void movimientoParticula::calcularPosicion()
{
    posx += velx * tiempo;
    posy += vely * tiempo;
}

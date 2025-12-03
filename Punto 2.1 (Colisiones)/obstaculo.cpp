#include "obstaculo.h"

Obstaculo::Obstaculo(double x, double y, double w, double h)
{
    posx = x;
    posy = y;
    ancho = w;
    alto = h;
}

double Obstaculo::getX() const
{
    return posx;
}

double Obstaculo::getY() const
{
    return posy;
}

double Obstaculo::getW() const
{
    return ancho;
}

double Obstaculo::getH() const
{
    return alto;
}

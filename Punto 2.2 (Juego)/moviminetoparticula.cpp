#include "moviminetoparticula.h"

moviminetoparticula::moviminetoparticula(double x, double y, double vx, double vy, double m, double r, QColor color)
{
    posx = x;
    posy = y;
    velx = vx;
    vely = vy;
    masa = m;
    radio = r;
    brushColor = color;
    g = 9.8;
    setPos(posx, posy);
}

void moviminetoparticula::calcularPosicion(double dt)
{
    posx += velx * dt;
    posy += vely * dt;
    setPos(posx, posy);
}

void moviminetoparticula::aplicarAceleracion(double dt)
{
    vely += g * dt;
}

double moviminetoparticula::getVelx() const { return velx; }
double moviminetoparticula::getVely() const { return vely; }
double moviminetoparticula::getPosx() const { return posx; }
double moviminetoparticula::getPosy() const { return posy; }
double moviminetoparticula::getRadio() const { return radio; }
double moviminetoparticula::getMasa() const { return masa; }

void moviminetoparticula::setVelx(double v) { velx = v; }
void moviminetoparticula::setVely(double v) { vely = v; }

void moviminetoparticula::setPosx(double p) {
    posx = p;
    setPos(posx, posy);
}

void moviminetoparticula::setPosy(double p) {
    posy = p;
    setPos(posx, posy);
}

QRectF moviminetoparticula::boundingRect() const
{
    return QRectF(-radio, -radio, 2*radio, 2*radio);
}

void moviminetoparticula::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->setBrush(brushColor);
    painter->setPen(Qt::black);
    painter->drawEllipse(-radio, -radio, 2*radio, 2*radio);
}

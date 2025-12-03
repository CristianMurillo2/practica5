#include "obstaculo.h"

obstaculo::obstaculo(double x, double y, double w, double h, double vidaInicial)
{
    posx = x;
    posy = y;
    this->w = w;
    this->h = h;
    this->vida = vidaInicial;
    setPos(posx, posy);
}

double obstaculo::getW() const { return w; }
double obstaculo::getH() const { return h; }

QRectF obstaculo::boundingRect() const
{
    return QRectF(0, 0, w, h);
}

bool obstaculo::recibirDano(double cantidad)
{
    vida -= cantidad;
    return (vida <= 0);
}

void obstaculo::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->setBrush(Qt::gray);
    painter->setPen(Qt::black);
    painter->drawRect(0, 0, w, h);
}



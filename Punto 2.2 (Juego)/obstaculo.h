#ifndef OBSTACULO_H
#define OBSTACULO_H

#include <QGraphicsItem>
#include <QPainter>

class obstaculo : public QGraphicsItem
{
public:
    obstaculo(double x, double y, double w, double h, double vidaInicial = 100);

    double getW() const;
    double getH() const;

    bool recibirDano(double cantidad);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

private:
    double posx, posy;
    double w, h;
    double vida;
};

#endif // OBSTACULO_H

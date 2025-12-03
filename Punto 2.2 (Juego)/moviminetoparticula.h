#ifndef MOVIMINETOPARTICULA_H
#define MOVIMINETOPARTICULA_H

#include <QGraphicsItem>
#include <QPainter>

class moviminetoparticula : public QGraphicsItem
{
public:
    moviminetoparticula(double x, double y, double vx, double vy, double m, double r, QColor color = Qt::blue);

    void calcularPosicion(double dt);
    void aplicarAceleracion(double dt);

    double getVelx() const;
    double getVely() const;
    double getPosx() const;
    double getPosy() const;
    double getRadio() const;
    double getMasa() const;

    void setVelx(double v);
    void setVely(double v);
    void setPosx(double p);
    void setPosy(double p);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

private:
    double posx, posy;
    double velx, vely;
    double masa;
    double radio;
    double g;
    QColor brushColor;
};

#endif // MOVIMINETOPARTICULA_H

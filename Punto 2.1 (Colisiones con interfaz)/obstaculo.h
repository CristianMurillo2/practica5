#ifndef OBSTACULO_H
#define OBSTACULO_H

class Obstaculo {
private:
    double posx;
    double posy;
    double ancho;
    double alto;

public:
    Obstaculo(double x, double y, double w, double h);

    double getX() const;
    double getY() const;
    double getW() const;
    double getH() const;
};

#endif // OBSTACULO_H

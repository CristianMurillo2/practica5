# --- ARCHIVO: practica5.pro ---

TEMPLATE = app
CONFIG += c++17

# ESTA LINEA ES LA CLAVE: Añade el modulo de widgets y gui
QT += core gui widgets

# Elimina o comenta cualquier línea que diga 'CONFIG -= qt' o 'QT -= gui'
# CONFIG -= qt  <-- BORRAR O COMENTAR ESTO SI EXISTE

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    moviminetoparticula.cpp \
    obstaculo.cpp

HEADERS += \
    mainwindow.h \
    moviminetoparticula.h \
    obstaculo.h

# Si tienes un archivo .ui, déjalo aquí, aunque no lo usemos en el código
FORMS += \
    mainwindow.ui

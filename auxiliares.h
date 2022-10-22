
//
// Este archivo contiene las declaraciones de las funciones auxiliares
// que ustedes necesiten implementar. Tienen que coincidir con el código
// de esas mismas funciones, que estará en auxiliares.cpp
//

#pragma once   // esta línea es para que el archivo se incluya una sola vez

#include "definiciones.h"

bool coordenadaDentroDelTablero(int, int);

bool posicionValida(pos, int);

bool hayMinaEnPosicion(tablero&, pos);

bool posicionYaJugada(pos, jugadas&);

bool posicionConBandera(pos, banderitas&);

int minasAlrededorDeJugada(pos, jugadas&);

bool esAdyacenteA121(pos, jugadas&);

bool es121Vertical(pos, jugadas&);

bool es121Horizontal(pos, jugadas&);
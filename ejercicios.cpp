//
// Este archivo contiene las definiciones de las funciones que implementan los ejercicios
//

#include <stdio.h>
#include <iostream>

#include "definiciones.h"
#include "ejercicios.h"
#include "auxiliares.h"

using namespace std;

/******++++**************************** EJERCICIO minasAdyacentes ***********+++***********************/
/** O(1), ya que ambos ciclos iteran 3 veces, dando un total de 9 iteraciones que no cambian según el tamaño
 *  del tablero.
 */
int minasAdyacentes(tablero &t, pos p) {
    int res = 0;
    for (int i = p.first - 1; i <= p.first + 1; i++) {
        for (int j = p.second - 1; j <= p.second + 1; j++) {
            if (i == p.first && j == p.second)
                continue;
            if (posicionValida(pos(i, j), t.size()) && t[i][j] == cMINA)
                res++;
        }
    }
    return res;
}

/******++++**************************** EJERCICIO plantarBanderita ***********+++***********************/
/** Sea n = |b|. Entonces, esta función posee complejidad O(n), ya que en el peor caso, en el cual
 *  la posición ya fue marcada, recorre toda la lista b exactamente 1 vez, tomando un tiempo O(1) sobre
 *  cada elemento.
 */
void cambiarBanderita(tablero &t, jugadas &j, pos p, banderitas &b) {
    int i = 0;
    while (i < b.size() && (b[i].first != p.first || b[i].second != p.second))
        i++;
    if (i == b.size())
        b.push_back(p);
    else {
        /** Recorre el resto de b desde la posición i hasta el final, con tal de mover todos los elementos una
         *  posición detras y luego borrar el último elemento. "En total" se recorre toda la lista de banderas
         *  una vez, tomando un tiempo O(1) sobre cada elemento.
         */
        while (i < b.size() - 1) {
            b[i] = b[i + 1];
            i++;
        }
        b.pop_back();
    }
}

/******++++**************************** EJERCICIO perdio ***********+++***********************/
/** Sea n = |j|. Entonces el algoritmo tiene complejidad O(n) ya que recorre cada elemento de j a lo sumo una vez y se
 *  pierde un tiempo O(1) en cada elemento. En el peor caso, en el cual el jugador todavía no perdió, se recorre cada
 *  elemento exactamente una vez.
 */
bool perdio(tablero &t, jugadas &j) {
    int i = 0;
    while (i < j.size() && !hayMinaEnPosicion(t, j[i].first))
        i++;
    return i < j.size();
}

/******++++**************************** EJERCICIO gano ***********+++***********************/
/** Sea n = |t| y m = |j|. Entonces la complejidad del algoritmo es O(n^2+m) = O(2n^2) = O(n^2), ya que se
 *  recorre cada posición del tablero de tamaño n*n exactamente una vez y luego se recorre cada elemento del
 *  registro de jugadas de longitud m a lo sumo una vez (y exactamente una vez en caso de que el jugador no
 *  haya perdido). Como m es a lo sumo n^2 (no puede haber mas jugadas que celdas en el tablero por la
 *  precondición dada), m = O(n^2), justificando lo dicho.
 */
bool gano(tablero &t, jugadas &j) {
    int cantidadDeCeldasVacías = 0;
    int n = t.size();
    int m = j.size();

    // Recorre t
    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            if (t[x][y] == cVACIA)
                cantidadDeCeldasVacías++;
        }
    }

    int i = 0;
    // Recorre j
    while (i < m && t[j[i].first.first][j[i].first.second] == cVACIA) {
        i++;
        cantidadDeCeldasVacías--;
    }

    return i == m && cantidadDeCeldasVacías == 0;
}

/******++++**************************** EJERCICIO jugarPlus ***********+++***********************/
/** Sea n = |t| (el tablero posee tamaño n*n), k = |j| y l = |b|. Primero analizamos la complejidad
 *  de explorar todas las celdas libres adyacentes a la posición a jugar. Inicialmente, posicionesAConsiderar
 *  posee solo la posición a jugar, que por la precondición dada se sabe que es válida. Considerando el peor
 *  caso, en el cual toda celda está libre de minas (ya que se considerará toda celda al menos 1 vez),
 *  toda celda desbloqueará todas las que la rodeen, la cual pueden ser a lo sumo 8 celdas (tomando en cuenta
 *  los bordes del tablero). Como toda celda desbloquea a las que tiene alrededor, cada celda puede llegar a
 *  "descubrir" (ubicar en posicionesAConsiderar) a la celda que la descubrió inicialmente. Por lo tanto, cada
 *  celda puede ser "considerada" a lo sumo 8 veces (una constante) por el algoritmo, ya que sus 8 celdas
 *  vecinas pueden "descubrirla". Ahora queda analizar cuanto tiempo toma "considerar" cada celda. Debido a
 *  que por cada celda a "considerar" se llaman a las funciones auxiliares posicionValida (de complejidad
 *  O(1)), posicionYaJugada (de complejidad O(k)), posicionConBandera (de complejidad O(l)) y minasAdyacentes
 *  (de complejidad O(1)) e itera sobre las 8 celdas vecinas exactamente una vez para "descubrirlas" (lo cual conlleva
 *  una complejidad O(1)), se suma un tiempo perteneciente a la complejidad O(k+l). Por lo tanto, se resuelve que el
 *  algoritmo tiene complejidad computacional O(n^2*(k+l)). Como se dijo en el ejercicio "gano", tanto k como l pueden
 *  ser a lo sumo n^2 (no puede jugarse ni plantar bandera en posiciones fuera del tablero y no se puede jugar en una
 *  celda marcada ni viceversa), O(k+l) = O(n^2), por lo que el algoritmo tiene complejidad O(n^2*(k+l)) = O(n^2*n^2) =
 *  O(n^4).
 */
void jugarPlus(tablero &t, banderitas &b, pos p, jugadas &j) {
    // Si tiene una mina, nunca vamos a revelar más posiciones que la jugada
    if (hayMinaEnPosicion(t, p)) {
        j.push_back(jugada(p, minasAdyacentes(t, p)));
        return;
    }

    // Mantiene todas las celdas adyacentes a las celdas previamente
    // analizadas que no tenían minas alrededor.
    vector<pos> posicionesAConsiderar;
    posicionesAConsiderar.push_back(p);

    // Itera hasta que no haya celda adyacente a una sin minas alrededor sin considerar.
    while (!posicionesAConsiderar.empty()) {
        pos cursor = posicionesAConsiderar[posicionesAConsiderar.size() - 1];
        posicionesAConsiderar.pop_back();
        if (!posicionValida(cursor, t.size()))
            continue;                           //O(1)
        if (posicionYaJugada(cursor, j))
            continue;                           //O(k)
        if (posicionConBandera(cursor, b))
            continue;                           //O(l)
        int minasCercaDeCursor = minasAdyacentes(t, cursor);  //O(1)
        if (minasCercaDeCursor == 0) {
            //O(1), itera un numero constante de veces (3).
            for (int x = cursor.first - 1; x <= cursor.first + 1; x++) {
                for (int y = cursor.second - 1; y <= cursor.second + 1; y++) { //O(1)
                    if (x == cursor.first && y == cursor.second)
                        continue;
                    posicionesAConsiderar.push_back(pos(x, y));
                }
            }
        }
        j.push_back(jugada(cursor, minasCercaDeCursor));
    }
}

/******++++**************************** EJERCICIO sugerirAutomatico121 ***********+++***********************/
/** Sea n = |t|, k = |j|, l = |b|. Entonces, esta función posee complejidad O(n^2*(k+l)), ya que se recorre
 *  a lo sumo 1 vez (y exactamente 1 vez en el peor caso, que el tablero no tenga una posición sugerible) cada
 *  celda del tablero de tamaño n*n, y para cada celda se llama a las funciones auxiliares posicionYaJugada
 *  (de complejidad O(k)), posicionConBandera (de complejidad O(l)) y esAdyacenteA121 (de complejidad O(k)),
 *  que en total consumen un tiempo perteneciente a O(l+k) (O(k)+O(l)+O(k)=O(k+l)). Como se dijo en el ejercicio
 *  "gano", tanto k como l pueden ser a lo sumo n^2 (no puede jugarse ni plantar bandera en posiciones fuera del
 *  tablero y no se puede jugar en una celda marcada ni viceversa), O(k+l) = O(n^2), por lo que el algoritmo tiene
 *  complejidad O(n^2*(k+l)) = O(n^2*n^2) = O(n^4).
 */
bool sugerirAutomatico121(tablero &t, banderitas &b, jugadas &j, pos &p) {
    int n = t.size();
    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) { // Recorre t
            pos posicionActual(x, y);
            if (!posicionYaJugada(posicionActual, j) && !posicionConBandera(posicionActual, b)
                && esAdyacenteA121(posicionActual, j)) {
                p = posicionActual;
                return true;
            }
        }
    }

    return false;
}

//
// Este archivo contiene las definiciones de las funciones auxiliares
// que ustedes necesiten implementar. Tienen que coincidir con las 
// declaraciones de auxiliares.h
//

#include <iostream>

#include "definiciones.h"
#include "ejercicios.h"
#include "auxiliares.h"

using namespace std;

/** O(1), ya que no hay ciclos.
 */
bool coordenadaDentroDelTablero(int c, int n) {
    return c >= 0 && c < n;
}

/** O(1), ya que no hay ciclos.
 */
bool posicionValida(pos p, int n) {
    return coordenadaDentroDelTablero(p.first, n)
        && coordenadaDentroDelTablero(p.second, n);
}

/** O(1), ya que no hay ciclos.
 */
bool hayMinaEnPosicion(tablero &t, pos p) {
    return t[p.first][p.second] == cMINA;
}

/** Sea m = |j|. Entonces el algoritmo tiene complejidad O(m), ya que recorre en el peor de los casos
 *  (el caso donde la posición no fue jugada) cada elemento de j exactamente 1 vez. Sea n la longitud del
 *  tablero (de tamaño n*n), entonces m = O(n^2), ya que se puede jugar en a lo sumo n^2 posiciones válidas.
 *  Por lo tanto, la complejidad es O(n^2).
 */
bool posicionYaJugada(pos p, jugadas &j) {
    int i = 0;
    int n = j.size();
    while (i < n && (j[i].first.first != p.first || j[i].first.second != p.second)) i++; // Recorre j
    return i < n;
}

/** Sea m = |b|. Entonces el algoritmo tiene complejidad O(m), ya que recorre en el peor de los casos
 *  (el caso donde la posición no posee bandera) cada elemento de b exactamente 1 vez. Sea n la longitud del
 *  tablero (de tamaño n*n), entonces m = O(n^2), ya que se puede marcar en a lo sumo n^2 posiciones válidas.
 *  Por lo tanto, la complejidad es O(n^2).
 */
bool posicionConBandera(pos p, banderitas &b) {
    int i = 0;
    int n = b.size();
    while (i < n && (b[i].first != p.first || b[i].second != p.second)) i++; // Recorre b
    return i < n;
}

/** Sea n = |j|. Entonces el algoritmo tiene complejidad O(n), ya que recorre en el peor de los casos
 *  (el caso donde la posición no fue jugada) cada elemento de j exactamente 1 vez, usando un tiempo O(1)
 *  sobre cada elemento.
 */
int minasAlrededorDeJugada(pos p, jugadas &j) {
    int i = 0;
    int n = j.size();
    while (i < n && (j[i].first.first != p.first || j[i].first.second != p.second)) i++; // Recorre j
    if (i < n) return j[i].second;
    else return -1; // Devuelve -1 en caso de que la posición no haya sido jugada o sea imposible de jugarla.
}

/** Sea n = |j|.Entonces, la complejidad de esta función es O(n), ya que puede llamar en el peor de los casos
 *  (que no sea adyacente a un patrón 121) 2 veces a es121Vertical y 2 veces a es121Horizontal, ambas con
 *  complejidad O(n), donde n es la longitud de j. Como el numero de llamadas de funciones auxiliares está
 *  acotada por una constante (en este caso 4) y las mismas poseen complejidad O(n), se justifica lo dicho.
 *  Se podría decir que esta función puede llamar a lo sumo 12 veces a minasAlrededorDeJugada (3 por cada
 *  función auxiliar usada), la cual recorre a lo sumo 1 vez a j, por lo que al estar estas llamadas acotadas
 *  por una constante se justifica la complejidad anteriormente dicha (O(12n)=O(n)).
 */
bool esAdyacenteA121(pos p, jugadas &j) {
    return
        es121Horizontal(pos(p.first - 1, p.second), j) ||
        es121Horizontal(pos(p.first + 1, p.second), j) ||
        es121Vertical(pos(p.first, p.second - 1), j) ||
        es121Vertical(pos(p.first, p.second + 1), j);
}

/** O(n), ya que puede llamar en el peor de los casos (que se forme el patrón 121) 3 veces a
 *  minasAlrededorDeJugada, con complejidad O(n), donde n es la longitud de j;
 */
bool es121Vertical(pos p, jugadas &j) {
    return
        minasAlrededorDeJugada(pos(p.first - 1, p.second), j) == 1 &&
        minasAlrededorDeJugada(p, j) == 2 &&
        minasAlrededorDeJugada(pos(p.first + 1, p.second), j) == 1;
}

/** O(n), ya que puede llamar en el peor de los casos (que se forme el patrón 121) 3 veces a
 *  minasAlrededorDeJugada, con complejidad O(n), donde n es la longitud de j;
 */
bool es121Horizontal(pos p, jugadas &j) {
    return
        minasAlrededorDeJugada(pos(p.first, p.second - 1), j) == 1 &&
        minasAlrededorDeJugada(p, j) == 2 &&
        minasAlrededorDeJugada(pos(p.first, p.second + 1), j) == 1;
}
# Pregunta sobre complejidad

-*¿Qué pasaría si la estructura "jugadas" fuera una matriz conteniendo en cada posición
la cantidad de minas adyacentes (o -1 si la casilla no fue jugada)? ¿Afectaría eso a la complejidad temporal de peor
caso de los procedimientos jugarPlus y sugerirAutomatico121? ¿Se les ocurre algún otro cambio en las estructuras
que mejoren la compleijdad?*

Definitivamente, agregar una matriz secundaria para almacenar las jugadas reduciría la complejidad computacional
de algunas funciones que recorran alguna lista de jugadas, disminuyendo a cada recorrido de tales listas de O(k) a O(1),
a cambio de aumentar el espacio requerido de O(k) a O(n^2) (donde k = |jugadas| y n = longitud horizontal o vertical del
tablero.

Lo mismo se podría hacer con las listas de banderitas, con una matriz booleana con verdadero en cada celda sii
hay una bandera en tal posición, y el mismo efecto se lograría con cada función que recorra tales listas.

En caso de hacer tales cambios, las complejidades quedarían así, con n = longitud de un lado del tablero, k = |jugadas|
y l = |banderitas| (en caso de no mencionar una función, esta mantiene la complejidad anterior al cambio):

-**cambiarBanderita**: O(l) -> O(1)

-**perdio**: O(k) -> O(n^2) *(Ahora se debe recorrer todo el tablero comprobando que toda celda que no tenga -1 tampoco
tenga mina, lo cual conlleva a un aumento de la complejidad, aunque de todos modos la longitud la lista de jugadas está
acotada por el tamaño del tablero, o sea, O(k)=O(n^2))*

-**gano**: Se mantiene en O(n^2) *(Aunque ahora en realidad la función tardaría más, ya que hay más elementos para
representar el mismo estado de las jugadas de la partida)*

-**jugarPlus**: O(n^2*(k+l))=O(n^4)-> O(n^2) *(Ya que ahora se puede comprobar si una posición está disponible para ser
jugada en tiempo constante)*

-**sugerirAutomatico121**: O(n^2*(k+l))=O(n^4)-> O(n^2) *(Por la misma razón anterior)*

-**posicionYaJugada**: O(k) -> O(1) *(Solo es comprobar si cierta celda específica en la matríz asociada es -1 o no, lo
cual se puede lograr en tiempo constante)*

-**posicionConBandera**: O(l) -> O(1) *(Similar a lo anterior)*

-**minasAlrededorDeJugada**: O(k) -> O(1) *(Es retornar el valor de la celda en la tabla asociada)*

--**esAdyacenteA121**, -**es121Vertical**, -**es121Horizontal**: O(k) -> O(1) *(Por la misma razón anterior, aunque
ahora hay que comprobar que las posiciones adyacentes estén dentro del tablero)*
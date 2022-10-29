// Tests para la función sugerir121.
// Ver el archovo README.md para ayuda

#include "../ejercicios.h"
#include "../auxiliares.h"
#include "gtest/gtest.h"

using namespace std;

// Sin patrón 1-2-1
// ┌───┬───┬───┬───┬───┐
// │ * │ * │ 2 │ 1 │ 1 │
// ├───┼───┼───┼───┼───┤
// │ 3 │ 3 │ 3 │ * │ 1 │
// ├───┼───┼───┼───┼───┤
// │ 1 │ * │ 2 │ 1 │ 1 │
// ├───┼───┼───┼───┼───┤
// │ 2 │ 3 │ 2 │ 1 │ 0 │
// ├───┼───┼───┼───┼───┤
// │ * │ 2 │ * │ 1 │ 0 │
// └───┴───┴───┴───┴───┘
// Con patrón 1-2-1
// ┌───┬───┬───┬───┬───┐
// │ * │ * │ 2 │ * │ 1 │
// ├───┼───┼───┼───┼───┤
// │ 3 │ 3 │ 3 │ 1 │ 1 │
// ├───┼───┼───┼───┼───┤
// │ 1 │ * │ 1 │ 0 │ 0 │
// ├───┼───┼───┼───┼───┤
// │ 1 │ 1 │ 2 │ 1 │ 1 │
// ├───┼───┼───┼───┼───┤
// │ 0 │ 0 │ 1 │ * │ 1 │
// └───┴───┴───┴───┴───┘
// Con varios patrones 1-2-1
// ┌───┬───┬───┬───┬───┐
// │ * │ * │ 1 │ 0 │ 0 │
// ├───┼───┼───┼───┼───┤
// │ 3 │ 3 │ 2 │ 0 │ 0 │
// ├───┼───┼───┼───┼───┤
// │ 1 │ * │ 1 │ 0 │ 0 │
// ├───┼───┼───┼───┼───┤
// │ 1 │ 1 │ 2 │ 1 │ 1 │
// ├───┼───┼───┼───┼───┤
// │ 0 │ 0 │ 1 │ * │ 1 │
// └───┴───┴───┴───┴───┘

tablero sugerir121TSinPatron = {
        { cMINA,  cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cMINA,  cVACIA },
        { cVACIA, cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cMINA,  cVACIA, cMINA,  cVACIA, cVACIA },
};
tablero sugerir121TConPatron = {
        { cMINA,  cMINA,  cVACIA, cMINA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA,  cVACIA },
        { cVACIA, cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cVACIA,  cVACIA, cVACIA,  cMINA, cVACIA },
};
tablero sugerir121TConMultiplesPatrones = {
        { cMINA,  cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA,  cVACIA },
        { cVACIA, cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cVACIA,  cVACIA, cVACIA,  cMINA, cVACIA },
};


TEST(sugerir121TEST, sinPatron){
    jugadas j = {
            jugada(pos(0, 2), 2),jugada(pos(0, 4), 1),
            jugada(pos(1, 0), 3),jugada(pos(1, 1), 3),jugada(pos(1, 2), 3),jugada(pos(1, 4), 1),
            jugada(pos(2, 0), 1),jugada(pos(2, 2), 2),jugada(pos(2, 3), 1),jugada(pos(2, 4), 1),
            jugada(pos(3, 0), 2),jugada(pos(3, 1), 3),jugada(pos(3, 2), 2),jugada(pos(3, 3), 1),jugada(pos(3, 4), 0),
            jugada(pos(4, 1), 2),jugada(pos(4, 3), 1),jugada(pos(4, 4), 0),
    };
    banderitas b = {
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TSinPatron, b, j, p);
    ASSERT_FALSE(f);
}

TEST(sugerir121TEST, sinPatronSinJugadas){
    jugadas j = {
    };
    banderitas b = {
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TSinPatron, b, j, p);
    ASSERT_FALSE(f);
}

TEST(sugerir121TEST, conPatron){
    jugadas j = {
            jugada(pos(3, 2), 2),jugada(pos(2, 2), 1),jugada(pos(4, 2), 1),
            // Para testear que no afecten otras jugadas sin patrón.
            jugada(pos(1, 0), 3),jugada(pos(1, 1), 3),jugada(pos(0, 2), 2),
            jugada(pos(2, 0), 1),jugada(pos(1, 2), 1),jugada(pos(4, 1), 0),
            jugada(pos(1, 4), 1),jugada(pos(2, 4), 0),jugada(pos(3, 4), 1),
    };
    banderitas b = {
            // Para testear que no afecten las banderas en otras ubicaciones.
            pos(4, 0), pos(4, 4), pos(1, 2)
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TConPatron, b, j, p);
    ASSERT_TRUE(f);
    bool r = p.first==3&&(p.second==1||p.second==3);
    ASSERT_TRUE(r);
}

TEST(sugerir121TEST, conPatronPosicionesOcupadasConJugadas){
    jugadas j = {
            jugada(pos(3, 2), 2),jugada(pos(2, 2), 1),jugada(pos(4, 2), 1),
            // Para testear que no afecten otras jugadas sin patrón.
            jugada(pos(1, 0), 3),jugada(pos(1, 1), 3),jugada(pos(0, 2), 2),
            jugada(pos(2, 0), 1),jugada(pos(1, 2), 1),jugada(pos(4, 1), 0),
            jugada(pos(1, 4), 1),jugada(pos(2, 4), 0),jugada(pos(3, 4), 1),
            // Ubicaciones sugeribles.
            jugada(pos(3, 1), 1), jugada(pos(3, 3), 1)
    };
    banderitas b = {
            // Para testear que no afecten las banderas en otras ubicaciones.
            pos(4, 0), pos(4, 4), pos(1, 2)
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TConPatron, b, j, p);
    ASSERT_FALSE(f);
}

TEST(sugerir121TEST, conPatronPosicionesOcupadasConBanderas){
    jugadas j = {
            jugada(pos(3, 2), 2),jugada(pos(2, 2), 1),jugada(pos(4, 2), 1),
            // Para testear que no afecten otras jugadas sin patrón.
            jugada(pos(1, 0), 3),jugada(pos(1, 1), 3),jugada(pos(0, 2), 2),
            jugada(pos(2, 0), 1),jugada(pos(1, 2), 1),jugada(pos(4, 1), 0),
            jugada(pos(1, 4), 1),jugada(pos(2, 4), 0),jugada(pos(3, 4), 1),
            // Ubicaciones sugeribles.
            jugada(pos(3, 1), 1),
    };
    banderitas b = {
            // Para testear que no afecten las banderas en otras ubicaciones.
            pos(4, 0), pos(4, 4), pos(1, 2),
            // Ubicaciones sugeribles.
            pos(3, 3)
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TConPatron, b, j, p);
    ASSERT_FALSE(f);
}

TEST(sugerir121TEST, conPatronPosicionesOcupadasConJugadasYBanderas){
    jugadas j = {
            jugada(pos(3, 2), 2),jugada(pos(2, 2), 1),jugada(pos(4, 2), 1),
            // Para testear que no afecten otras jugadas sin patrón.
            jugada(pos(1, 0), 3),jugada(pos(1, 1), 3),jugada(pos(0, 2), 2),
            jugada(pos(2, 0), 1),jugada(pos(1, 2), 1),jugada(pos(4, 1), 0),
            jugada(pos(1, 4), 1),jugada(pos(2, 4), 0),jugada(pos(3, 4), 1)
    };
    banderitas b = {
            // Para testear que no afecten las banderas en otras ubicaciones.
            pos(4, 0), pos(4, 4), pos(1, 2),
            // Ubicaciones sugeribles.
            pos(3, 1), pos(3, 3)
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TConPatron, b, j, p);
    ASSERT_FALSE(f);
}

TEST(sugerir121TEST, multiplesPatrones){
    jugadas j = {
            jugada(pos(0, 2), 1),jugada(pos(1, 2), 2),jugada(pos(2, 2), 1),
            jugada(pos(3, 2), 2),jugada(pos(4, 2), 1)
    };
    banderitas b = {
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TConMultiplesPatrones, b, j, p);
    ASSERT_TRUE(f);
    bool r = (p.first==1&&(p.second==1||p.second==3))||(p.first==3&&(p.second==1||p.second==3));
    ASSERT_TRUE(r);
}

TEST(sugerir121TEST, multiplesPatronesUnoOcupado){
    jugadas j = {
            jugada(pos(0, 2), 1),jugada(pos(1, 2), 2),jugada(pos(2, 2), 1),
            jugada(pos(3, 2), 2),jugada(pos(4, 2), 1),
    };
    banderitas b = {
            //Primer patrón ocupado con banderas
            pos(1, 1), pos(1, 3)
    };
    pos p;
    bool f = sugerirAutomatico121(sugerir121TConMultiplesPatrones, b, j, p);
    ASSERT_TRUE(f);
    bool r = p.first==3&&(p.second==1||p.second==3);
    ASSERT_TRUE(r);
}
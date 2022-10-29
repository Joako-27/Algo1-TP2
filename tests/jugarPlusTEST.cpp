// Tests para la función jugarPlus.
// Ver el archovo README.md para ayuda

#include "../ejercicios.h"
#include "../auxiliares.h"
#include "gtest/gtest.h"

using namespace std;

// Uno solo desbloqueable en (1, 1)
// ┌───┬───┬───┬───┬───┐
// │ * │ * │ 3 │ 2 │ 1 │
// ├───┼───┼───┼───┼───┤
// │ * │ 5 │ * │ * │ 2 │
// ├───┼───┼───┼───┼───┤
// │ 2 │ * │ 3 │ 3 │ * │
// ├───┼───┼───┼───┼───┤
// │ 2 │ 3 │ 2 │ 2 │ 1 │
// ├───┼───┼───┼───┼───┤
// │ * │ 2 │ * │ 1 │ 0 │
// └───┴───┴───┴───┴───┘
// Varios desbloqueables
// ┌───┬───┬───┬───┬───┐
// │ * │ * │ * │ * │ * │
// ├───┼───┼───┼───┼───┤
// │ * │ 5 │ 3 │ 5 │ * │
// ├───┼───┼───┼───┼───┤
// │ * │ 3 │ 0 │ 3 │ * │
// ├───┼───┼───┼───┼───┤
// │ * │ 5 │ 3 │ 5 │ * │
// ├───┼───┼───┼───┼───┤
// │ * │ * │ * │ * │ * │
// └───┴───┴───┴───┴───┘

tablero jugarPlusTUnoDesbloqueable = {
        { cMINA,  cMINA,  cVACIA, cVACIA, cVACIA },
        { cMINA, cVACIA, cMINA, cMINA,  cVACIA },
        { cVACIA, cMINA,  cVACIA, cVACIA, cMINA },
        { cVACIA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cMINA,  cVACIA, cMINA,  cVACIA, cVACIA },
};
tablero jugarPlusTVariosDesbloqueables = {
        { cMINA,  cMINA,  cMINA, cMINA,   cMINA },
        { cMINA, cVACIA, cVACIA, cVACIA,  cMINA },
        { cMINA, cVACIA,  cVACIA, cVACIA, cMINA },
        { cMINA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cMINA,  cMINA, cMINA,  cMINA,   cMINA },
};

TEST(jugarPlusTEST, unoSoloDesbloqueable){
    jugadas j = {};
    banderitas b = {};
    pos p = pos(1,1);
    jugarPlus(jugarPlusTUnoDesbloqueable, b, p, j);
    ASSERT_EQ(j.size(), 1);
    ASSERT_EQ(j[0].first.first, 1);
    ASSERT_EQ(j[0].first.second, 1);
    ASSERT_EQ(j[0].second, 5);
}

TEST(jugarPlusTEST, variosDesbloqueables){
    jugadas j = {};
    banderitas b = {};
    pos p = pos(2,2);
    jugarPlus(jugarPlusTVariosDesbloqueables, b, p, j);
    ASSERT_EQ(j.size(), 9);
    ASSERT_TRUE(posicionYaJugada(pos(1, 1), j));
    ASSERT_TRUE(posicionYaJugada(pos(1, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(1, 3), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 1), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 3), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 1), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 3), j));
}

TEST(jugarPlusTEST, variosDesbloqueablesConBanderaEnAlgunas){
    jugadas j = {};
    banderitas b = {
            pos(1,1), pos(2,1)
    };
    pos p = pos(2,2);
    jugarPlus(jugarPlusTVariosDesbloqueables, b, p, j);
    ASSERT_EQ(j.size(), 7);
    ASSERT_TRUE(posicionConBandera(pos(1, 1), b));
    ASSERT_TRUE(posicionConBandera(pos(2, 1), b));
    ASSERT_EQ(b.size(), 2);
    ASSERT_TRUE(posicionYaJugada(pos(1, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(1, 3), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 3), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 1), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 3), j));
}

TEST(jugarPlusTEST, juegaEnUnaMina){
    jugadas j = {};
    banderitas b = {};
    jugarPlus(jugarPlusTUnoDesbloqueable, b, pos(0, 0), j);

    jugadas esperado = { jugada(pos(0, 0), 2)};
    ASSERT_EQ(j, esperado);
    ASSERT_TRUE(perdio(jugarPlusTUnoDesbloqueable, j));
}

TEST(jugarPlusTEST, jugarEnCeroAlLadoDePosicionDesbloqueada){
    jugadas j = {}, esperado = {jugada(pos(1, 1), 5)};
    banderitas b = {};
    jugarPlus(jugarPlusTVariosDesbloqueables, b, pos(1, 1), j);
    ASSERT_EQ(j, esperado);
    jugarPlus(jugarPlusTVariosDesbloqueables, b, pos(2, 2), j);
    ASSERT_EQ(j.size(), 9);
    ASSERT_TRUE(posicionYaJugada(pos(1, 1), j));
    ASSERT_TRUE(posicionYaJugada(pos(1, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(1, 3), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 1), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(2, 3), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 1), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 2), j));
    ASSERT_TRUE(posicionYaJugada(pos(3, 3), j));
}
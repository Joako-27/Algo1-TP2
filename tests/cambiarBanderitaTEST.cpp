// Tests para la función cambiarBanderita.
// Ver el archovo README.md para ayuda


#include "../ejercicios.h"
#include "../auxiliares.h"
#include "gtest/gtest.h"

using namespace std;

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

tablero banderitasT = {
        { cMINA,  cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cMINA,  cVACIA },
        { cVACIA, cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cMINA,  cVACIA, cMINA,  cVACIA, cVACIA },
};
jugadas banderitasJugadasValidas = {
};

TEST(cambiarBanderitaTEST, ponerBanderita){
    banderitas b = banderitas();
    cambiarBanderita(banderitasT, banderitasJugadasValidas, pos(1,0), b);
    ASSERT_EQ(b.size(), 1);
}

TEST(cambiarBanderitaTEST, sacarBanderita){
    banderitas b = banderitas({pos(0,0)});
    cambiarBanderita(banderitasT, banderitasJugadasValidas, pos(0,0), b);
    ASSERT_EQ(b.size(), 0);
}

TEST(cambiarBanderitaTEST, sacarBanderitaMasDeUnElemento){
    banderitas b = banderitas({pos(0,0), pos(0, 1)});
    cambiarBanderita(banderitasT, banderitasJugadasValidas, pos(0,0), b);
    ASSERT_EQ(b.size(), 1);
}

TEST(cambiarBanderitaTEST, sacarBanderitaNoEnPrimeraPosicion){
    banderitas b = banderitas({pos(0, 0), pos(0, 1), pos(0, 2), pos(0, 3)});
    cambiarBanderita(banderitasT, banderitasJugadasValidas, pos(0, 1), b);
    ASSERT_EQ(b, banderitas({pos(0, 0), pos(0, 2), pos(0, 3)}));
}
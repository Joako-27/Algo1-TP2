// Tests para la función perdio.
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

tablero perdioT = {
        { cMINA,  cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cMINA,  cVACIA },
        { cVACIA, cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cMINA,  cVACIA, cMINA,  cVACIA, cVACIA },
};

TEST(perdioTEST, partidaPerdida){
    jugadas j = jugadas({jugada(pos(0, 1), 1)});
    ASSERT_TRUE(perdio(perdioT, j));
}
TEST(perdioTEST, partidaEnCurso){
    jugadas j = jugadas({jugada(pos(0, 2), 2)});
    ASSERT_FALSE(perdio(perdioT, j));
}
TEST(perdioTEST, partidaSinJugadas){
    jugadas j = jugadas();
    ASSERT_FALSE(perdio(perdioT, j));
}
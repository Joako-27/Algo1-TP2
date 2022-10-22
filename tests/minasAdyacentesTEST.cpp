// Tests para la función minasAdyacentes.
// Ver el archivo README.md para ayuda

#include "../ejercicios.h"
#include "../auxiliares.h"
#include "../definiciones.h"
#include "gtest/gtest.h"

using namespace std;

tablero minasAdyacentesT = {
        { cMINA,  cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cMINA,  cVACIA },
        { cVACIA, cMINA,  cVACIA, cVACIA, cVACIA },
        { cVACIA, cVACIA, cVACIA, cVACIA, cVACIA },
        { cMINA,  cVACIA, cMINA,  cVACIA, cVACIA },
};

TEST(minasAdyacentesTEST, centro){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(2, 2)), 2);
}
TEST(minasAdyacentesTEST, centroMinado){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(2, 1)), 0);
}
TEST(minasAdyacentesTEST, lateralIzquierdo){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(2, 0)), 1);
}
TEST(minasAdyacentesTEST, lateralDerecho){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(2, 4)), 1);
}
TEST(minasAdyacentesTEST, lateralSuperior){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(0, 2)), 2);
}
TEST(minasAdyacentesTEST, lateralInferior){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(4, 2)), 0);
}
TEST(minasAdyacentesTEST, esquinaSuperiorIzquierda){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(0, 0)), 1);
}
TEST(minasAdyacentesTEST, esquinaInferiorDerecha){
    ASSERT_EQ(minasAdyacentes(minasAdyacentesT, pos(4, 4)), 0);
}
#include "alumno.h"
#include <stdio.h>

#define BUFFER_SIZE 100

int main(void) {

  alumno_t alumno = AlumnoCrear("Nahuel Ernesto", "Blanco Suarez", 42365688);

  char resultado[BUFFER_SIZE];
  int retorno = AlumnoSerializar(alumno, resultado, BUFFER_SIZE);

  if (retorno == -1) {

    printf("Error: espacio insuficiente\n");

  } else {
    printf("%s\n", resultado);
  }

  return 0;
}
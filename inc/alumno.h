#include <stddef.h>

#ifndef ALUMNO_H_
#define ALUMNO_H_

#define MAX_STR 30

typedef struct alumno_s * alumno_t;

alumno_t AlumnoCrear(const char *nombre, const char *apellido, int documento);
int AlumnoSerializar(const alumno_t alumno, char *buffer, size_t bytes);

#endif
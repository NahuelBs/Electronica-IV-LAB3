#include "alumno.h"
#include "config.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

struct alumno_s
{
  char nombre[MAX_STR];
  char apellido[MAX_STR];
  int documento;

  #ifdef STATIC_ALLOCATION

    bool ocupado;

  #endif
};

alumno_t AlumnoCrear(const char *nombre, const char *apellido, int documento){
  alumno_t self = NULL;

  #ifdef STATIC_ALLOCATION

    static struct alumno_s instances[MAX_INSTANCES] = {0};
    for(int i = 0; i < MAX_INSTANCES; i++){
    if(!instances[i].ocupado){
      instances[i].ocupado = true;
      self = &instances[i];
      break;
    }
  }
  #else

    self = malloc(sizeof(struct alumno_s));

  #endif

    if(self){

      strncpy(self->nombre, nombre, MAX_STR - 1);
        self->nombre[MAX_STR - 1] = '\0';
      strncpy(self->apellido, apellido, MAX_STR - 1);
      self->apellido[MAX_STR - 1] = '\0';
      self->documento = documento;
  }
  return self;
}

static int serializar_texto(const char *texto, char *buffer, size_t bytes);
static int serializar_numero(int numero, char *buffer, size_t bytes);

static int serializar_texto(const char *texto, char *buffer, size_t bytes) {

  int n = snprintf(buffer, bytes, "\"%s\"",texto);

  if (n < 0 || (size_t)n >= bytes)
    return -1;

  return n;
}

static int serializar_numero(int numero, char *buffer, size_t bytes) {

  int n = snprintf(buffer, bytes,"%d", numero);

  if (n < 0 || (size_t)n >= bytes)
    return -1;

  return n;
}

int AlumnoSerializar(const alumno_t alumno, char *buffer, size_t bytes){

  int offset = 0;
  int restantes = (int)bytes;
  int n;

  n = snprintf(buffer + offset, (size_t)restantes, "{ \"nombre\": ");

  if (n < 0 || n >= restantes)
    return -1;

  offset += n;
  restantes -= n;

  n = serializar_texto(alumno->nombre, buffer + offset, restantes);

  if (n == -1)
    return -1;

  offset += n;
  restantes -= n;

  n = snprintf(buffer + offset, (size_t)restantes, ", \"apellido\": ");

  if (n < 0 || n >= restantes)
    return -1;

  offset += n;
  restantes -= n;

  n = serializar_texto(alumno->apellido, buffer + offset, restantes);

  if (n == -1)
    return -1;

  offset += n;
  restantes -= n;

  n = snprintf(buffer + offset, (size_t)restantes, ", \"documento\": ");

  if (n < 0 || n >= restantes)
    return -1;

  offset += n;
  restantes -= n;

  n = serializar_numero(alumno->documento, buffer + offset, restantes);

  if (n == -1)
    return -1;

  offset += n;
  restantes -= n;

  n = snprintf(buffer + offset, (size_t)restantes, " }");

  if (n < 0 || n >= restantes)
    return -1;
  offset += n;

  return offset;
}



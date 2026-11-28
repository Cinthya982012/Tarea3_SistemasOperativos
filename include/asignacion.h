#ifndef ASIGNACION_H
#define ASIGNACION_H

#include <stddef.h>

#include "disco.h"
#include "archivo.h"

/* Asigna bloques del disco a un archivo utilizando el metodo seleccionado */
int asignar_archivo(
    Disco *disco,
    ListaArchivos *lista,
    size_t tamano_kb,
    size_t tamano_bloque_kb,
    MetodoAsignacion metodo
);

/* Libera los bloques utilizados por un archivo */
int liberar_archivo(
    Disco *disco,
    ListaArchivos *lista,
    int id
);

/* Calcula la cantidad de bloques consecutivos libres mas grande */
size_t mayor_espacio_contiguo_libre(const Disco *disco);

/* Calcula la fragmentacion externa del disco */
double calcular_fragmentacion_externa(const Disco *disco);

#endif
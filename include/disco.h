#ifndef DISCO_H
#define DISCO_H

#include <stddef.h>

/* Estado de cada bloque del disco */
typedef enum {
    BLOQUE_LIBRE = 0,
    BLOQUE_OCUPADO = 1
} EstadoBloque;

/* Representacion logica del disco */
typedef struct {
    size_t bloques_totales;
    size_t bloques_libres;
    size_t bloques_ocupados;
    EstadoBloque *bloques;
} Disco;

/* Funciones para administrar el disco */

/* Inicializa el disco y reserva memoria para sus bloques */
int inicializar_disco(Disco *disco, size_t bloques_totales);

/* Libera la memoria utilizada por el disco */
void destruir_disco(Disco *disco);

/* Muestra el estado de los bloques del disco */
void mostrar_disco(const Disco *disco);

/* Cuenta la cantidad de bloques libres */
size_t contar_bloques_libres(const Disco *disco);

/* Cuenta la cantidad de bloques ocupados */
size_t contar_bloques_ocupados(const Disco *disco);

#endif
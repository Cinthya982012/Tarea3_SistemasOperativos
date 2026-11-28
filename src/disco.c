#include <stdio.h>
#include <stdlib.h>

#include "disco.h"

/* Inicializa el disco y reserva memoria para sus bloques */
int inicializar_disco(Disco *disco, size_t bloques_totales)
{
    /* Verifica que el disco sea valido y tenga bloques */
    if (disco == NULL || bloques_totales == 0) {
        return -1;
    }

    /* Inicializa los valores del disco */
    disco->bloques = NULL;
    disco->bloques_totales = 0;
    disco->bloques_libres = 0;
    disco->bloques_ocupados = 0;

    /* Reserva memoria para representar los bloques */
    disco->bloques = calloc(bloques_totales, sizeof(EstadoBloque));

    /* Verifica si la memoria fue reservada correctamente */
    if (disco->bloques == NULL) {
        return -1;
    }

    /* Actualiza la informacion del disco */
    disco->bloques_totales = bloques_totales;
    disco->bloques_libres = bloques_totales;
    disco->bloques_ocupados = 0;

    return 0;
}

/* Libera la memoria utilizada por el disco */
void destruir_disco(Disco *disco)
{
    /* Verifica que el puntero sea valido */
    if (disco == NULL) {
        return;
    }

    /* Libera el arreglo de bloques */
    free(disco->bloques);

    /* Reinicia los valores del disco */
    disco->bloques = NULL;
    disco->bloques_totales = 0;
    disco->bloques_libres = 0;
    disco->bloques_ocupados = 0;
}

/* Cuenta la cantidad de bloques libres del disco */
size_t contar_bloques_libres(const Disco *disco)
{
    /* Verifica que el disco este inicializado */
    if (disco == NULL || disco->bloques == NULL) {
        return 0;
    }

    size_t cantidad = 0;

    /* Recorre todos los bloques del disco */
    for (size_t i = 0; i < disco->bloques_totales; i++) {
        if (disco->bloques[i] == BLOQUE_LIBRE) {
            cantidad++;
        }
    }

    return cantidad;
}

/* Cuenta la cantidad de bloques ocupados del disco */
size_t contar_bloques_ocupados(const Disco *disco)
{
    /* Verifica que el disco este inicializado */
    if (disco == NULL || disco->bloques == NULL) {
        return 0;
    }

    size_t cantidad = 0;

    /* Recorre todos los bloques del disco */
    for (size_t i = 0; i < disco->bloques_totales; i++) {
        if (disco->bloques[i] == BLOQUE_OCUPADO) {
            cantidad++;
        }
    }

    return cantidad;
}

/* Muestra el estado de los bloques del disco */
void mostrar_disco(const Disco *disco)
{
    /* Verifica que el disco este inicializado */
    if (disco == NULL || disco->bloques == NULL) {
        printf("Error: disco no inicializado.\n");
        return;
    }

    printf("\n========== ESTADO DEL DISCO ==========\n");

    /* Recorre y muestra cada bloque del disco */
    for (size_t i = 0; i < disco->bloques_totales; i++) {
        if (disco->bloques[i] == BLOQUE_LIBRE) {
            printf("[ %zu: LIBRE ] ", i);
        } else {
            printf("[ %zu: OCUPADO ] ", i);
        }

        /* Realiza un salto de linea cada cinco bloques */
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }

    /* Muestra el resumen de ocupacion del disco */
    printf("\n------------------------------------\n");
    printf("Bloques totales:   %zu\n", disco->bloques_totales);
    printf("Bloques libres:    %zu\n", contar_bloques_libres(disco));
    printf("Bloques ocupados:  %zu\n", contar_bloques_ocupados(disco));
    printf("====================================\n");
}
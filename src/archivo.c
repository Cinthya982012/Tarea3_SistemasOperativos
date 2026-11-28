#include <stdio.h>
#include <stdlib.h>

#include "archivo.h"

/* Inicializa la lista de archivos */
void inicializar_lista_archivos(ListaArchivos *lista)
{
    if (lista == NULL) {
        return;
    }

    lista->archivos = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
    lista->siguiente_id = 1;
}

/* Libera la memoria utilizada por la lista y sus archivos */
void destruir_lista_archivos(ListaArchivos *lista)
{
    if (lista == NULL) {
        return;
    }

    /* Libera los indices de bloques de cada archivo */
    for (size_t i = 0; i < lista->cantidad; i++) {
        free(lista->archivos[i].indices_bloques);
    }

    /* Libera el arreglo de archivos */
    free(lista->archivos);

    /* Reinicia los valores de la lista */
    lista->archivos = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
}

/* Busca un archivo activo utilizando su identificador */
Archivo *buscar_archivo(ListaArchivos *lista, int id)
{
    if (lista == NULL || lista->archivos == NULL) {
        return NULL;
    }

    /* Recorre la lista buscando el ID solicitado */
    for (size_t i = 0; i < lista->cantidad; i++) {
        if (lista->archivos[i].id == id &&
            lista->archivos[i].activo) {
            return &lista->archivos[i];
        }
    }

    /* Retorna NULL si no encuentra el archivo */
    return NULL;
}

/* Retorna el nombre del metodo de asignacion */
const char *nombre_metodo_asignacion(MetodoAsignacion metodo)
{
    switch (metodo) {
        case ASIGNACION_CONTIGUA:
            return "Contigua";

        case ASIGNACION_ENLAZADA:
            return "Enlazada";

        case ASIGNACION_INDEXADA:
            return "Indexada";

        default:
            return "Desconocida";
    }
}

/* Muestra los archivos registrados en la simulacion */
void mostrar_lista_archivos(const ListaArchivos *lista)
{
    if (lista == NULL) {
        printf("Lista de archivos no inicializada.\n");
        return;
    }

    printf("\n========== ARCHIVOS ==========\n");

    /* Verifica si existen archivos registrados */
    if (lista->cantidad == 0) {
        printf("No hay archivos registrados.\n");
    }

    /* Recorre todos los archivos de la lista */
    for (size_t i = 0; i < lista->cantidad; i++) {
        const Archivo *archivo = &lista->archivos[i];

        /* Omite los archivos que fueron eliminados */
        if (!archivo->activo) {
            continue;
        }

        printf("Archivo ID: %d\n", archivo->id);
        printf("Tamano: %zu KB\n", archivo->tamano_kb);
        printf("Bloques necesarios: %zu\n",
               archivo->bloques_necesarios);

        printf("Metodo de asignacion: %s\n",
               nombre_metodo_asignacion(archivo->metodo));

        /* Muestra los bloques utilizados por el archivo */
        printf("Bloques utilizados: ");

        if (archivo->indices_bloques == NULL) {
            printf("Sin bloques asignados");
        } else {
            for (size_t j = 0; j < archivo->bloques_necesarios; j++) {
                printf("%zu ", archivo->indices_bloques[j]);
            }
        }

        printf("\n----------------------------\n");
    }

    printf("============================\n");
}
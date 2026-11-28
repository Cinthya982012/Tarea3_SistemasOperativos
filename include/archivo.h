#ifndef ARCHIVO_H
#define ARCHIVO_H

#include <stddef.h>

/* Tipos de mecanismos de asignacion de bloques */
typedef enum {
    ASIGNACION_CONTIGUA = 1,
    ASIGNACION_ENLAZADA = 2,
    ASIGNACION_INDEXADA = 3
} MetodoAsignacion;

/* Representacion de un archivo almacenado en el disco */
typedef struct {
    int id;
    size_t tamano_kb;
    size_t bloques_necesarios;
    size_t *indices_bloques;
    MetodoAsignacion metodo;
    int activo;
} Archivo;

/* Lista que almacena los archivos creados en la simulacion */
typedef struct {
    Archivo *archivos;
    size_t cantidad;
    size_t capacidad;
    int siguiente_id;
} ListaArchivos;

/* Funciones para administrar la lista de archivos */

/* Inicializa la lista de archivos */
void inicializar_lista_archivos(ListaArchivos *lista);

/* Libera la memoria utilizada por la lista y sus archivos */
void destruir_lista_archivos(ListaArchivos *lista);

/* Busca un archivo activo utilizando su identificador */
Archivo *buscar_archivo(ListaArchivos *lista, int id);

/* Obtiene el nombre del metodo de asignacion */
const char *nombre_metodo_asignacion(MetodoAsignacion metodo);

/* Muestra los archivos registrados en la simulacion */
void mostrar_lista_archivos(const ListaArchivos *lista);

#endif
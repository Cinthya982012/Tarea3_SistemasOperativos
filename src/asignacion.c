#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "asignacion.h"

/* Aumenta la capacidad de la lista de archivos cuando sea necesario */
static int ampliar_lista_archivos(ListaArchivos *lista)
{
    if (lista->cantidad < lista->capacidad) {
        return 0;
    }

    size_t nueva_capacidad = (lista->capacidad == 0)
                             ? 4
                             : lista->capacidad * 2;

    Archivo *nuevos_archivos = realloc(
        lista->archivos,
        nueva_capacidad * sizeof(Archivo)
    );

    if (nuevos_archivos == NULL) {
        return -1;
    }

    lista->archivos = nuevos_archivos;
    lista->capacidad = nueva_capacidad;

    return 0;
}

/* Busca un tramo de bloques libres consecutivos */
static size_t buscar_tramo_contiguo(
    const Disco *disco,
    size_t bloques_necesarios
)
{
    size_t consecutivos = 0;
    size_t inicio = 0;

    for (size_t i = 0; i < disco->bloques_totales; i++) {
        if (disco->bloques[i] == BLOQUE_LIBRE) {
            if (consecutivos == 0) {
                inicio = i;
            }

            consecutivos++;

            if (consecutivos == bloques_necesarios) {
                return inicio;
            }
        } else {
            consecutivos = 0;
        }
    }

    return SIZE_MAX;
}

/* Busca bloques libres que no necesariamente sean consecutivos */
static size_t buscar_bloques_libres(
    const Disco *disco,
    size_t *indices,
    size_t cantidad
)
{
    size_t encontrados = 0;

    for (size_t i = 0; i < disco->bloques_totales; i++) {
        if (disco->bloques[i] == BLOQUE_LIBRE) {
            indices[encontrados] = i;
            encontrados++;

            if (encontrados == cantidad) {
                return encontrados;
            }
        }
    }

    return encontrados;
}

/* Calcula la cantidad de bloques de datos que necesita un archivo */
static size_t calcular_bloques_datos(
    size_t tamano_kb,
    size_t tamano_bloque_kb,
    MetodoAsignacion metodo
)
{
    if (tamano_kb == 0 || tamano_bloque_kb == 0) {
        return 0;
    }

    /* Considera espacio para un puntero en bloques enlazados */
    if (metodo == ASIGNACION_ENLAZADA) {
        size_t bytes_bloque = tamano_bloque_kb * 1024;
        size_t bytes_puntero = sizeof(size_t);

        if (bytes_bloque <= bytes_puntero) {
            return 0;
        }

        size_t bytes_utiles = bytes_bloque - bytes_puntero;
        size_t bytes_archivo = tamano_kb * 1024;

        return (bytes_archivo + bytes_utiles - 1) / bytes_utiles;
    }

    /* Calcula los bloques necesarios para los otros metodos */
    return (tamano_kb + tamano_bloque_kb - 1) /
           tamano_bloque_kb;
}

/* Asigna bloques del disco a un archivo */
int asignar_archivo(
    Disco *disco,
    ListaArchivos *lista,
    size_t tamano_kb,
    size_t tamano_bloque_kb,
    MetodoAsignacion metodo
)
{
    /* Verifica que los parametros sean validos */
    if (disco == NULL || lista == NULL ||
        disco->bloques == NULL || tamano_kb == 0 ||
        tamano_bloque_kb == 0) {
        return -1;
    }

    /* Verifica que el metodo de asignacion sea valido */
    if (metodo != ASIGNACION_CONTIGUA &&
        metodo != ASIGNACION_ENLAZADA &&
        metodo != ASIGNACION_INDEXADA) {
        return -1;
    }

    /* Calcula los bloques de datos necesarios */
    size_t bloques_datos = calcular_bloques_datos(
        tamano_kb,
        tamano_bloque_kb,
        metodo
    );

    if (bloques_datos == 0) {
        return -1;
    }

    /* La asignacion indexada necesita un bloque adicional para el indice */
    size_t bloques_totales_archivo = bloques_datos;

    if (metodo == ASIGNACION_INDEXADA) {
        bloques_totales_archivo++;
    }

    /* Verifica que existan suficientes bloques libres */
    if (bloques_totales_archivo > disco->bloques_libres) {
        printf("No hay suficientes bloques libres para el archivo.\n");
        return -1;
    }

    /* Verifica la capacidad del bloque indice */
    if (metodo == ASIGNACION_INDEXADA) {
        size_t bytes_bloque_indice = tamano_bloque_kb * 1024;
        size_t capacidad_indice = bytes_bloque_indice /
                                  sizeof(size_t);

        if (bloques_datos > capacidad_indice) {
            printf("El archivo necesita mas entradas de las que "
                   "puede almacenar el bloque indice.\n");
            return -1;
        }
    }

    /* Reserva memoria para registrar los bloques del archivo */
    size_t *indices = malloc(
        bloques_totales_archivo * sizeof(size_t)
    );

    if (indices == NULL) {
        return -1;
    }

    /* Busca los bloques segun el metodo de asignacion */
    if (metodo == ASIGNACION_CONTIGUA) {
        size_t inicio = buscar_tramo_contiguo(
            disco,
            bloques_datos
        );

        if (inicio == SIZE_MAX) {
            free(indices);
            printf("No existe un espacio contiguo suficiente.\n");
            return -1;
        }

        /* Registra los bloques consecutivos encontrados */
        for (size_t i = 0; i < bloques_datos; i++) {
            indices[i] = inicio + i;
        }
    } else {
        /* Busca bloques libres para los metodos enlazado e indexado */
        size_t cantidad = buscar_bloques_libres(
            disco,
            indices,
            bloques_datos
        );

        if (cantidad != bloques_datos) {
            free(indices);
            printf("No se encontraron suficientes bloques libres.\n");
            return -1;
        }

        /* Reserva un bloque adicional para el indice */
        if (metodo == ASIGNACION_INDEXADA) {
            size_t indice_indice = SIZE_MAX;

            /* Busca un bloque libre que no este reservado para datos */
            for (size_t i = 0; i < disco->bloques_totales; i++) {
                if (disco->bloques[i] != BLOQUE_LIBRE) {
                    continue;
                }

                int utilizado = 0;

                /* Comprueba si el bloque ya fue seleccionado */
                for (size_t j = 0; j < bloques_datos; j++) {
                    if (indices[j] == i) {
                        utilizado = 1;
                        break;
                    }
                }

                if (!utilizado) {
                    indice_indice = i;
                    break;
                }
            }

            /* Verifica si se encontro el bloque indice */
            if (indice_indice == SIZE_MAX) {
                free(indices);
                printf("No se encontro espacio para el bloque indice.\n");
                return -1;
            }

            /* Guarda el bloque indice al final del arreglo */
            indices[bloques_datos] = indice_indice;
        }
    }

    /* Amplia la lista de archivos antes de registrar el nuevo */
    if (ampliar_lista_archivos(lista) != 0) {
        free(indices);
        printf("Error al ampliar la lista de archivos.\n");
        return -1;
    }

    /* Marca todos los bloques seleccionados como ocupados */
    for (size_t i = 0; i < bloques_totales_archivo; i++) {
        disco->bloques[indices[i]] = BLOQUE_OCUPADO;
    }

    /* Actualiza los contadores del disco */
    disco->bloques_libres -= bloques_totales_archivo;
    disco->bloques_ocupados += bloques_totales_archivo;

    /* Registra la informacion del archivo */
    Archivo nuevo_archivo;

    nuevo_archivo.id = lista->siguiente_id++;
    nuevo_archivo.tamano_kb = tamano_kb;
    nuevo_archivo.bloques_necesarios = bloques_datos;
    nuevo_archivo.indices_bloques = indices;
    nuevo_archivo.metodo = metodo;
    nuevo_archivo.activo = 1;

    lista->archivos[lista->cantidad] = nuevo_archivo;
    lista->cantidad++;

    /* Muestra la informacion del archivo creado */
    printf("\nArchivo creado correctamente.\n");
    printf("ID: %d\n", nuevo_archivo.id);
    printf("Tamano: %zu KB\n", nuevo_archivo.tamano_kb);
    printf("Bloques de datos: %zu\n", bloques_datos);
    printf("Bloques reservados: %zu\n", bloques_totales_archivo);
    printf("Metodo: %s\n",
           nombre_metodo_asignacion(metodo));

    return nuevo_archivo.id;
}

/* Libera los bloques utilizados por un archivo */
int liberar_archivo(
    Disco *disco,
    ListaArchivos *lista,
    int id
)
{
    /* Verifica que el disco y la lista sean validos */
    if (disco == NULL || lista == NULL ||
        disco->bloques == NULL) {
        return -1;
    }

    /* Busca el archivo que se desea eliminar */
    Archivo *archivo = buscar_archivo(lista, id);

    if (archivo == NULL) {
        printf("No se encontro un archivo activo con ese ID.\n");
        return -1;
    }

    /* Calcula los bloques que deben liberarse */
    size_t bloques_a_liberar = archivo->bloques_necesarios;

    /* La asignacion indexada posee un bloque extra para el indice */
    if (archivo->metodo == ASIGNACION_INDEXADA) {
        bloques_a_liberar++;
    }

    /* Libera los bloques registrados en el archivo */
    for (size_t i = 0; i < bloques_a_liberar; i++) {
        size_t indice = archivo->indices_bloques[i];

        if (indice < disco->bloques_totales) {
            disco->bloques[indice] = BLOQUE_LIBRE;
        }
    }

    /* Actualiza los contadores del disco */
    disco->bloques_libres += bloques_a_liberar;
    disco->bloques_ocupados -= bloques_a_liberar;

    /* Marca el archivo como eliminado */
    archivo->activo = 0;

    printf("\nArchivo ID %d eliminado correctamente.\n", id);
    printf("Bloques liberados: %zu\n", bloques_a_liberar);

    return 0;
}

/* Calcula el mayor tramo de bloques libres consecutivos */
size_t mayor_espacio_contiguo_libre(const Disco *disco)
{
    /* Verifica que el disco este inicializado */
    if (disco == NULL || disco->bloques == NULL) {
        return 0;
    }

    size_t mayor = 0;
    size_t actual = 0;

    /* Recorre el disco buscando el mayor tramo libre */
    for (size_t i = 0; i < disco->bloques_totales; i++) {
        if (disco->bloques[i] == BLOQUE_LIBRE) {
            actual++;

            if (actual > mayor) {
                mayor = actual;
            }
        } else {
            actual = 0;
        }
    }

    return mayor;
}

/* Calcula el porcentaje de fragmentacion externa */
double calcular_fragmentacion_externa(const Disco *disco)
{
    /* Verifica si existen bloques libres */
    if (disco == NULL || disco->bloques == NULL ||
        disco->bloques_libres == 0) {
        return 0.0;
    }

    /* Obtiene el mayor tramo de bloques libres */
    size_t mayor_tramo = mayor_espacio_contiguo_libre(disco);

    /* Calcula el porcentaje de fragmentacion externa */
    return 100.0 *
           (1.0 - (double)mayor_tramo /
           (double)disco->bloques_libres);
}
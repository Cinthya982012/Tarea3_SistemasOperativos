#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "simulacion.h"

/* Cuenta los archivos activos de la lista */
static size_t contar_archivos_activos(const ListaArchivos *lista)
{
    size_t cantidad = 0;

    for (size_t i = 0; i < lista->cantidad; i++) {
        if (lista->archivos[i].activo) {
            cantidad++;
        }
    }

    return cantidad;
}

/* Obtiene un archivo activo elegido aleatoriamente */
static Archivo *seleccionar_archivo_aleatorio(ListaArchivos *lista)
{
    size_t activos = contar_archivos_activos(lista);

    if (activos == 0) {
        return NULL;
    }

    size_t posicion = (size_t)(rand() % activos);
    size_t contador = 0;

    for (size_t i = 0; i < lista->cantidad; i++) {
        if (!lista->archivos[i].activo) {
            continue;
        }

        if (contador == posicion) {
            return &lista->archivos[i];
        }

        contador++;
    }

    return NULL;
}

/* Elimina un archivo activo seleccionado aleatoriamente */
static int eliminar_archivo_aleatorio(
    Disco *disco,
    ListaArchivos *lista,
    size_t *archivos_eliminados
)
{
    Archivo *archivo = seleccionar_archivo_aleatorio(lista);

    /* Verifica si existen archivos para eliminar */
    if (archivo == NULL) {
        printf("\nNo hay archivos activos para eliminar.\n");
        return 0;
    }

    int id = archivo->id;

    printf("\n--- ELIMINACION DE ARCHIVO ---\n");
    printf("Se eliminara el archivo ID: %d\n", id);

    /* Libera los bloques utilizados por el archivo */
    if (liberar_archivo(disco, lista, id) == 0) {
        (*archivos_eliminados)++;

        printf("Archivo %d eliminado correctamente.\n", id);
    } else {
        printf("Error al eliminar el archivo %d.\n", id);
    }

    return 0;
}

/* Simula el acceso a una posicion logica de un archivo */
static void acceder_archivo_aleatorio(
    ListaArchivos *lista,
    size_t tamano_bloque_kb,
    size_t *accesos_totales,
    size_t *cantidad_accesos
)
{
    Archivo *archivo = seleccionar_archivo_aleatorio(lista);

    /* Verifica que existan archivos activos */
    if (archivo == NULL) {
        printf("\nNo hay archivos activos para acceder.\n");
        return;
    }

    /* Selecciona una posicion logica aleatoria dentro del archivo */
    size_t posicion_logica_kb =
        (size_t)(rand() % archivo->tamano_kb);

    /* Determina el bloque logico que contiene la posicion */
    size_t bloque_logico =
        posicion_logica_kb / tamano_bloque_kb;

    /* Verifica que el bloque logico sea valido */
    if (bloque_logico >= archivo->bloques_necesarios) {
        bloque_logico = archivo->bloques_necesarios - 1;
    }

    /* Obtiene el bloque fisico asociado a la posicion logica */
    size_t bloque_fisico =
        archivo->indices_bloques[bloque_logico];

    size_t accesos = 0;

    /* Calcula los accesos necesarios segun el metodo */
    switch (archivo->metodo) {
        case ASIGNACION_CONTIGUA:
            accesos = 1;
            break;

        case ASIGNACION_ENLAZADA:
            accesos = bloque_logico + 1;
            break;

        case ASIGNACION_INDEXADA:
            accesos = 2;
            break;

        default:
            accesos = 0;
            break;
    }

    printf("\n--- ACCESO A ARCHIVO ---\n");
    printf("Archivo seleccionado: %d\n", archivo->id);
    printf("Posicion logica: %zu KB\n", posicion_logica_kb);
    printf("Bloque logico: %zu\n", bloque_logico);
    printf("Bloque fisico: %zu\n", bloque_fisico);
    printf("Accesos necesarios: %zu\n", accesos);

    /* Acumula los accesos para las estadisticas */
    *accesos_totales += accesos;
    (*cantidad_accesos)++;
}

/* Muestra las estadisticas finales de la simulacion */
static void mostrar_estadisticas_finales(
    const Disco *disco,
    const ListaArchivos *lista,
    size_t archivos_creados,
    size_t archivos_eliminados,
    size_t accesos_totales,
    size_t cantidad_accesos
)
{
    double utilizacion = 0.0;
    double fragmentacion = calcular_fragmentacion_externa(disco);
    double promedio_accesos = 0.0;

    /* Calcula el porcentaje de utilizacion del disco */
    if (disco->bloques_totales > 0) {
        utilizacion =
            (double)disco->bloques_ocupados /
            (double)disco->bloques_totales * 100.0;
    }

    /* Calcula el promedio de accesos realizados */
    if (cantidad_accesos > 0) {
        promedio_accesos =
            (double)accesos_totales / (double)cantidad_accesos;
    }

    printf("\n\n====================================\n");
    printf("       ESTADISTICAS FINALES\n");
    printf("====================================\n");

    printf("Archivos creados:             %zu\n", archivos_creados);
    printf("Archivos eliminados:          %zu\n", archivos_eliminados);
    printf("Archivos actualmente activos:  %zu\n",
           contar_archivos_activos(lista));

    printf("Bloques totales:             %zu\n",
           disco->bloques_totales);
    printf("Bloques ocupados:            %zu\n",
           disco->bloques_ocupados);
    printf("Bloques libres:               %zu\n",
           disco->bloques_libres);

    printf("Utilizacion del disco:        %.2f%%\n", utilizacion);
    printf("Fragmentacion externa:        %.2f%%\n", fragmentacion);
    printf("Promedio de accesos:         %.2f\n", promedio_accesos);

    printf("====================================\n");
}

/* Ejecuta la simulacion completa del disco */
int ejecutar_simulacion(const ConfiguracionSimulacion *configuracion)
{
    /* Verifica que la configuracion exista */
    if (configuracion == NULL) {
        printf("Error: configuracion no valida.\n");
        return -1;
    }

    /* Valida los parametros ingresados */
    if (configuracion->tamano_disco_mb == 0 ||
        configuracion->tamano_bloque_kb == 0 ||
        configuracion->tamano_archivo_min_kb == 0 ||
        configuracion->tamano_archivo_max_kb <
        configuracion->tamano_archivo_min_kb) {

        printf("Error: los parametros de simulacion no son validos.\n");
        return -1;
    }

    /* Calcula la cantidad de bloques que tendra el disco */
    size_t bloques_totales =
        (configuracion->tamano_disco_mb * 1024) /
        configuracion->tamano_bloque_kb;

    /* Verifica que el disco tenga al menos un bloque */
    if (bloques_totales == 0) {
        printf("Error: el disco no puede tener cero bloques.\n");
        return -1;
    }

    /* Inicializa las estructuras de la simulacion */
    Disco disco;
    ListaArchivos lista;

    if (inicializar_disco(&disco, bloques_totales) != 0) {
        printf("Error al inicializar el disco.\n");
        return -1;
    }

    inicializar_lista_archivos(&lista);

    /* Inicializa los contadores de la simulacion */
    size_t archivos_creados = 0;
    size_t archivos_eliminados = 0;
    size_t accesos_totales = 0;
    size_t cantidad_accesos = 0;

    int tiempo = 0;
    int continuar = 1;

    printf("\n====================================\n");
    printf("       INICIO DE SIMULACION\n");
    printf("====================================\n");

    printf("Tamano del disco: %zu MB\n",
           configuracion->tamano_disco_mb);
    printf("Tamano del bloque: %zu KB\n",
           configuracion->tamano_bloque_kb);
    printf("Metodo: %s\n",
           nombre_metodo_asignacion(configuracion->metodo));

    /* Ejecuta la simulacion mientras sea posible crear archivos */
    while (continuar) {
        sleep(1);
        tiempo++;

        /* Crea un archivo cada dos segundos */
        if (tiempo % 2 == 0) {
            size_t rango =
                configuracion->tamano_archivo_max_kb -
                configuracion->tamano_archivo_min_kb + 1;

            size_t tamano_archivo =
                configuracion->tamano_archivo_min_kb +
                (size_t)(rand() % rango);

            printf("\n\n--- CREACION DE ARCHIVO ---\n");
            printf("Tiempo de simulacion: %d segundos\n", tiempo);
            printf("Tamano generado: %zu KB\n", tamano_archivo);

            /* Intenta asignar el archivo al disco */
            if (asignar_archivo(
                    &disco,
                    &lista,
                    tamano_archivo,
                    configuracion->tamano_bloque_kb,
                    configuracion->metodo) == 0) {

                archivos_creados++;

                printf("Archivo creado correctamente.\n");
                printf("Archivos creados hasta ahora: %zu\n",
                       archivos_creados);

            } else {
                printf("\nNo fue posible crear otro archivo.\n");

                /* Muestra informacion sobre fragmentacion */
                if (configuracion->metodo == ASIGNACION_CONTIGUA) {
                    printf("Mayor espacio contiguo disponible: %zu bloques\n",
                           mayor_espacio_contiguo_libre(&disco));

                    printf("Fragmentacion externa: %.2f%%\n",
                           calcular_fragmentacion_externa(&disco));
                }

                /* Finaliza la simulacion cuando no se puede crear otro archivo */
                continuar = 0;
            }
        }

        /* Ejecuta las actividades periodicas durante los primeros 30 segundos */
        if (tiempo <= 30 && tiempo % 5 == 0) {
            printf("\n\n====================================\n");
            printf(" ACTIVIDADES PERIODICAS - SEGUNDO %d\n", tiempo);
            printf("====================================\n");

            /* Elimina un archivo aleatorio */
            eliminar_archivo_aleatorio(
                &disco,
                &lista,
                &archivos_eliminados
            );

            /* Accede a una posicion aleatoria de un archivo */
            acceder_archivo_aleatorio(
                &lista,
                configuracion->tamano_bloque_kb,
                &accesos_totales,
                &cantidad_accesos
            );
        }
    }

    /* Muestra el estado final del disco */
    mostrar_disco(&disco);
    mostrar_lista_archivos(&lista);

    /* Muestra las estadisticas finales */
    mostrar_estadisticas_finales(
        &disco,
        &lista,
        archivos_creados,
        archivos_eliminados,
        accesos_totales,
        cantidad_accesos
    );

    /* Libera la memoria utilizada por la simulacion */
    destruir_lista_archivos(&lista);
    destruir_disco(&disco);

    printf("\nSimulacion finalizada correctamente.\n");

    return 0;
}
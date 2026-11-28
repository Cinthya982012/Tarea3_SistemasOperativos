#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "simulacion.h"

/* Solicita un numero entero positivo al usuario */
static size_t solicitar_numero(const char *mensaje)
{
    size_t valor;

    printf("%s", mensaje);

    while (scanf("%zu", &valor) != 1 || valor == 0) {
        printf("Valor invalido. Ingrese un numero positivo: ");

        /* Limpia la entrada incorrecta */
        while (getchar() != '\n');
    }

    return valor;
}

/* Solicita el metodo de asignacion */
static MetodoAsignacion solicitar_metodo(void)
{
    int opcion;

    printf("\nSeleccione el metodo de asignacion:\n");
    printf("1. Asignacion contigua\n");
    printf("2. Asignacion enlazada\n");
    printf("3. Asignacion indexada\n");
    printf("Opcion: ");

    while (scanf("%d", &opcion) != 1 ||
           opcion < 1 || opcion > 3) {

        printf("Opcion invalida. Seleccione 1, 2 o 3: ");

        /* Limpia la entrada incorrecta */
        while (getchar() != '\n');
    }

    return (MetodoAsignacion)opcion;
}

/* Programa principal */
int main(void)
{
    printf("====================================\n");
    printf("       SIMULADOR DE DISCO - TAREA 3\n");
    printf("====================================\n");

    /* Inicializa la semilla para los valores aleatorios */
    srand((unsigned int)time(NULL));

    /* Declara la configuracion de la simulacion */
    ConfiguracionSimulacion configuracion;

    /* Solicita los parametros al usuario */
    printf("\n--- CONFIGURACION DEL DISCO ---\n");

    configuracion.tamano_disco_mb =
        solicitar_numero("Ingrese el tamano del disco en MB: ");

    configuracion.tamano_bloque_kb =
        solicitar_numero("Ingrese el tamano de cada bloque en KB: ");

    printf("\n--- TAMANO DE LOS ARCHIVOS ---\n");

    configuracion.tamano_archivo_min_kb =
        solicitar_numero("Ingrese el tamano minimo de archivos en KB: ");

    configuracion.tamano_archivo_max_kb =
        solicitar_numero("Ingrese el tamano maximo de archivos en KB: ");

    /* Verifica que el rango de archivos sea valido */
    while (configuracion.tamano_archivo_max_kb <
           configuracion.tamano_archivo_min_kb) {

        printf("Error: el tamano maximo debe ser mayor o igual al minimo.\n");

        configuracion.tamano_archivo_max_kb =
            solicitar_numero("Ingrese nuevamente el tamano maximo en KB: ");
    }

    /* Solicita el metodo de asignacion */
    configuracion.metodo = solicitar_metodo();

    /* Muestra la configuracion ingresada */
    printf("\n====================================\n");
    printf("       CONFIGURACION SELECCIONADA\n");
    printf("====================================\n");

    printf("Disco: %zu MB\n",
           configuracion.tamano_disco_mb);

    printf("Bloques: %zu KB\n",
           configuracion.tamano_bloque_kb);

    printf("Archivos: entre %zu KB y %zu KB\n",
           configuracion.tamano_archivo_min_kb,
           configuracion.tamano_archivo_max_kb);

    printf("Metodo: %s\n",
           nombre_metodo_asignacion(configuracion.metodo));

    printf("====================================\n");

    /* Ejecuta la simulacion */
    ejecutar_simulacion(&configuracion);

    return 0;
}
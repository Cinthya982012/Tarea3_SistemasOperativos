#ifndef SIMULACION_H
#define SIMULACION_H

#include <stddef.h>

#include "disco.h"
#include "archivo.h"
#include "asignacion.h"

/* Parametros ingresados por el usuario */
typedef struct {
    size_t tamano_disco_mb;
    size_t tamano_bloque_kb;
    size_t tamano_archivo_min_kb;
    size_t tamano_archivo_max_kb;
    MetodoAsignacion metodo;
} ConfiguracionSimulacion;

/* Ejecuta la simulacion completa del disco */
int ejecutar_simulacion(const ConfiguracionSimulacion *configuracion);

#endif
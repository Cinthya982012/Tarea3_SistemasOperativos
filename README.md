# Tarea 3 – Sistemas Operativos
## Simulación de mecanismos de asignación de archivos en disco

## Descripción

Este proyecto implementa una simulación de los mecanismos de asignación de archivos utilizados en un sistema de archivos, desarrollada en lenguaje C.

El programa representa un disco dividido en bloques y permite crear, almacenar, eliminar y acceder a archivos utilizando tres mecanismos de asignación:

- Asignación contigua.
- Asignación enlazada.
- Asignación indexada.

Durante la simulación, se generan archivos de tamaños aleatorios dentro de un rango definido por el usuario. El sistema intenta asignar espacio en el disco según el mecanismo seleccionado y realiza actividades periódicas de eliminación y acceso a archivos.

El objetivo es observar el comportamiento de los distintos mecanismos de asignación y analizar el uso del espacio en disco, los accesos y la fragmentación.

## Tecnologías utilizadas

- Lenguaje C.
- GCC.
- Make.
- POSIX (`sleep`).
- Git y GitHub.

## Mecanismos de asignación implementados

### 1. Asignación contigua

En este mecanismo, los bloques de un archivo se almacenan consecutivamente en el disco.

El sistema busca una secuencia de bloques libres suficientemente grande para almacenar el archivo completo.

**Características:**
- Permite acceder directamente a los bloques del archivo.
- Presenta un costo de acceso bajo.
- Puede generar fragmentación externa.
- La creación de archivos puede fallar si no existe un espacio contiguo suficiente, aunque existan bloques libres distribuidos en el disco.

### 2. Asignación enlazada

En este mecanismo, los bloques de un archivo pueden almacenarse en diferentes posiciones del disco. Cada bloque mantiene una referencia que permite continuar hacia el siguiente bloque del archivo.

**Características:**
- No requiere que los bloques estén físicamente contiguos.
- Permite aprovechar bloques libres dispersos.
- El acceso a una posición lógica puede requerir recorrer los bloques anteriores.
- Considera el espacio utilizado por las referencias o enlaces de los bloques.

### 3. Asignación indexada

En este mecanismo, cada archivo utiliza un bloque índice que almacena las referencias a los bloques de datos que pertenecen al archivo.

**Características:**
- Permite que los bloques de datos estén distribuidos en el disco.
- Facilita el acceso a posiciones lógicas mediante el bloque índice.
- Requiere espacio adicional para almacenar el índice.
- Considera el bloque índice dentro de la asignación de espacio del archivo.

## Funcionamiento de la simulación

Al iniciar el programa, el usuario debe ingresar los parámetros de la simulación:

- Tamaño del disco en MB.
- Tamaño de cada bloque en KB.
- Tamaño mínimo de los archivos en KB.
- Tamaño máximo de los archivos en KB.
- Mecanismo de asignación a utilizar.

Una vez ingresados los parámetros, el programa realiza las siguientes actividades:

1. Inicializa el disco y sus bloques.
2. Genera archivos de tamaños aleatorios dentro del rango especificado.
3. Intenta asignar los bloques necesarios según el mecanismo seleccionado.
4. Crea un archivo cada 2 segundos.
5. A partir del segundo 30, ejecuta actividades periódicas cada 5 segundos.
6. Elimina aleatoriamente un archivo activo.
7. Accede a una posición lógica aleatoria de un archivo activo.
8. Identifica el bloque lógico y el bloque físico correspondiente.
9. Calcula el costo de acceso según el mecanismo utilizado.
10. Finaliza cuando no es posible crear otro archivo y muestra las estadísticas finales.

## Acceso a posiciones lógicas

La simulación permite acceder a una posición lógica aleatoria dentro de un archivo activo.

Durante el acceso se muestra:

- Identificador del archivo seleccionado.
- Posición lógica en KB.
- Bloque lógico correspondiente.
- Bloque físico donde se encuentra almacenada la información.
- Cantidad de accesos necesarios según el mecanismo de asignación.

El costo de acceso se modela de la siguiente manera:

| Mecanismo | Costo de acceso |
|---|---|
| Contigua | 1 acceso |
| Enlazada | Depende del bloque lógico que se necesita alcanzar |
| Indexada | 2 accesos |

Estos valores representan el modelo de acceso utilizado dentro de la simulación.

## Estadísticas finales

Al finalizar la simulación, el programa muestra información relacionada con el comportamiento del disco:

- Cantidad total de archivos creados.
- Cantidad de archivos eliminados.
- Cantidad de archivos actualmente activos.
- Cantidad total de bloques del disco.
- Cantidad de bloques ocupados.
- Cantidad de bloques libres.
- Porcentaje de utilización del disco.
- Porcentaje de fragmentación externa.
- Promedio de accesos realizados.

Estas estadísticas permiten analizar el uso del espacio disponible y el comportamiento del mecanismo de asignación seleccionado.

## Estructura del proyecto

El proyecto se confrma por:

- include: a su vez este archivo contiene archivos llamados, archivo.h, asignacion.h disco.h simulacion.h
- src: a su vez tiene archivo.c, asignacion. c disco.c 
- makefile
- readme
- gitignore

### Descripción de los archivos

Los archivos contenidos en este proyecto son los siguientes:

 `archivo.h` : Declaraciones de estructuras y funciones relacionadas con los archivos. |
 `archivo.c` : Maneja la lista de archivos, sus identificadores, estados y visualización. 
 `disco.h`  Define las estructuras y funciones asociadas al disco y sus bloques. |
`disco.c`  Inicializa, administra y muestra el estado de los bloques del disco. |
 `asignacion.h`  Declara las funciones relacionadas con los mecanismos de asignación. |
`asignacion.c`  Implementa la asignación, liberación y cálculo de fragmentación. |
 `simulacion.h`  Define la configuración y las funciones de la simulación. |
 `simulacion.c`  Ejecuta la simulación, creación, eliminación, accesos y estadísticas. |
`main.c`  Punto de entrada del programa. |
 `Makefile`  Automatiza la compilación del programa. |

## Compilación

Para compilar el proyecto, se debe contar con GCC y Make instalados.

Desde la terminal, ubicándose en la carpeta raíz del proyecto, ejecutar:

```make```

El comando genera el ejecutable:

``tarea3```

Para eliminar el ejecutable generado:

```make clean```

Para limpiar y compilar nuevamente:

```make clean && make```

## Ejecución

Una vez compilado el proyecto, ejecutar:

```./tarea3```

El programa solicitará los parámetros de configuración de la simulación. Después de ingresar los valores, comenzará la ejecución y mostrará los eventos realizados durante el proceso.

## Decisiones de diseño

- El disco se representa mediante una estructura que mantiene el estado de cada bloque, permitiendo identificar bloques libres y ocupados.
- Los archivos se administran mediante una lista que mantiene sus identificadores, tamaño, mecanismo de asignación, bloques utilizados y estado activo.
- Los mecanismos de asignación comparten las estructuras del disco y de los archivos, pero aplican diferentes estrategias para reservar y liberar bloques.
- Los tamaños de los archivos se generan aleatoriamente dentro del rango ingresado por el usuario.
- La simulación utiliza intervalos de tiempo para representar la creación de archivos y las actividades periódicas.
- Los accesos a archivos permiten comparar el costo de acceso de los distintos mecanismos.
- Se utilizan contadores para registrar los eventos y calcular las estadísticas finales.

## Autora

Cinthya Fuentealba Bravo
Asignatura: Sistemas Operativos
Sección: 3
Profesor: Cristian Villavicencio
Ingeniería Cibil en Informática y Telecomunicaciones
Universidad Diego Portales
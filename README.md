# Tarea 3 – Sistemas Operativos
## Simulación de mecanismos de asignación de archivos en disco

## Descripción

Este proyecto consiste en desarrollar una simulación en lenguaje C de los mecanismos de asignación de archivos utilizados en los sistemas de archivos.

La simulación representa un disco dividido en bloques, donde se pueden crear, eliminar y acceder a archivos utilizando tres métodos de asignación: contigua, enlazada e indexada.

Durante la ejecución, el programa genera archivos de tamaños aleatorios dentro de un rango definido por el usuario e intenta almacenarlos en el disco según el método seleccionado. También realiza eliminaciones y accesos periódicos a archivos, permitiendo observar cómo se comporta cada mecanismo y cómo se utiliza el espacio disponible en el disco.

El objetivo es comparar los distintos métodos de asignación y observar sus diferencias en cuanto al almacenamiento, acceso a los archivos y uso del espacio.

## Tecnologías utilizadas

- Lenguaje C.
- GCC para la compilación.
- Make para facilitar la compilación.
- Git y GitHub para el control de versiones.

## Mecanismos de asignación implementados

### 1. Asignación contigua

En este método, los bloques de un archivo se almacenan uno al lado del otro, ocupando posiciones consecutivas dentro del disco. Para crear un archivo, el sistema debe encontrar una cantidad suficiente de bloques libres que estén juntos.

Este método permite acceder rápidamente a los bloques de un archivo, pero puede generar fragmentación externa, ya que con el tiempo los espacios libres pueden quedar separados y dificultar la creación de nuevos archivos.

### 2. Asignación enlazada

En la asignación enlazada, los bloques de un archivo pueden estar distribuidos en distintas posiciones del disco. Cada bloque mantiene una referencia que permite continuar hacia el siguiente bloque del archivo.

Este método no necesita que los bloques estén juntos, por lo que permite aprovechar espacios libres distribuidos en el disco. Sin embargo, para llegar a un bloque específico puede ser necesario recorrer los bloques anteriores, lo que aumenta el costo de acceso.

### 3. Asignación indexada

En este método, cada archivo cuenta con un bloque índice que almacena las referencias a los bloques donde se encuentran sus datos.

Esto permite que los bloques del archivo estén distribuidos en distintas partes del disco y facilita la ubicación de la información mediante el índice. Como desventaja, se necesita espacio adicional para almacenar dicho índice.

## Funcionamiento de la simulación

Al iniciar el programa, el usuario debe ingresar los parámetros que definirán la simulación:

- Tamaño del disco en MB.
- Tamaño de los bloques en KB.
- Tamaño mínimo de los archivos en KB.
- Tamaño máximo de los archivos en KB.
- Método de asignación que se desea utilizar.

Una vez ingresados los datos, el programa inicializa el disco y comienza a generar archivos de manera aleatoria, intentando almacenarlos según el método seleccionado.

Durante la simulación:

- Se crea un archivo cada 2 segundos.
- A partir del segundo 30, se realizan actividades periódicas cada 5 segundos.
- Se eliminan archivos seleccionados aleatoriamente.
- Se realizan accesos a posiciones lógicas aleatorias de archivos activos.
- Se muestra información sobre los archivos creados, eliminados y los accesos realizados.

La simulación finaliza cuando ya no es posible crear otro archivo y, al terminar, se muestran las estadísticas finales del disco.

## Acceso a posiciones lógicas

Durante las actividades periódicas, el programa selecciona un archivo activo y una posición lógica aleatoria dentro de él. A partir de esa posición, determina el bloque lógico correspondiente y el bloque físico donde se encuentra almacenada la información.

El costo de acceso depende del método de asignación utilizado:

- **Contigua:** requiere 1 acceso, ya que permite ubicar directamente el bloque.
- **Enlazada:** el número de accesos depende de la posición del bloque al que se desea llegar, debido a que puede ser necesario recorrer los bloques anteriores.
- **Indexada:** requiere 2 accesos, uno para consultar el bloque índice y otro para acceder al bloque de datos.

## Estadísticas finales

Al finalizar la simulación, se muestran estadísticas que permiten observar cómo se utilizó el disco durante la ejecución.

Entre los resultados se encuentran:

- Cantidad de archivos creados.
- Cantidad de archivos eliminados.
- Cantidad de archivos que permanecen activos.
- Cantidad total de bloques del disco.
- Cantidad de bloques ocupados.
- Cantidad de bloques libres.
- Porcentaje de utilización del disco.
- Fragmentación externa.
- Promedio de accesos realizados.

Estos resultados permiten tener una visión general del comportamiento del método de asignación utilizado y del espacio disponible en el disco al finalizar la simulación.

## Descripción de los archivos

- **`archivo.h`**: contiene las declaraciones de estructuras y funciones relacionadas con los archivos.
- **`archivo.c`**: se encarga de administrar la lista de archivos, sus identificadores, estados y visualización.
- **`disco.h`**: define las estructuras y funciones relacionadas con el disco y sus bloques.
- **`disco.c`**: inicializa y administra los bloques del disco, además de mostrar su estado.
- **`asignacion.h`**: contiene las declaraciones de las funciones utilizadas para los mecanismos de asignación.
- **`asignacion.c`**: implementa los métodos de asignación, liberación de bloques y cálculo de fragmentación.
- **`simulacion.h`**: define la configuración y las funciones necesarias para ejecutar la simulación.
- **`simulacion.c`**: contiene la lógica principal de la simulación, incluyendo creación, eliminación, accesos y estadísticas.
- **`main.c`**: corresponde al punto de entrada del programa.
- **`Makefile`**: permite compilar el proyecto mediante comandos más simples.

## Compilación

Para compilar el proyecto es necesario tener GCC y Make instalados.

Desde la terminal, ubicándose en la carpeta principal del proyecto, se debe ejecutar:

```bash
make
```

Esto genera el ejecutable `tarea3`.

Para eliminar los archivos generados durante la compilación:

```bash
make clean
```

Para limpiar y volver a compilar el proyecto:

```bash
make clean && make
```

## Ejecución

Una vez compilado, el programa se ejecuta mediante:

```bash
./tarea3
```

Luego, se deben ingresar los parámetros solicitados por el programa para comenzar la simulación.

## Decisiones de diseño

Para realizar la simulación, se utilizó una estructura que representa el disco y permite llevar el control de sus bloques libres y ocupados. Los archivos se administran mediante una lista que almacena información como su identificador, tamaño, bloques utilizados, método de asignación y estado.

Los tres métodos utilizan las mismas estructuras generales, pero cada uno aplica una forma diferente de buscar y almacenar los bloques. Esto permite realizar las simulaciones por separado y observar cómo cambia el comportamiento del disco dependiendo del mecanismo seleccionado.

Además, se incorporaron eventos periódicos de creación, eliminación y acceso a archivos para que la simulación sea dinámica y permita obtener estadísticas al finalizar.

## Autora

**Cinthya Fuentealba Bravo**

Ingeniería Civil en Informática y Telecomunicaciones  
Universidad Diego Portales

Asignatura: Sistemas Operativos  
Sección: 3  
Profesor: Cristian Villavicencio
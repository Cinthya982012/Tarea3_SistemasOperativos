#include <stdio.h>

#include "disk.h"

int main(void)
{
    printf("====================================\n");
    printf("      SIMULADOR DE DISCO - TAREA 3\n");
    printf("====================================\n");

    Disk disk;

    if (disk_init(&disk, 16) != 0) {
        printf("Error al inicializar el disco.\n");
        return 1;
    }

    printf("\nDisco inicializado correctamente.\n");

    disk_print(&disk);

    disk_destroy(&disk);

    printf("\nMemoria del disco liberada correctamente.\n");

    return 0;
}
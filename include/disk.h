#ifndef DISK_H
#define DISK_H

#include <stddef.h>

/* Estado de cada bloque del disco */
typedef enum {
    BLOCK_FREE = 0,
    BLOCK_OCCUPIED = 1
} BlockState;

/* Representación lógica del disco */
typedef struct {
    size_t total_blocks;
    size_t free_blocks;
    size_t occupied_blocks;
    BlockState *blocks;
} Disk;

/* Funciones para administrar el disco */
int disk_init(Disk *disk, size_t total_blocks);
void disk_destroy(Disk *disk);
void disk_print(const Disk *disk);
size_t disk_count_free(const Disk *disk);
size_t disk_count_occupied(const Disk *disk);

#endif
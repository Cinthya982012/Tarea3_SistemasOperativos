#include <stdio.h>
#include <stdlib.h>

#include "disk.h"

int disk_init(Disk *disk, size_t total_blocks)
{
    if (disk == NULL || total_blocks == 0) {
        return -1;
    }

    disk->blocks = calloc(total_blocks, sizeof(BlockState));

    if (disk->blocks == NULL) {
        return -1;
    }

    disk->total_blocks = total_blocks;
    disk->free_blocks = total_blocks;
    disk->occupied_blocks = 0;

    return 0;
}

void disk_destroy(Disk *disk)
{
    if (disk == NULL) {
        return;
    }

    free(disk->blocks);

    disk->blocks = NULL;
    disk->total_blocks = 0;
    disk->free_blocks = 0;
    disk->occupied_blocks = 0;
}

size_t disk_count_free(const Disk *disk)
{
    if (disk == NULL || disk->blocks == NULL) {
        return 0;
    }

    size_t count = 0;

    for (size_t i = 0; i < disk->total_blocks; i++) {
        if (disk->blocks[i] == BLOCK_FREE) {
            count++;
        }
    }

    return count;
}

size_t disk_count_occupied(const Disk *disk)
{
    if (disk == NULL || disk->blocks == NULL) {
        return 0;
    }

    size_t count = 0;

    for (size_t i = 0; i < disk->total_blocks; i++) {
        if (disk->blocks[i] == BLOCK_OCCUPIED) {
            count++;
        }
    }

    return count;
}

void disk_print(const Disk *disk)
{
    if (disk == NULL || disk->blocks == NULL) {
        printf("Error: disco no inicializado.\n");
        return;
    }

    printf("\n========== ESTADO DEL DISCO ==========\n");

    for (size_t i = 0; i < disk->total_blocks; i++) {
        if (disk->blocks[i] == BLOCK_FREE) {
            printf("[ %zu: LIBRE ] ", i);
        } else {
            printf("[ %zu: OCUPADO ] ", i);
        }

        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }

    printf("\n------------------------------------\n");
    printf("Bloques totales:   %zu\n", disk->total_blocks);
    printf("Bloques libres:    %zu\n", disk_count_free(disk));
    printf("Bloques ocupados:  %zu\n", disk_count_occupied(disk));
    printf("====================================\n");
}
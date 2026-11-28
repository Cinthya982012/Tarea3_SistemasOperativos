#ifndef FILE_H
#define FILE_H

#include <stddef.h>

/* Tipos de asignación */
typedef enum {
    ALLOCATION_CONTIGUOUS = 1,
    ALLOCATION_LINKED = 2,
    ALLOCATION_INDEXED = 3
} AllocationMethod;

/* Representación de un archivo simulado */
typedef struct {
    int id;
    size_t size_kb;
    size_t blocks_needed;
    size_t *block_indices;
    AllocationMethod method;
    int active;
} File;

/* Lista de archivos del sistema */
typedef struct {
    File *files;
    size_t count;
    size_t capacity;
    int next_id;
} FileList;

/* Funciones de administración de archivos */
void file_list_init(FileList *list);
void file_list_destroy(FileList *list);
File *file_find(FileList *list, int id);
const char *allocation_method_name(AllocationMethod method);
void file_list_print(const FileList *list);

#endif
#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#define MAX_LIBROS 10
#define LEN_TITULO 100
#define LEN_AUTOR 50
#define LEN_ESTADO 15
#define LEN_FECHA 11 

typedef struct {
    int id;
    char titulo[LEN_TITULO + 1];
    char autor[LEN_AUTOR + 1];
    char fechaPublicacion[LEN_FECHA]; 
    char estado[LEN_ESTADO + 1]; 
} Libro;

void limpiarBuffer();

void registrarLibro(Libro biblioteca[], int *cantidad);
void mostrarLibros(const Libro biblioteca[], int cantidad);
void buscarLibro(const Libro biblioteca[], int cantidad);
void actualizarEstado(Libro biblioteca[], int cantidad);
void eliminarLibro(Libro biblioteca[], int *cantidad);

#endif
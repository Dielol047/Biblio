#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "biblioteca.h"

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int esSoloLetras(const char *str) {
    if (strlen(str) == 0) return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha((unsigned char)str[i]) && !isspace((unsigned char)str[i])) {
            return 0;
        }
    }
    return 1;
}

int esFechaValida(const char *fecha) {
    int dia, mes, anio;
    if (sscanf(fecha, "%d/%d/%d", &dia, &mes, &anio) != 3) {
        return 0;
    }
    if (anio <= 0) return 0;
    if (mes < 1 || mes > 12) return 0;
    if (dia < 1 || dia > 31) return 0;
    
    if ((mes == 4 || mes == 6 || mes == 9 || mes == 11) && dia > 30) return 0;
    if (mes == 2) {
        int esBisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
        if (dia > (esBisiesto ? 29 : 28)) return 0;
    }
    
    return 1;
}

void registrarLibro(Libro biblioteca[], int *cantidad) {
    if (*cantidad >= MAX_LIBROS) {
        printf("Error: La biblioteca esta llena (Max %d libros).\n", MAX_LIBROS);
        return;
    }

    Libro nuevoLibro;
    int idUnico = 0;

    printf("\n--- Registrar Libro ---\n");
    
    do {
        idUnico = 1;
        printf("Ingrese ID del libro (Entero positivo): ");
        if (scanf("%d", &nuevoLibro.id) != 1) {
            printf("Error: Debe ingresar un numero entero.\n");
            limpiarBuffer();
            idUnico = 0;
            continue;
        }
        
        if (nuevoLibro.id <= 0) {
            printf("Error: El ID debe ser positivo.\n");
            idUnico = 0;
            continue; 
        }

        for (int i = 0; i < *cantidad; i++) {
            if (biblioteca[i].id == nuevoLibro.id) {
                printf("Error: El ID %d ya existe.\n", nuevoLibro.id);
                idUnico = 0;
                break;
            }
        }
    } while (!idUnico);
    limpiarBuffer();

    printf("Ingrese Titulo: ");
    fgets(nuevoLibro.titulo, LEN_TITULO, stdin);
    nuevoLibro.titulo[strcspn(nuevoLibro.titulo, "\n")] = 0;

    int autorValido = 0;
    do {
        printf("Ingrese Autor (Solo letras): ");
        fgets(nuevoLibro.autor, LEN_AUTOR, stdin);
        nuevoLibro.autor[strcspn(nuevoLibro.autor, "\n")] = 0;

        if (esSoloLetras(nuevoLibro.autor)) {
            autorValido = 1;
        } else {
            printf("Error: El autor solo puede contener letras.\n");
        }
    } while (!autorValido);

    int fechaValida = 0;
    do {
        printf("Ingrese Fecha de publicacion (DD/MM/AAAA) Use / para separar : ");
        fgets(nuevoLibro.fechaPublicacion, LEN_FECHA, stdin);
        size_t len = strlen(nuevoLibro.fechaPublicacion);
        if (len > 0 && nuevoLibro.fechaPublicacion[len-1] == '\n') {
            nuevoLibro.fechaPublicacion[len-1] = '\0';
        } else {
             if(len == LEN_FECHA - 1 && nuevoLibro.fechaPublicacion[len-1] != '\0') {
                 limpiarBuffer();
             }
        }

        if (esFechaValida(nuevoLibro.fechaPublicacion)) {
            fechaValida = 1;
        } else {
            printf("Error: Fecha invalida o formato incorrecto (Use DD/MM/AAAA).\n");
        }
    } while (!fechaValida);

    strcpy(nuevoLibro.estado, "Disponible");

    biblioteca[*cantidad] = nuevoLibro;
    (*cantidad)++;
    printf("Libro registrado exitosamente.\n");
}

void mostrarLibros(const Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    printf("\n%-5s | %-30s | %-20s | %-12s | %-10s\n", "ID", "Titulo", "Autor", "F. Publ", "Estado");
    printf("------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%-5d | %-30s | %-20s | %-12s | %-10s\n", 
               biblioteca[i].id, 
               biblioteca[i].titulo, 
               biblioteca[i].autor, 
               biblioteca[i].fechaPublicacion, 
               biblioteca[i].estado);
    }
}

void buscarLibro(const Libro biblioteca[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros para buscar.\n");
        return;
    }

    int opcion;
    printf("\nBuscar por:\n1. ID\n2. Titulo\nSeleccione: ");
    scanf("%d", &opcion);
    limpiarBuffer();

    int encontrado = 0;
    if (opcion == 1) {
        int idBusqueda;
        printf("Ingrese ID a buscar: ");
        if (scanf("%d", &idBusqueda) == 1) {
            for (int i = 0; i < cantidad; i++) {
                if (biblioteca[i].id == idBusqueda) {
                    printf("\nLibro Encontrado:\n");
                    printf("ID: %d\nTitulo: %s\nAutor: %s\nFecha: %s\nEstado: %s\n",
                           biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor,
                           biblioteca[i].fechaPublicacion, biblioteca[i].estado);
                    encontrado = 1;
                    break;
                }
            }
        }
    } else if (opcion == 2) {
        char tituloBusqueda[LEN_TITULO];
        printf("Ingrese Titulo a buscar: ");
        fgets(tituloBusqueda, LEN_TITULO, stdin);
        tituloBusqueda[strcspn(tituloBusqueda, "\n")] = 0;

        for (int i = 0; i < cantidad; i++) {
            if (strcasecmp(biblioteca[i].titulo, tituloBusqueda) == 0) {
                 printf("\nLibro Encontrado:\n");
                    printf("ID: %d\nTitulo: %s\nAutor: %s\nFecha: %s\nEstado: %s\n",
                           biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor,
                           biblioteca[i].fechaPublicacion, biblioteca[i].estado);
                encontrado = 1;
            }
        }
    } else {
        printf("Opcion invalida.\n");
        return;
    }

    if (!encontrado) {
        printf("Libro no encontrado.\n");
    }
}

void actualizarEstado(Libro biblioteca[], int cantidad) {
    int idBusqueda;
    printf("\nIngrese ID del libro para cambiar estado: ");
    if(scanf("%d", &idBusqueda) != 1) {
        limpiarBuffer();
        printf("ID Invalido.\n");
        return;
    }

    for (int i = 0; i < cantidad; i++) {
        if (biblioteca[i].id == idBusqueda) {
            if (strcmp(biblioteca[i].estado, "Disponible") == 0) {
                strcpy(biblioteca[i].estado, "Prestado");
            } else {
                strcpy(biblioteca[i].estado, "Disponible");
            }
            printf("Estado actualizado a: %s\n", biblioteca[i].estado);
            return;
        }
    }
    printf("Libro con ID %d no encontrado.\n", idBusqueda);
}

void eliminarLibro(Libro biblioteca[], int *cantidad) {
    int idBusqueda;
    printf("\nIngrese ID del libro a eliminar: ");
    if(scanf("%d", &idBusqueda) != 1) {
        limpiarBuffer();
        printf("ID Invalido.\n");
        return;
    }
    
    int indiceEliminar = -1;
    for (int i = 0; i < *cantidad; i++) {
        if (biblioteca[i].id == idBusqueda) {
            indiceEliminar = i;
            break;
        }
    }

    if (indiceEliminar != -1) {
        for (int i = indiceEliminar; i < *cantidad - 1; i++) {
            biblioteca[i] = biblioteca[i + 1];
        }
        (*cantidad)--;
        printf("Libro eliminado exitosamente.\n");
    } else {
        printf("Libro con ID %d no encontrado.\n", idBusqueda);
    }
}
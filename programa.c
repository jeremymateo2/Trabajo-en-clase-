#include <stdio.h>
#include <string.h>

typedef struct {
    char nombre[50];
    int edad;
} Persona;

void imprimirPersonaArchivo(FILE *archivo, Persona *p) {
    fprintf(archivo, "Nombre: %s\n", p->nombre);
    fprintf(archivo, "Edad: %d\n\n", p->edad);
}

int main() {
    Persona personas[2];
    FILE *archivo;

 
    archivo = fopen("personas.txt", "w");
    if (archivo == NULL) {
        printf("Error al abrir el archivo\n");
        return 1;
    }

    for (int i = 0; i < 2; i++) {

        printf("Ingrese el nombre de la persona %d: ", i + 1);
        scanf(" %49[^\n]", personas[i].nombre);  

        do {
            printf("Ingrese la edad de la persona %d: ", i + 1);
            scanf("%d", &personas[i].edad);

            if (personas[i].edad < 0 || personas[i].edad > 150) {
                printf("Edad inválida. Intente nuevamente.\n");
            }
        } while (personas[i].edad < 0 || personas[i].edad > 150);
    }

    for (int i = 0; i < 2; i++) {
        imprimirPersonaArchivo(archivo, &personas[i]);
    }

    fclose(archivo);

    printf("\nArchivo personas.txt creado correctamente.\n");

    archivo = fopen("personas.txt", "r");
    if (archivo == NULL) {
        printf("Error al abrir el archivo para lectura\n");
        return 1;
    }


    char etiqueta[20];
    char nombre[50];
    int edad;

    while (fscanf(archivo, "%[^:]: %[^\n]\n", etiqueta, nombre) == 2) {
        fscanf(archivo, "%[^:]: %d\n\n", etiqueta, &edad);

        printf("Nombre: %s\n", nombre);
        printf("Edad: %d\n\n", edad);
    }

    fclose(archivo);

    return 0;
}




/*
    TP1 - Sintaxis y Semántica de los Lenguajes

    Implementación de un AFD para reconocimiento de:
    - Constantes decimales
    - Constantes octales
    - Constantes hexadecimales

    El programa procesa carácter por carácter
    utilizando una tabla de transición.
*/


#include <stdio.h>
#include <ctype.h>
#include "../include/afd.h"


/*
    Clasifica un carácter según el tipo
    necesario para el AFD.
*/

TipoChar clasificarCaracter(char c) {

    if (c == '0')
        return CHAR_CERO;

    if (c >= '1' && c <= '7')
        return CHAR_1_7;

    if (c == '8' || c == '9')
        return CHAR_8_9;

    if (c == 'x' || c == 'X')
        return CHAR_X;

    if ((c >= 'a' && c <= 'f') ||
        (c >= 'A' && c <= 'F'))
        return CHAR_HEX;

    return CHAR_OTRO;
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Uso: %s <archivo>\n", argv[0]);
        return 1;
    }

    FILE *archivo = fopen(argv[1], "r");

    if (archivo == NULL) {
        printf("No se pudo abrir el archivo\n");
        return 1;
    }

/*
    Tabla de transición del autómata.

    Filas:
    Estados actuales.

    Columnas:
    Tipos de caracteres.

    El valor almacenado indica
    el próximo estado.
*/

    Estado TT[CANT_ESTADOS][CANT_TIPOS] = {

        {ESTADO_CERO, ESTADO_DECIMAL, ESTADO_DECIMAL,
         ESTADO_ERROR, ESTADO_ERROR, ESTADO_ERROR},

        {ESTADO_OCTAL, ESTADO_OCTAL, ESTADO_ERROR,
         ESTADO_HEX_PREFIJO, ESTADO_ERROR, ESTADO_ERROR},

        {ESTADO_DECIMAL, ESTADO_DECIMAL, ESTADO_DECIMAL,
         ESTADO_ERROR, ESTADO_ERROR, ESTADO_ERROR},

        {ESTADO_OCTAL, ESTADO_OCTAL, ESTADO_ERROR,
         ESTADO_ERROR, ESTADO_ERROR, ESTADO_ERROR},

        {ESTADO_HEXA, ESTADO_HEXA, ESTADO_HEXA,
         ESTADO_ERROR, ESTADO_HEXA, ESTADO_ERROR},

        {ESTADO_HEXA, ESTADO_HEXA, ESTADO_HEXA,
         ESTADO_ERROR, ESTADO_HEXA, ESTADO_ERROR},

        {ESTADO_ERROR, ESTADO_ERROR, ESTADO_ERROR,
         ESTADO_ERROR, ESTADO_ERROR, ESTADO_ERROR}
    };

    char buffer[256];

    int indice = 0;

    int c;

    Estado estadoActual = ESTADO_INICIAL;



    /*
    Lee el archivo carácter por carácter
    hasta llegar al final.
*/

    while ((c = fgetc(archivo)) != EOF) {

        if (c == ',') {

            buffer[indice] = '\0';

            printf("%s ", buffer);

            switch (estadoActual) {

                case ESTADO_DECIMAL:
                    printf("DECIMAL\n");
                    break;

                case ESTADO_OCTAL:
                case ESTADO_CERO:
                    printf("OCTAL\n");
                    break;

                case ESTADO_HEXA:
                    printf("HEXADECIMAL\n");
                    break;

                default:
                    printf("NO RECONOCIDA\n");
            }

            indice = 0;

            estadoActual = ESTADO_INICIAL;

            continue;
        }

        buffer[indice++] = c;

        TipoChar tipo = clasificarCaracter(c);

        estadoActual = TT[estadoActual][tipo];
    }

    buffer[indice] = '\0';

    if (indice > 0) {

        printf("%s ", buffer);
/*
    Determina el tipo de constante
    según el estado final alcanzado.
*/
        switch (estadoActual) {

            case ESTADO_DECIMAL:
                printf("DECIMAL\n");
                break;

            case ESTADO_OCTAL:
            case ESTADO_CERO:
                printf("OCTAL\n");
                break;

            case ESTADO_HEXA:
                printf("HEXADECIMAL\n");
                break;

            default:
                printf("NO RECONOCIDA\n");
        }
    }

    fclose(archivo);

    return 0;
}
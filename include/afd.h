#ifndef AFD_H
#define AFD_H

typedef enum {
    ESTADO_INICIAL,
    ESTADO_CERO,
    ESTADO_DECIMAL,
    ESTADO_OCTAL,
    ESTADO_HEX_PREFIJO,
    ESTADO_HEXA,
    ESTADO_ERROR,
    CANT_ESTADOS
} Estado;

typedef enum {
    CHAR_CERO,
    CHAR_1_7,
    CHAR_8_9,
    CHAR_X,
    CHAR_HEX,
    CHAR_OTRO,
    CANT_TIPOS
} TipoChar;

#endif
# TP1 - Sintaxis y Semántica de los Lenguajes

## Descripción

Trabajo práctico realizado para la materia
Sintaxis y Semántica de los Lenguajes.

El programa implementa un Autómata Finito Determinístico (AFD)
para reconocer constantes enteras del lenguaje C.

## Tipos reconocidos

- Decimal
- Octal
- Hexadecimal

## Funcionamiento

El programa:

1. Lee un archivo de entrada.
2. Procesa carácter por carácter.
3. Utiliza una tabla de transición.
4. Determina el tipo de constante según el estado final.

## Estructura del proyecto

```text
bin/
include/
input/
src/
Makefile
README.md

## Entrega realizada mediante Pull Request
/*********************************************************************************************************************
Copyright (c) 2026, Saab Araoz Melina <melinasaabaraoz@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*********************************************************************************************************************/

/** @file main.c
 ** @brief Codigo fuente principal del proyecto
 **/

/* === Headers files inclusions ==================================================================================== */

#include <stdio.h>
#include "alumno.h"
#include "serializar.h"

/* === Macros definitions ========================================================================================== */

/* === Private data type declarations ============================================================================== */

/* === Private function declarations =============================================================================== */

static int SerializarCadena(const char campo[], const char valor[], char buffer[], uint32_t disponibles);
static int SerializarEntero(const char campo[], uint32_t valor, char buffer[], uint32_t disponibles);

/* === Private variable definitions ================================================================================ */

/**
 * @brief Funcion para serializar una cadena de caracteres
 *
 * @param campo         Campo a serializar
 * @param valor         Valor a serializar
 * @param buffer        Cadena de caracteres donde se guardarán los datos serializados
 * @param disponibles   Espacio disponible en la cadena de caracteres
 * @return int          Cantidad de caracteres escritos en la cadena de caracteres o -1 si hubo un error
 */
static int SerializarCadena(const char campo[], const char valor[], char buffer[], uint32_t disponibles) {
  return snprintf(buffer, disponibles, "\"%s\":\"%s\",", campo, valor);
}

/**
 * @brief Funcion para serializar un entero
 *
 * @param campo         Campo a serializar
 * @param valor         Valor a serializar
 * @param buffer        Cadena de caracteres donde se guardarán los datos serializados
 * @param disponibles   Espacio disponible en la cadena de caracteres
 * @return int          Cantidad de caracteres escritos en la cadena de caracteres o -1 si hubo un error
 */
static int SerializarEntero(const char campo[], uint32_t valor, char buffer[], uint32_t disponibles) {
  return snprintf(buffer, disponibles, "\"%s\":%d", campo, valor);
}

/* === Public variable definitions ================================================================================= */

int Serializar(const alumno_t alumno, char *buffer, uint32_t size) {
  int escritos;
  int resultado;

  buffer[0] = '{';
  buffer++;
  escritos = 1;
  resultado = SerializarCadena("Nombre", alumno->nombre, buffer, size - escritos);
  if (resultado < 0 || (uint32_t)resultado >= size - escritos) {
    return -1; //! Error en la serialización
  }

  buffer = buffer + resultado;
  escritos += resultado;
  resultado = SerializarCadena("Apellido", alumno->apellido, buffer, size - escritos);
  if (resultado < 0 || (uint32_t)resultado >= size - escritos) {
    return -1; //! Error en la serialización
  }

  buffer = buffer + resultado;
  escritos += resultado;
  resultado = SerializarEntero("Documento", alumno->documento, buffer, size - escritos);
  if (resultado < 0 || (uint32_t)resultado >= size - escritos) {
    return -1; //! Error en la serialización
  }
  buffer = buffer + resultado;
  escritos += resultado;
  buffer[0] = '}';
  buffer++;
  buffer[0] = '\0';
  escritos++;

  return escritos;
}

/* === Private function definitions ================================================================================ */

/* === Public function implementation ============================================================================== */

/* === End of documentation ======================================================================================== */

/**
* @author      Jeremy Simon Thornton
* @copyright   2024, 2025, 2026 Jeremy Simon Thornton
*
*/
#ifndef DOS_ERROR_H
#define DOS_ERROR_H

#include "dos_error_types.h"

const char* dos_strerror(dos_error_code_t err);

void dos_perror(const char* prefix, dos_error_code_t err);

#endif

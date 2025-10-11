//
// Created by lavar on 10/10/2025.
//

#ifndef PROYECTO1__DATOS_II_MEMORYOVERRIDE_H
#define PROYECTO1__DATOS_II_MEMORYOVERRIDE_H

// Este header redefine 'new' para incluir el archivo y línea automáticamente
#ifdef new
#undef new
#endif
#define new new(__FILE__, __LINE__)

#endif //PROYECTO1__DATOS_II_MEMORYOVERRIDE_H
#ifndef PROCESOPAR_H
#define PROCESOPAR_H

#ifdef _WIN32
    #include <windows.h>
#else
    #include <pthread.h>
    #include <unistd.h>
    #include <sys/wait.h>
    #include <signal.h>
    #include <sys/types.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tipo de estado
typedef unsigned int Estado_t;

// Valores de retorno
#define E_OK                0
#define E_PAR_INC           1
#define E_CREAR_PIPE        2
#define E_CREAR_PROCESO     3
#define E_PROCESO_NULO      4
#define E_ENVIO_FALLIDO     5
#define E_THREAD_FALLIDO    6
#define E_PROCESO_INACTIVO  7
#define E_ESCRITURA         8
#define E_LECTURA           9
#define E_MEMORIA           10

// Estructura del proceso par
typedef struct ProcesoPar {
#ifdef _WIN32
    PROCESS_INFORMATION processInfo;
    HANDLE hInputWrite;
    HANDLE hOutputRead;
    HANDLE hListenerThread;
    CRITICAL_SECTION criticalSection;
#else
    pid_t pid;
    int pipeToChild[2];
    int pipeFromChild[2];
    pthread_t listenerThread;
    pthread_mutex_t mutex;
#endif
    int activo;
    Estado_t (*funcionEscucha)(const char*, int);
} ProcesoPar_t;

// Prototipos de funciones
Estado_t lanzarProcesoPar(const char* nombreArchivoEjecutable,
                         const char** listaLineaComando,
                         ProcesoPar_t** procesoPar);

Estado_t destruirProcesoPar(ProcesoPar_t* procesoPar);

Estado_t enviarMensajeProcesoPar(ProcesoPar_t* procesoPar,
                                const char* mensaje,
                                int longitud);

Estado_t establecerFuncionDeEscucha(ProcesoPar_t* procesoPar,
                                   Estado_t (*f)(const char*, int));

void imprimirEstado(const char* operacion, Estado_t estado);
const char* obtenerDescripcionError(Estado_t estado);

#endif
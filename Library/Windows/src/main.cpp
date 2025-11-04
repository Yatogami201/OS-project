#include <stdio.h>
#include <string.h>
#include "ProcesoPar.h"

#ifdef _WIN32
    #include <windows.h>
    #define SLEEP(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define SLEEP(ms) usleep((ms) * 1000)
#endif

Estado_t funcionEscucha(const char* mensaje, int longitud) {
    printf("[HIJO] (%d bytes): %.*s", longitud, longitud, mensaje);
    if (longitud > 0 && mensaje[longitud-1] != '\n') printf("\n");
    return E_OK;
}

int main() {
    printf("=== PRUEBA PROCESOS PARES ===\n\n");

    ProcesoPar_t* procesoPar = NULL;
    Estado_t estado;

#ifdef _WIN32
    const char* ejecutable = "cmd.exe";
    const char* args[] = {"/Q", NULL};
#else
    const char* ejecutable = "/bin/bash";
    const char* args[] = {NULL};
#endif

    printf("1. Lanzando proceso: %s\n", ejecutable);
    estado = lanzarProcesoPar(ejecutable, args, &procesoPar);
    imprimirEstado("lanzarProcesoPar", estado);
    if (estado != E_OK) return 1;

    printf("2. Estableciendo escucha\n");
    estado = establecerFuncionDeEscucha(procesoPar, funcionEscucha);
    imprimirEstado("establecerFuncionDeEscucha", estado);

    printf("3. Enviando comandos\n");
#ifdef _WIN32
    const char* comandos[] = {
        "echo Hola desde Windows\r\n",
        "dir\r\n",
        "echo Fin\r\n",
        NULL
    };
#else
    const char* comandos[] = {
        "echo 'Hola desde Linux'\n",
        "ls\n",
        "echo 'Fin'\n",
        NULL
    };
#endif

    for(int i=0; comandos[i]; i++) {
        printf("Enviando: %s", comandos[i]);
        estado = enviarMensajeProcesoPar(procesoPar, comandos[i], strlen(comandos[i]));
        imprimirEstado("enviarMensaje", estado);
        SLEEP(1000);
    }

    SLEEP(2000);
    printf("4. Destruyendo proceso\n");
    estado = destruirProcesoPar(procesoPar);
    imprimirEstado("destruirProcesoPar", estado);

    printf("\n=== FIN PRUEBA ===\n");
    return 0;
}
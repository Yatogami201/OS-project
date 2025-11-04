#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "../include/ProcesoPar.h"

#define SLEEP(ms) usleep((ms) * 1000)

Estado_t funcionEscucha(const char* mensaje, int longitud) {
    printf("[HIJO] (%d bytes): %.*s", longitud, longitud, mensaje);
    if (longitud > 0 && mensaje[longitud-1] != '\n') printf("\n");
    return E_OK;
}

int main() {
    printf("=== PRUEBA PROCESOS PARES - LINUX ===\n\n");

    ProcesoPar_t* procesoPar = NULL;
    Estado_t estado;

    const char* ejecutable = "/bin/bash";
    const char* args[] = {"--norc", "--noprofile", NULL};

    printf("1. Lanzando proceso: %s\n", ejecutable);
    estado = lanzarProcesoPar(ejecutable, args, &procesoPar);
    imprimirEstado("lanzarProcesoPar", estado);
    if (estado != E_OK) return 1;

    printf("2. Estableciendo escucha\n");
    estado = establecerFuncionDeEscucha(procesoPar, funcionEscucha);
    imprimirEstado("establecerFuncionDeEscucha", estado);

    printf("3. Enviando comandos\n\n");

    const char* comandos[] = {
        "echo '=== INICIO PRUEBA LINUX ==='\n",
        "echo 'Comando 1: Hola desde Linux'\n",
        "echo 'Comando 2: Directorio actual'\n",
        "pwd\n",
        "echo 'Comando 3: Listado de archivos'\n",
        "ls -la\n",
        "echo 'Comando 4: Fecha y hora'\n",
        "date\n",
        "echo 'Comando 5: Usuario actual'\n",
        "whoami\n",
        "echo '=== FIN PRUEBA LINUX ==='\n",
        "exit\n",
        NULL
    };

    for(int i=0; comandos[i]; i++) {
        printf("[ENVIANDO] %s", comandos[i]);
        estado = enviarMensajeProcesoPar(procesoPar, comandos[i], strlen(comandos[i]));
        imprimirEstado("enviarMensaje", estado);
        SLEEP(800);
    }

    printf("\n4. Esperando respuestas finales...\n");
    SLEEP(3000);

    printf("5. Destruyendo proceso\n");
    estado = destruirProcesoPar(procesoPar);
    imprimirEstado("destruirProcesoPar", estado);

    printf("\n=== FIN PRUEBA LINUX ===\n");
    return 0;
}
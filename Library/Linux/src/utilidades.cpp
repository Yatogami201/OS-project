#include "../include/ProcesoPar.h"

void imprimirEstado(const char* operacion, Estado_t estado) {
    printf("[%s] ", operacion);
    switch(estado) {
        case E_OK: printf("OK\n"); break;
        case E_PAR_INC: printf("ERROR: Parámetro incorrecto\n"); break;
        case E_CREAR_PIPE: printf("ERROR: No se pudo crear tubería\n"); break;
        case E_CREAR_PROCESO: printf("ERROR: No se pudo crear proceso\n"); break;
        case E_PROCESO_NULO: printf("ERROR: Proceso nulo\n"); break;
        case E_ENVIO_FALLIDO: printf("ERROR: Fallo al enviar mensaje\n"); break;
        case E_THREAD_FALLIDO: printf("ERROR: No se pudo crear thread\n"); break;
        case E_PROCESO_INACTIVO: printf("ERROR: Proceso inactivo\n"); break;
        case E_ESCRITURA: printf("ERROR: Error de escritura\n"); break;
        case E_LECTURA: printf("ERROR: Error de lectura\n"); break;
        case E_MEMORIA: printf("ERROR: Error de memoria\n"); break;
        default: printf("ERROR DESCONOCIDO: %d\n", estado);
    }
}

const char* obtenerDescripcionError(Estado_t estado) {
    switch(estado) {
        case E_OK: return "Operación exitosa";
        case E_PAR_INC: return "Parámetro incorrecto";
        case E_CREAR_PIPE: return "No se pudo crear la tubería";
        case E_CREAR_PROCESO: return "No se pudo crear el proceso";
        case E_PROCESO_NULO: return "Proceso nulo";
        case E_ENVIO_FALLIDO: return "Fallo al enviar mensaje";
        case E_THREAD_FALLIDO: return "No se pudo crear el thread de escucha";
        case E_PROCESO_INACTIVO: return "Proceso inactivo";
        case E_ESCRITURA: return "Error de escritura";
        case E_LECTURA: return "Error de lectura";
        case E_MEMORIA: return "Error de asignación de memoria";
        default: return "Error desconocido";
    }
}
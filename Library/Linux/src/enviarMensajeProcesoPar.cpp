#include "../include/ProcesoPar.h"

Estado_t enviarMensajeProcesoPar(ProcesoPar_t* procesoPar,
                                const char* mensaje,
                                int longitud) {

    if (!procesoPar || !mensaje || longitud <= 0) return E_PAR_INC;
    if (!procesoPar->activo) return E_PROCESO_INACTIVO;

    ssize_t bytesEscritos = write(procesoPar->pipeToChild[1], mensaje, longitud);
    if (bytesEscritos < 0) {
        return E_ESCRITURA;
    }
    if (bytesEscritos != (ssize_t)longitud) {
        return E_ENVIO_FALLIDO;
    }
    return E_OK;
}
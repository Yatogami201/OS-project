#include "ProcesoPar.h"

Estado_t enviarMensajeProcesoPar(ProcesoPar_t* procesoPar,
                                const char* mensaje,
                                int longitud) {

    if (!procesoPar || !mensaje || longitud <= 0) return E_PAR_INC;
    if (!procesoPar->activo) return E_PROCESO_INACTIVO;

#ifdef _WIN32
    DWORD bytesEscritos;
    if (!WriteFile(procesoPar->hInputWrite, mensaje, longitud, &bytesEscritos, NULL)) {
        return E_ESCRITURA;
    }
    if (bytesEscritos != (DWORD)longitud) return E_ENVIO_FALLIDO;
    FlushFileBuffers(procesoPar->hInputWrite);
    return E_OK;
#else
    return E_ESCRITURA;
#endif
}
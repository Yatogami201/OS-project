// establecerFuncionDeEscucha.cpp
// Este archivo es igual en windows/src/ y linux/src/

#include "ProcesoPar.h"

Estado_t establecerFuncionDeEscucha(ProcesoPar_t* procesoPar,
                                   Estado_t (*f)(const char*, int)) {

    if (!procesoPar) {
        return E_PAR_INC;
    }

    if (!procesoPar->activo) {
        return E_PROCESO_INACTIVO;
    }

#ifdef _WIN32
    EnterCriticalSection(&procesoPar->criticalSection);
    procesoPar->funcionEscucha = f;
    LeaveCriticalSection(&procesoPar->criticalSection);
#else
    pthread_mutex_lock(&procesoPar->mutex);
    procesoPar->funcionEscucha = f;
    pthread_mutex_unlock(&procesoPar->mutex);
#endif

    return E_OK;
}
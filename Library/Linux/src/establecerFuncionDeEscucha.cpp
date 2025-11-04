#include "../include/ProcesoPar.h"

Estado_t establecerFuncionDeEscucha(ProcesoPar_t* procesoPar,
                                   Estado_t (*f)(const char*, int)) {

    if (!procesoPar) {
        return E_PAR_INC;
    }

    if (!procesoPar->activo) {
        return E_PROCESO_INACTIVO;
    }

    pthread_mutex_lock(&procesoPar->mutex);
    procesoPar->funcionEscucha = f;
    pthread_mutex_unlock(&procesoPar->mutex);

    return E_OK;
}
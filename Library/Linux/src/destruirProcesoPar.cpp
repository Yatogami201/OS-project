#include "../include/ProcesoPar.h"

Estado_t destruirProcesoPar(ProcesoPar_t* procesoPar) {

    if (!procesoPar) return E_PROCESO_NULO;

    procesoPar->activo = 0;

    // Esperar a que el thread de escucha termine
    if (procesoPar->listenerThread) {
        pthread_cancel(procesoPar->listenerThread);
        pthread_join(procesoPar->listenerThread, NULL);
    }

    // Terminar el proceso hijo
    if (procesoPar->pid > 0) {
        kill(procesoPar->pid, SIGTERM);

        // Esperar a que el proceso termine
        int status;
        waitpid(procesoPar->pid, &status, 0);
    }

    // Cerrar descriptores de las tuberías
    if (procesoPar->pipeToChild[1] >= 0) {
        close(procesoPar->pipeToChild[1]);
    }
    if (procesoPar->pipeFromChild[0] >= 0) {
        close(procesoPar->pipeFromChild[0]);
    }

    // Destruir el mutex
    pthread_mutex_destroy(&procesoPar->mutex);

    free(procesoPar);
    return E_OK;
}
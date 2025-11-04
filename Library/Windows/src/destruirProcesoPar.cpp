#include "ProcesoPar.h"

Estado_t destruirProcesoPar(ProcesoPar_t* procesoPar) {

    if (!procesoPar) return E_PROCESO_NULO;

#ifdef _WIN32
    procesoPar->activo = FALSE;

    if (procesoPar->hListenerThread) {
        WaitForSingleObject(procesoPar->hListenerThread, 2000);
        CloseHandle(procesoPar->hListenerThread);
    }

    if (procesoPar->processInfo.hProcess) {
        DWORD exitCode;
        if (GetExitCodeProcess(procesoPar->processInfo.hProcess, &exitCode)) {
            if (exitCode == STILL_ACTIVE) {
                TerminateProcess(procesoPar->processInfo.hProcess, 0);
                WaitForSingleObject(procesoPar->processInfo.hProcess, 1000);
            }
        }
        CloseHandle(procesoPar->processInfo.hProcess);
        CloseHandle(procesoPar->processInfo.hThread);
    }

    if (procesoPar->hInputWrite) CloseHandle(procesoPar->hInputWrite);
    if (procesoPar->hOutputRead) CloseHandle(procesoPar->hOutputRead);

    DeleteCriticalSection(&procesoPar->criticalSection);
#else
    procesoPar->activo = 0;
    if (procesoPar->listenerThread) {
        pthread_cancel(procesoPar->listenerThread);
        pthread_join(procesoPar->listenerThread, NULL);
    }
    if (procesoPar->pid > 0) {
        kill(procesoPar->pid, SIGTERM);
        waitpid(procesoPar->pid, NULL, 0);
    }
    if (procesoPar->pipeToChild[1] >= 0) close(procesoPar->pipeToChild[1]);
    if (procesoPar->pipeFromChild[0] >= 0) close(procesoPar->pipeFromChild[0]);
    pthread_mutex_destroy(&procesoPar->mutex);
#endif

    free(procesoPar);
    return E_OK;
}
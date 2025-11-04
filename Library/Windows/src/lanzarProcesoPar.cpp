#include "ProcesoPar.h"

#ifdef _WIN32
DWORD WINAPI threadEscucha(LPVOID lpParam) {
    ProcesoPar_t* procesoPar = (ProcesoPar_t*)lpParam;
    char buffer[4096];
    DWORD bytesLeidos;

    while (procesoPar->activo) {
        if (ReadFile(procesoPar->hOutputRead, buffer, sizeof(buffer) - 1,
                     &bytesLeidos, NULL) && bytesLeidos > 0) {
            buffer[bytesLeidos] = '\0';
            EnterCriticalSection(&procesoPar->criticalSection);
            if (procesoPar->funcionEscucha != NULL) {
                procesoPar->funcionEscucha(buffer, bytesLeidos);
            }
            LeaveCriticalSection(&procesoPar->criticalSection);
        } else {
            DWORD exitCode;
            if (GetExitCodeProcess(procesoPar->processInfo.hProcess, &exitCode)) {
                if (exitCode != STILL_ACTIVE) {
                    procesoPar->activo = FALSE;
                    break;
                }
            }
            Sleep(10);
        }
    }
    return 0;
}

Estado_t lanzarProcesoPar(const char* nombreArchivoEjecutable,
                         const char** listaLineaComando,
                         ProcesoPar_t** procesoPar) {

    if (!nombreArchivoEjecutable || !procesoPar) return E_PAR_INC;

    *procesoPar = (ProcesoPar_t*)malloc(sizeof(ProcesoPar_t));
    if (!*procesoPar) return E_MEMORIA;

    memset(*procesoPar, 0, sizeof(ProcesoPar_t));
    InitializeCriticalSection(&(*procesoPar)->criticalSection);

    // --- Declaración de todas las variables al inicio ---
    SECURITY_ATTRIBUTES saAttr;
    HANDLE hInputRead = NULL, hInputWrite = NULL;
    HANDLE hOutputRead = NULL, hOutputWrite = NULL;
    STARTUPINFOA siStartInfo;
    char lineaComando[4096];

    // --- Inicialización ---
    saAttr.nLength = sizeof(SECURITY_ATTRIBUTES);
    saAttr.lpSecurityDescriptor = NULL;
    saAttr.bInheritHandle = TRUE;
    ZeroMemory(&siStartInfo, sizeof(siStartInfo));
    ZeroMemory(lineaComando, sizeof(lineaComando));

    // --- Creación de pipes ---
    if (!CreatePipe(&hInputRead, &hInputWrite, &saAttr, 0)) goto error;
    if (!SetHandleInformation(hInputWrite, HANDLE_FLAG_INHERIT, 0)) goto error;
    if (!CreatePipe(&hOutputRead, &hOutputWrite, &saAttr, 0)) goto error;
    if (!SetHandleInformation(hOutputRead, HANDLE_FLAG_INHERIT, 0)) goto error;

    // --- Configuración del proceso hijo ---
    siStartInfo.cb = sizeof(STARTUPINFO);
    siStartInfo.hStdError = hOutputWrite;
    siStartInfo.hStdOutput = hOutputWrite;
    siStartInfo.hStdInput = hInputRead;
    siStartInfo.dwFlags |= STARTF_USESTDHANDLES;

    // --- Construcción de la línea de comando ---
    strncat(lineaComando, nombreArchivoEjecutable, sizeof(lineaComando) - 1);
    if (listaLineaComando) {
        for (int i = 0; listaLineaComando[i] && strlen(lineaComando) < sizeof(lineaComando) - 2; i++) {
            strcat(lineaComando, " ");
            strcat(lineaComando, listaLineaComando[i]);
        }
    }

    // --- Creación del proceso ---
    if (!CreateProcessA(
            NULL, lineaComando, NULL, NULL, TRUE, 0,
            NULL, NULL, &siStartInfo, &(*procesoPar)->processInfo)) {
        goto error;
    }

    // --- Cierre de handles innecesarios ---
    CloseHandle(hInputRead);
    CloseHandle(hOutputWrite);

    (*procesoPar)->hInputWrite = hInputWrite;
    (*procesoPar)->hOutputRead = hOutputRead;
    (*procesoPar)->activo = TRUE;

    // --- Lanzar hilo de escucha ---
    (*procesoPar)->hListenerThread = CreateThread(
        NULL, 0, threadEscucha, *procesoPar, 0, NULL);
    if (!(*procesoPar)->hListenerThread) goto error;

    return E_OK;

error:
    if (hInputRead) CloseHandle(hInputRead);
    if (hInputWrite) CloseHandle(hInputWrite);
    if (hOutputRead) CloseHandle(hOutputRead);
    if (hOutputWrite) CloseHandle(hOutputWrite);
    DeleteCriticalSection(&(*procesoPar)->criticalSection);
    free(*procesoPar);
    *procesoPar = NULL;
    return E_CREAR_PROCESO;
}

#else
// Implementación placeholder para Linux
Estado_t lanzarProcesoPar(const char*, const char**, ProcesoPar_t**) {
    return E_CREAR_PROCESO;
}
#endif

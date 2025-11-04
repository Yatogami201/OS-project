#include "../include/ProcesoPar.h"

// Función del hilo de escucha para Linux
void* threadEscucha(void* arg) {
    ProcesoPar_t* procesoPar = (ProcesoPar_t*)arg;
    char buffer[4096];
    ssize_t bytesLeidos;

    while (procesoPar->activo) {
        bytesLeidos = read(procesoPar->pipeFromChild[0], buffer, sizeof(buffer) - 1);

        if (bytesLeidos > 0) {
            buffer[bytesLeidos] = '\0';
            pthread_mutex_lock(&procesoPar->mutex);
            if (procesoPar->funcionEscucha != NULL) {
                procesoPar->funcionEscucha(buffer, bytesLeidos);
            }
            pthread_mutex_unlock(&procesoPar->mutex);
        } else if (bytesLeidos == 0) {
            // EOF - el proceso hijo cerró el pipe
            procesoPar->activo = 0;
            break;
        } else {
            // Error en la lectura
            if (errno != EAGAIN && errno != EINTR) {
                procesoPar->activo = 0;
                break;
            }
        }

        // Pequeña pausa para evitar uso excesivo de CPU
        usleep(10000); // 10ms
    }
    return NULL;
}

Estado_t lanzarProcesoPar(const char* nombreArchivoEjecutable,
                         const char** listaLineaComando,
                         ProcesoPar_t** procesoPar) {

    if (!nombreArchivoEjecutable || !procesoPar) {
        return E_PAR_INC;
    }

    *procesoPar = (ProcesoPar_t*)malloc(sizeof(ProcesoPar_t));
    if (!*procesoPar) {
        return E_MEMORIA;
    }

    // Inicializar estructura
    memset(*procesoPar, 0, sizeof(ProcesoPar_t));
    (*procesoPar)->activo = 1;
    (*procesoPar)->pid = -1;
    (*procesoPar)->pipeToChild[0] = -1;
    (*procesoPar)->pipeToChild[1] = -1;
    (*procesoPar)->pipeFromChild[0] = -1;
    (*procesoPar)->pipeFromChild[1] = -1;
    (*procesoPar)->funcionEscucha = NULL;

    // Inicializar mutex
    if (pthread_mutex_init(&(*procesoPar)->mutex, NULL) != 0) {
        free(*procesoPar);
        *procesoPar = NULL;
        return E_THREAD_FALLIDO;
    }

    // Crear pipes
    if (pipe((*procesoPar)->pipeToChild) == -1) {
        pthread_mutex_destroy(&(*procesoPar)->mutex);
        free(*procesoPar);
        *procesoPar = NULL;
        return E_CREAR_PIPE;
    }

    if (pipe((*procesoPar)->pipeFromChild) == -1) {
        close((*procesoPar)->pipeToChild[0]);
        close((*procesoPar)->pipeToChild[1]);
        pthread_mutex_destroy(&(*procesoPar)->mutex);
        free(*procesoPar);
        *procesoPar = NULL;
        return E_CREAR_PIPE;
    }

    // Crear proceso hijo
    pid_t pid = fork();
    if (pid == -1) {
        // Error en fork
        close((*procesoPar)->pipeToChild[0]);
        close((*procesoPar)->pipeToChild[1]);
        close((*procesoPar)->pipeFromChild[0]);
        close((*procesoPar)->pipeFromChild[1]);
        pthread_mutex_destroy(&(*procesoPar)->mutex);
        free(*procesoPar);
        *procesoPar = NULL;
        return E_CREAR_PROCESO;
    }

    if (pid == 0) {
        // === PROCESO HIJO ===

        // Cerrar los extremos de pipe que no usaremos en el hijo
        close((*procesoPar)->pipeToChild[1]);   // No escribimos al padre
        close((*procesoPar)->pipeFromChild[0]); // No leemos del padre

        // Redirigir stdin al pipe de entrada
        if (dup2((*procesoPar)->pipeToChild[0], STDIN_FILENO) == -1) {
            perror("dup2 stdin");
            exit(EXIT_FAILURE);
        }
        close((*procesoPar)->pipeToChild[0]);

        // Redirigir stdout y stderr al pipe de salida
        if (dup2((*procesoPar)->pipeFromChild[1], STDOUT_FILENO) == -1) {
            perror("dup2 stdout");
            exit(EXIT_FAILURE);
        }
        if (dup2((*procesoPar)->pipeFromChild[1], STDERR_FILENO) == -1) {
            perror("dup2 stderr");
            exit(EXIT_FAILURE);
        }
        close((*procesoPar)->pipeFromChild[1]);

        // Construir array de argumentos para execvp
        int argCount = 0;
        if (listaLineaComando) {
            while (listaLineaComando[argCount] != NULL) {
                argCount++;
            }
        }

        char** argv = (char**)malloc((argCount + 2) * sizeof(char*));
        if (!argv) {
            exit(EXIT_FAILURE);
        }

        argv[0] = (char*)nombreArchivoEjecutable;

        for (int i = 0; i < argCount; i++) {
            argv[i + 1] = (char*)listaLineaComando[i];
        }
        argv[argCount + 1] = NULL;

        // Ejecutar el programa
        execvp(nombreArchivoEjecutable, argv);

        // Si execvp falla
        perror("execvp");
        free(argv);
        exit(EXIT_FAILURE);
    } else {
        // === PROCESO PADRE ===
        (*procesoPar)->pid = pid;

        // Cerrar los extremos de pipe que no usaremos en el padre
        close((*procesoPar)->pipeToChild[0]);   // No leemos del hijo
        close((*procesoPar)->pipeFromChild[1]); // No escribimos al hijo

        // Crear hilo de escucha
        if (pthread_create(&(*procesoPar)->listenerThread, NULL,
                          threadEscucha, *procesoPar) != 0) {
            close((*procesoPar)->pipeToChild[1]);
            close((*procesoPar)->pipeFromChild[0]);
            pthread_mutex_destroy(&(*procesoPar)->mutex);
            free(*procesoPar);
            *procesoPar = NULL;
            return E_THREAD_FALLIDO;
        }

        return E_OK;
    }
}
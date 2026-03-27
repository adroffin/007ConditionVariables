#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_ON_BRIDGE 4
#define N 10

// Estado del puente
int on_bridge = 0;
int current_direction = -1; // -1 = vacío, 0 = derecha, 1 = izquierda

// Sincronización
pthread_mutex_t mutex;
pthread_cond_t cond;

// Métricas
double total_wait_time = 0;
int total_students = 0;

// Acceso al puente
void accessBridge(int direction, int id, time_t arrival_time) {
    pthread_mutex_lock(&mutex);

    printf("Inge %02d arrives wanting to go %s\n",
           id, direction ? "Left" : "Right");

    while (on_bridge == MAX_ON_BRIDGE ||
          (on_bridge > 0 && current_direction != direction)) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Calcular tiempo de espera
    time_t enter_time = time(NULL);
    double wait_time = difftime(enter_time, arrival_time);
    total_wait_time += wait_time;
    total_students++;

    // Puede entrar
    on_bridge++;
    current_direction = direction;

    printf("Inge %02d crosses to the %s (on bridge: %d, waited: %.2fs)\n",
           id, direction ? "Left" : "Right", on_bridge, wait_time);

    pthread_mutex_unlock(&mutex);
}

// Salida del puente
void exitBridge(int id) {
    pthread_mutex_lock(&mutex);

    on_bridge--;

    printf("Inge %02d exits bridge (on bridge: %d)\n",
           id, on_bridge);

    if (on_bridge == 0) {
        current_direction = -1; // puente libre
    }

    pthread_cond_broadcast(&cond);

    pthread_mutex_unlock(&mutex);
}

// Comportamiento estudiante
void* student(void* arg) {
    int id = *(int*)arg;
    free(arg);

    // Tiempo aleatorio antes de llegar
    sleep(rand() % 5);

    int direction = rand() % 2;

    time_t arrival_time = time(NULL);

    accessBridge(direction, id, arrival_time);

    // Tiempo cruzando
    sleep(1 + rand() % 3);

    exitBridge(id);

    return NULL;
}


int main() {
    pthread_t threads[N];

    srand(time(NULL));

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    for (int i = 0; i < N; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;

        pthread_create(&threads[i], NULL, student, id);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    // Promedio de espera
    printf("\nAverage waiting time: %.2f seconds\n",
           total_wait_time / total_students);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}
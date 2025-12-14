#define _REENTRANT
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

// Fungsi yang akan dijalankan oleh setiap thread
void* ThreadRoutine(void *arg)
{
    int number = *(int *)arg; // ambil nilai argumen (1,2,3,4)

    while (1) { // loop selamanya
        printf("pid %d : thread %d running\n", getpid(), number);
        sleep(number); // delay sesuai nomor thread
    }

    return NULL; // sebenarnya tidak pernah tercapai
}

int main(void)
{
    pthread_t tid[4]; // menyimpan ID 4 thread
    int args[4];      // menyimpan nilai argumen untuk tiap thread

    // buat 4 thread
    for (int t = 0; t < 4; t++) {
        args[t] = t + 1; // isi 1, 2, 3, 4
        if (pthread_create(&tid[t], NULL, ThreadRoutine, &args[t]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // parent loop selamanya
    while (1) {
        printf("pid %d : parent running\n", getpid());
        sleep(10);
    }

    return 0;
}


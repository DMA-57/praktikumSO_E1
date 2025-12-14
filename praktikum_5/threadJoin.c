#define _REENTRANT
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

// Fungsi yang dijalankan oleh thread
void* ThreadRoutine(void *arg)
{
    int number = *(int *)arg;  // ambil nilai argumen

    printf("thread %d running\n", number);
    sleep(number); // sleep sesuai nilai number
    printf("thread %d finish, joining...\n", number);

    return NULL;
}

int main(void)
{
    pthread_t tid[4]; // menyimpan ID 4 thread
    int args[4];      // menyimpan argumen untuk tiap thread

    // buat 4 thread, dengan argumen 1,2,3,4
    for (int t = 0; t < 4; t++) {
        args[t] = t + 1; // isi nilai 1..4

        if (pthread_create(&tid[t], NULL, ThreadRoutine, &args[t]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // join semua thread
    for (int t = 0; t < 4; t++) {
        pthread_join(tid[t], NULL);
    }

    printf("All kids joined, parent running\n");

    return 0; // atau exit(EXIT_SUCCESS);
}


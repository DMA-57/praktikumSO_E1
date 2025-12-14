#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // fork, execvp, getpid, getppid
#include <sys/types.h>  // pid_t
#include <sys/wait.h>   // wait, makro WIFEXITED, dll

int main(void) {
    pid_t pid;
    int status;

    printf("=== DEMO MANAJEMEN PROSES & PEMBUATAN PROSES (fork + exec) ===\n\n");

    printf("[Parent] PID saya           : %d\n", getpid());
    printf("[Parent] Akan memanggil fork() untuk membuat child...\n\n");

    pid = fork();   // membuat proses baru

    if (pid < 0) { // fork gagal
        perror("fork gagal"); // menampilkan pesan error
        exit(EXIT_FAILURE); // exit
    }

    if (pid == 0) { // jika proses child
        // ==========================
        // BAGIAN CHILD PROCESS
        // ==========================
        printf("[Child ] Saya adalah child.\n");
        printf("[Child ] PID  = %d\n", getpid());
        printf("[Child ] PPID = %d (PID parent saya)\n\n", getppid());

        printf("[Child ] Sekarang saya akan menjalankan perintah 'ps'\n");
        printf("[Child ] menggunakan execvp() untuk melihat daftar proses.\n\n");

        // Argumen untuk ps:
        // ps -o pid,ppid,stat,cmd

            // Judul demo
            printf("=== DEMO MANAJEMEN PROSES & PEMBUATAN PROSES (fork + exec) ===\n\n");

            // Tampilkan PID proses parent sebelum membuat child
            printf("[Parent] PID saya           : %d\n", getpid());
            printf("[Parent] Akan memanggil fork() untuk membuat child...\n\n");

            // Panggil fork() untuk membuat proses baru (child)
            pid = fork();

            // Jika fork gagal, pid < 0
            if (pid < 0) {
                perror("fork gagal");
                exit(EXIT_FAILURE);
            }

            // Jika pid == 0, berarti ini adalah proses child
            if (pid == 0) {
                // ==========================
                // BAGIAN CHILD PROCESS
                // ==========================
                // Cetak informasi dasar tentang child
                printf("[Child ] Saya adalah child.\n");
                printf("[Child ] PID  = %d\n", getpid());
                // getppid() mengembalikan PID parent dari proses ini
                printf("[Child ] PPID = %d (PID parent saya)\n\n", getppid());

                // Jelaskan apa yang akan dilakukan child: menjalankan program eksternal 'ps'
                printf("[Child ] Sekarang saya akan menjalankan perintah 'ps'\n");
                printf("[Child ] menggunakan execvp() untuk melihat daftar proses.\n\n");

                // Argumen untuk ps: kita minta kolom pid, ppid, stat, dan cmd
                // Format: ps -o pid,ppid,stat,cmd
                char *args[] = {
                    "ps",
                    "-o",
                    "pid,ppid,stat,cmd",
                    NULL
                };

                // Panggil execvp untuk menggantikan image proses child dengan program 'ps'
                // Jika execvp berhasil, kode setelah ini tidak akan dieksekusi
                execvp("ps", args);

                // Jika execvp gagal, laporkan error dan keluar
                perror("[Child ] execvp gagal");
                exit(EXIT_FAILURE);
            } else {
                // ==========================
                // BAGIAN PARENT PROCESS
                // ==========================
                // Kita berada di parent; tampilkan informasi singkat
                printf("[Parent] Saya tetap di parent.\n");
                printf("[Parent] PID saya   : %d\n", getpid()); // menampilkan PID parent
                printf("[Parent] PID child  : %d\n\n", pid); // menampilkan PID child yang baru dibuat

                // Parent menunggu child selesai dengan wait()
                printf("[Parent] Menunggu child selesai dengan wait()...\n\n");

                pid_t finished = wait(&status);
                if (finished == -1) { 
                    // Jika wait gagal, tampilkan pesan dan keluar
                    perror("[Parent] wait gagal");
                    exit(EXIT_FAILURE);
                }

                // Child yang selesai: tampilkan PID-nya
                printf("[Parent] Child dengan PID %d sudah selesai.\n", finished);

                // Periksa bagaimana child berakhir menggunakan makro dari sys/wait.h
                if (WIFEXITED(status)) {
                    // Child keluar normal: tampilkan kode exit
                    printf("[Parent] Child exit secara normal dengan kode: %d\n",
                           WEXITSTATUS(status));
                } else if (WIFSIGNALED(status)) {
                    // Child dihentikan oleh sinyal: tampilkan nomor sinyal
                    printf("[Parent] Child dihentikan oleh sinyal: %d\n",
                           WTERMSIG(status));
                } else {
                    // Kasus lain (mis. dihentikan tapi tidak oleh sinyal yang terdeteksi di sini)
                    printf("[Parent] Child berakhir dengan cara yang tidak biasa.\n");
                }

                // Demo selesai: parent akan terminasi
                printf("\n[Parent] Demo selesai. Parent akan terminasi.\n");
            }

            return 0;
    }
}
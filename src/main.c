#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include "shared.h"

#define MAX_LEN 100

int read_line(int fd, char *buffer, size_t max_len) {
    int i = 0;
    char ch;
    while (i < max_len - 1) {
        if (read(fd, &ch, 1) <= 0) break;
        if (ch == '\n') break;
        buffer[i++] = ch;
    }
    buffer[i] = '\0';
    return i;
}

void write_str(int fd, const char *str) {
    write(fd, str, strlen(str));
}

int main() {
    char fileName1[MAX_LEN];
    char string[MAX_LEN];

    write_str(1, "Enter file name: ");
    read_line(0, fileName1, MAX_LEN);

    write_str(1, "Enter string: ");
    read_line(0, string, MAX_LEN);


    const char *shm_name = "/string_processor_shm";
    int shm_fd = shm_open(shm_name, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        return 1;
    }
    

    if (ftruncate(shm_fd, SHM_SIZE) == -1) {
        return 1;
    }
    

    struct SharedData *shm = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shm == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }
    close(shm_fd);
    
    shm->target = 0;
    shm->len = 0;

    pid_t child1 = fork();
    if (child1 == 0) {

        char child_num[2] = "1";
        char shm_name_arg[100];
        snprintf(shm_name_arg, sizeof(shm_name_arg), "%s", shm_name);
        
        execl("./child1", "./child1", shm_name_arg, fileName1, child_num, NULL);
        perror("execl child1");
        exit(1);
    }

    pid_t child2 = fork();
    if (child2 == 0) {

        char child_num[2] = "2";
        char shm_name_arg[100];
        snprintf(shm_name_arg, sizeof(shm_name_arg), "%s", shm_name);
        
        execl("./child2", "./child2", shm_name_arg, fileName1, child_num, NULL);
        perror("execl child2");
        exit(1);
    }

    
    shm->len = strlen(string);
    
    strncpy(shm->data, string, DATA_SIZE - 1);
    shm->data[DATA_SIZE - 1] = '\0';
    
    if (strlen(string) < 10) {
        shm->target = 1;
    } else {
        shm->target = 2;
    }

    
    waitpid(child1, NULL, 0);
    waitpid(child2, NULL, 0);
    
    munmap(shm, SHM_SIZE);
    shm_unlink(shm_name);

    write_str(1, "end.\n");
    return 0;
}
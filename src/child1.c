#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdatomic.h>
#include "shared.h"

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

static int is_vowel(char c) {
    const char *v = "aeiouyAEIOUY";
    return strchr(v, c) != NULL;
}

int main(int argc, char **argv) {
    if (argc < 4) {
        return 1;
    }

    const char *shm_name = argv[1];
    const char *out_path = argv[2];
    int child_num = atoi(argv[3]);

    int fd = shm_open(shm_name, O_RDWR, 0666);
    if (fd < 0) { 
        return 1; 
    }

    struct SharedData *sh = mmap(NULL, SHM_SIZE,
        PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (sh == MAP_FAILED) { 
        close(fd);
        return 1; 
    }
    close(fd);

    int out_fd = open(out_path, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (out_fd < 0) {
        munmap(sh, SHM_SIZE);
        return 1;
    }

    if (sh->target == child_num) {
        char buf[DATA_SIZE];
        uint32_t len = sh->len;
        
        memcpy(buf, sh->data, len);
        buf[len] = '\0';

        char outbuf[DATA_SIZE];
        int j = 0;
        for (int i = 0; i < len; i++) {
            if (!is_vowel(buf[i])) {
                outbuf[j++] = buf[i];
            }
        }
        outbuf[j] = '\0';

        write_str(1, "child");

        char num_str[20];
        snprintf(num_str, sizeof(num_str), "%d", child_num);
        write_str(1, num_str);
        write_str(1, " -> ");
        write_str(1, outbuf);
        write_str(1, "\n");

        write_str(out_fd, outbuf);
        write_str(out_fd, "\n");
    }

    close(out_fd);
    munmap(sh, SHM_SIZE);
    
    return 0;
}
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        return 1;
    }

    int source_fd = open(argv[1], O_RDONLY);

    if (source_fd == -1) {
        perror("Error opening source file");
        return 1;
    }

    int dest_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);

    if(dest_fd == -1) {
        perror("Error opening/creating destination file");
        close(source_fd);
        return 1;
    }

    char buffer[4096] = {0};

    ssize_t bytes_read;
    ssize_t bytes_written;

    while((bytes_read = read(source_fd, buffer, sizeof(buffer))) != 0) {
        if(bytes_read == -1) {
            if(errno == EINTR) {
                continue;
            }
            perror ("Error reading from source file");
            close(source_fd);
            close(dest_fd);
            return 1;
        }
        bytes_written = write(dest_fd, buffer, bytes_read);
        if(bytes_written == -1) {
            if(errno == EINTR) {
                continue;
            }
            perror("Error writing to destination file");
            close(source_fd);
            close(dest_fd);
            return 1;
        }
    }

    close(source_fd);
    close(dest_fd);
    printf("File %s copied to %s successfully.\n", argv[1], argv[2]);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 4096

int main() {
        char src_path[256], dest_path[256];
        int fd_src, fd_dest;
        ssize_t bytesr, bytesw;
        char buffer[BUFFER_SIZE];
        size_t total_bytes = 0;

        printf("Enter source path: ");
        scanf("%255s", src_path);
        printf("Enter destination path: ");
        scanf("%255s", dest_path);

        fd_src = open(src_path, O_RDONLY);
        if(fd_src<0){
                perror("Error openning source file");
                return 1;
        }
        fd_dest = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if(fd_dest<0){
                perror("Error openning source file");
                return 1;
        }

        while((bytesr = read(fd_src, buffer, BUFFER_SIZE)) > 0){
                bytesw = write(fd_dest, buffer, bytesr);
                if(bytesw < 0){
                        perror("Error in writing");
                        close(fd_src);
                        close(fd_dest);
                        return 1;
                }
                if(bytesw != bytesr){
                        perror("Error in incomplete writing");
                        return 1;
                }
                total_bytes += bytesw;
        }

        if(bytesr < 0){
                perror("Error reading");
                close(fd_src);
                close(fd_dest);
                return 1;
        }
        printf("Total bytes %zu\n", total_bytes);
        close(fd_src);
        close(fd_dest);

        return 0;
}

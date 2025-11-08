#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>

#define BUFFER_SIZE 1024

int main() {
        const char *file = "log.txt";
        int fd;
        ssize_t bytesr;
        char buffer[BUFFER_SIZE];
	char buffer_log[BUFFER_SIZE+50];
        off_t offset;
	pid_t pid;
	size_t size;

        fd = open(file, O_WRONLY|O_CREAT|O_APPEND, 0644);
        if(fd<0){
                perror("Error creating the file");
                return 1;
        }
	pid = getpid();
	
	bytesr = read(STDIN_FILENO, buffer, BUFFER_SIZE -1);
        if(bytesr<0){
                perror("Error reading file");
                close(fd);
                return 1;
        }
        if(bytesr==0){
                close(fd);
                return 0;
        }
        buffer[bytesr] = '\0';
	size = strlen(buffer);

	if(size > 0 && buffer[size-1]== '\n'){
		buffer[size-1] = '\0';
	}

	snprintf(buffer_log, sizeof(buffer_log), "%d %s\n", pid, buffer);
        if(write(fd, buffer_log, strlen(buffer_log)) < 0){
                perror("Error writing into log.txt");
                close(fd);
                return 1;
        }

        offset = lseek(fd, 0, SEEK_CUR);
        if(offset<0){
                perror("Error with file offset");
                close(fd);
                return 1;
        }
        printf("File offset: %ld\n", (long) offset);
        close(fd);
        return 0;
}
/*
*If file is opened with O_APPEND flag, then the file offset moves to the end of the file before write operations.
*After each write it will be updated again, so when we got current position with lseek and SEEK_CUR flag,
*it was the end of the file after the O_APPEND happened, and after each append the file continues to grow.
*/

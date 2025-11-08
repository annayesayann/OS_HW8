#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 100

int main() {
        const char *file = "data.txt";
	const char *text = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        int fd;
        ssize_t bytesr;
        char buffer[BUFFER_SIZE];
        off_t size;

	fd = open(file, O_WRONLY|O_CREAT|O_TRUNC, 0644);
	if(fd<0){
		perror("Error creating the file");
		return 1;
	}
	
	if(write(fd, text, strlen(text)) < 0){
		perror("Error writing text");
		close(fd);
		return 1;
	}

	close(fd);
	fd = open(file, O_RDWR);
        if(fd<0){
                perror("Error opening the file");
                return 1;
        }

	size = lseek(fd, 0, SEEK_END);
	if(size<0){
		perror("Error with SEEK_END");
		close(fd);
		return 1;
	}
	printf("File size: %ld\n", (long) size);

	if(ftruncate(fd, 10)<0){
		perror("Error truncating");
                close(fd);
                return 1;
	}
        size = lseek(fd, 0, SEEK_END);
        if(size<0){
                perror("Error with SEEK_END after truncate");
                close(fd);
                return 1;
        }
        printf("File size after truncate: %ld\n", (long) size);

	if(lseek(fd, 0, SEEK_SET) <0){
		perror("Error rewinding");
		close(fd);
		return 1;
	}
	bytesr = read(fd, buffer, sizeof(buffer)-1);
        if(bytesr<0){
                perror("Error reading file");
                close(fd);
                return 1;
        }
	buffer[bytesr] = '\0';
	printf("Remaining: %s\n", buffer);
	close(fd);
	return 0;
}

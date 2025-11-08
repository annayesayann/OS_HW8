#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main() {
	char file[256];
        int fd;
        ssize_t bytesr;
        char byte;
        off_t size, pointer;

	printf("Enter path: ");
	scanf("%255s", file);

        fd = open(file, O_RDONLY);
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
	if(size == 0){
		printf("\n");
		close(fd);
		return 0;
	}

	pointer = size - 1;

	while(pointer>=0){       
        if(lseek(fd, pointer, SEEK_SET) <0){
                perror("Error seeking");
                close(fd);
                return 1;
        }
        bytesr = read(fd, &byte, 1);
        if(bytesr<0){
                perror("Error reading byte");
                close(fd);
                return 1;
        }		
	if(bytesr == 0){
		fprintf(stderr, "Error EOF");
		close(fd);
		return 1;
	}
	if(write(STDOUT_FILENO, &byte, 1)<0){
		perror("Error in stdout writing");
		close(fd);
		return 1;
	}
	pointer--;
	}
        
        printf("\n");
        close(fd);
        return 0;
}

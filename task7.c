#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 4096

int main() {
        char file1[256], file2[256];
        int fd1, fd2;
        char buffer1[BUFFER_SIZE], buffer2[BUFFER_SIZE];
        ssize_t bytesr1, bytesr2, min;
        size_t index = 0;

        printf("Enter first path: ");
        scanf("%255s", file1);

        printf("Enter second path: ");
        scanf("%255s", file2);

        fd1 = open(file1, O_RDONLY);
        if(fd1<0){
                perror("Error opening the file1");
                return 1;
        }
        fd2 = open(file2, O_RDONLY);
        if(fd2<0){
                perror("Error opening the file2");
                return 1;
        }

        while(1){
                bytesr1 = read(fd1, buffer1, BUFFER_SIZE);
                bytesr2 = read(fd2, buffer2, BUFFER_SIZE);

                if(bytesr1<0){
                        perror("Error reading file1");
                        close(fd1);
                        close(fd2);
                        return 1;
                }
                if(bytesr2<0){
                        perror("Error reading file2");
                        close(fd1);
                        close(fd2);
                        return 1;
                }

                if((bytesr1 == 0 && bytesr2>0) || (bytesr2 == 0 && bytesr1>0)){
                        printf("Files differ at byte %zu\n", index);
                        close(fd1);
		}
		if(bytesr1 == 0 && bytesr2 == 0){
			break;
		}
		min = (bytesr1 < bytesr2) ? bytesr1 : bytesr2;
                for(int i = 0; i < min; i++){
                	if(buffer1[i] != buffer2[i]){
                		printf("Files differ at byte %zu\n", index + i);
                		close(fd1);
                		close(fd2);
                		return 1;
            		}
        	}
                if(bytesr1 != bytesr2){
                        printf("Files differ at byte %zu\n", index+min);
                        close(fd1);
                        close(fd2);
                        return 1;
                }
		index += bytesr1;

	}
	printf("Files are identical\n");
	close(fd1);
	close(fd2);
	return 0;	
}


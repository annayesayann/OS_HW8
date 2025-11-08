#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 4096

int main() {
        const char *file = "numbers.txt";
        int fd;
        ssize_t bytesr;
        char buffer[BUFFER_SIZE];
        char buffer_remainder[BUFFER_SIZE];
	off_t line4;

        fd = open(file, O_WRONLY|O_CREAT|O_TRUNC, 0644);
        if(fd<0){
                perror("Error creating the file");
                return 1;
        }
	for(int i = 1; i<=10; i++){
		char line[20];
		snprintf(line, sizeof(line), "%d\n", i);
		if(write(fd, line, strlen(line)) < 0){
                	perror("Error writing the numbers");
                	close(fd);
         	        return 1;
        	}
	}

        close(fd);
        fd = open(file, O_RDWR);
        if(fd<0){
                perror("Error opening the file");
                return 1;
        }
	int count_n = 0; 
	int curr_pos = 0;

	while(count_n <=2){
		bytesr = read(fd, buffer, 1);
	        if(bytesr<0){
                	perror("Error reading file");
                	close(fd);
                	return 1;
        	}
		if(bytesr==0){
			break;
		}
		curr_pos++;
		if(buffer[0] == '\n'){
			count_n++;
		}
	}
	line4 = curr_pos;
	printf("Line 4 offset: %ld\n", (long)line4);        
	off_t remainder_start = line4;

	while(1){
		bytesr = read(fd, buffer, 1);
		if(bytesr < 0){
			perror("Error reading file");
			close(fd);
			return 1;
		}
                if(bytesr==0 || buffer[0]=='\n'){
                        break;
                }
		remainder_start++;
	}	        
        if(bytesr>0 && buffer[0]=='\n'){
                remainder_start++;
        }

	size_t remainder_size = 0;
        while(1){
                bytesr = read(fd, buffer, 1);
                if(bytesr < 0){
                        perror("Error reading file");
                        close(fd);
                        return 1;
                }
                if(bytesr==0){
                        break;
                }
		if(remainder_size < BUFFER_SIZE-1){
			buffer_remainder[remainder_size++] = buffer[0];
		}
                
        }
	buffer_remainder[remainder_size]='\0';

	if(lseek(fd, line4, SEEK_SET) <0){
                perror("Error with SEEK_SET at line 4");
                close(fd);
                return 1;
        }
    	const char *new_line = "100\n";
        if(write(fd, new_line, strlen(new_line)) < 0){
                perror("Error writing 100");
                close(fd);
                return 1;
        }
        if(remainder_size > 0){
        	if(write(fd, buffer_remainder, remainder_size) < 0){
            		perror("Error writing remainder");
            		close(fd);
        		return 1;
        	}
	}
        off_t new_end = lseek(fd, 0, SEEK_CUR);

	if(new_end<0){
		perror("Error with current pos");
                close(fd);
                return 1;
	}

        if(ftruncate(fd, new_end)<0){
                perror("Error truncating");
                close(fd);
                return 1;
        }
	close(fd);
        fd = open(file, O_RDONLY);
        if(fd<0){
                perror("Error opening the file");
                return 1;
        }
        while((bytesr = read(fd, buffer, BUFFER_SIZE)) > 0){
        	if(write(STDOUT_FILENO, buffer, bytesr) < 0){
            		perror("Error writing to stdout");
            		close(fd);
            		return 1;
        	}
    	}
        close(fd);
        return 0;
}

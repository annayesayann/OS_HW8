#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define MIB (1024*1024)

int main() {
        const char *file = "sparse.bin";
        const char *text1 = "START";
	const char *text2 = "END";
        int fd;
        off_t size;

        fd = open(file, O_WRONLY|O_CREAT|O_TRUNC, 0644);
        if(fd<0){
                perror("Error creating the file");
                return 1;
        }

        if(write(fd, text1, strlen(text1)) < 0){
                perror("Error writing text1");
                close(fd);
                return 1;
        }

       	if(lseek(fd, MIB, SEEK_CUR) <0){
                perror("Error with SEEK_CUR");
                close(fd);
                return 1;
        }
        if(write(fd, text2, strlen(text2)) < 0){
                perror("Error writing text2");
                close(fd);
                return 1;
        }

	close(fd);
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
        printf("File size: %ld\n", (long) size);
        close(fd);
        return 0;
}
/* By running du -h sparse.bin we can see that the actual disk space used is around 8KB.
* This is because the hole of 1024*1024 is filled with just logical zeros and does not take any physical space and this is what we call sparse files.
*
*/

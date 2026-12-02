#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>


int main(int argc, char *argv[]){
    
    if( argc != 2) {
        fprintf(stderr, "usage: %s <pathname>\n", argv[0]);
        return 1;
    }
    struct stat info; //allocates memory for the metada structure
    if (stat(argv[1], &info) == -1){  //stat() : populate the structure with the requested metadata
        perror("stat failed");
        return 1;
    }
    printf("File size : %lld bytes\n" 
            "Blocksize : %lld bytes\n"
            "Numbers of Blocks: %lu\n"
            "Numbers of hard Links: %lu\n"
            "Inode number: %lu\n"
            "Owwner's User ID: %u\n"
            "Owner's Group ID: %u\n", 
            (long long) info.st_size, 
            (long long) info.st_blksize, 
            (unsigned long) info.st_blocks, 
            (unsigned long) info.st_nlink,
            (unsigned long) info.st_ino,
            (unsigned int) info.st_uid,
            (unsigned int) info.st_gid);

    return 0;

}
 

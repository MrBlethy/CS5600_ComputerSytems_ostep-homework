#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

int main(int argc, char* argv[]){
    
    char *path = ("."); // current directory declared 
    int arg_bool = 0; // argument boolean
    
    //input validation for 2 arguments  
    if (argc == 2){
        if (strcmp(argv[1], "-l") == 0){
            arg_bool= 1;
        } else {
            path = argv[1]; // the current directory is the path 
            }
    }  else if (argc == 3  && strcmp(argv[1], "-l") == 0) {
            arg_bool = 1;
            path = argv[2];
            
    } else if (argc != 1){
            fprintf(stderr, "usage: Missing directory %s\n", argv[0]);
            return 1;
    }    
    //open the directory stream 
    
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("opendir failed");
        return EXIT_FAILURE; 
    }


//calling the structure to print the content of the directory 
    struct dirent *d;
    while ((d = readdir(dir)) != NULL) {
        if (arg_bool) {
        printf("%lu %s\n", (unsigned long ) d->d_ino, d->d_name);
        }
        else {
            printf("%s\n", d->d_name);
        } 
    }
    
    closedir(dir);
    return 0; 
    
}

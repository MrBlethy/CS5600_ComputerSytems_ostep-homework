
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>

void search(const char *path, char type) {

    struct stat info;

    // Retrieve metadata without following symbolic links
    if (lstat(path, &info) == -1) {
        perror(path);
        return;
    }

    // Print according to the selected filter
    if (type == 'a' ||
        (type == 'f' && S_ISREG(info.st_mode)) ||
        (type == 'd' && S_ISDIR(info.st_mode))) {

        printf("%s\n", path);
    }

    // Stop recursion if the entry is not a directory
    if (!S_ISDIR(info.st_mode)) {
        return;
    }

    // Open directory
    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror(path);
        return;
    }

    struct dirent *d;

    // Iterate through directory entries
    while ((d = readdir(dir)) != NULL) {

        // Skip current and parent directory
        if (strcmp(d->d_name, ".") == 0 ||
            strcmp(d->d_name, "..") == 0) {
            continue;
        }

        // Construct the complete pathname
        char fullpath[4096];

        int length = snprintf(fullpath, sizeof(fullpath),
                              "%s/%s", path, d->d_name);

        // Prevent pathname truncation
        if (length < 0 || length >= sizeof(fullpath)) {
            fprintf(stderr, "Path too long\n");
            continue;
        }

        // Recursively explore the entry
        search(fullpath, type);
    }

    // Release directory resources
    closedir(dir);
}

int main(int argc, char *argv[]) {

    // Default configuration
    const char *path = ".";
    char type = 'a';

    // Parse command-line arguments
    if (argc == 2) {

        path = argv[1];

    } else if (argc == 4 &&
               strcmp(argv[2], "-type") == 0 &&
               (strcmp(argv[3], "f") == 0 ||
                strcmp(argv[3], "d") == 0)) {

        path = argv[1];
        type = argv[3][0];

    } else if (argc != 1) {

        fprintf(stderr,
                "Usage: %s [directory] [-type f|d]\n",
                argv[0]);

        return 1;
    }

    // Start recursive search
    search(path, type);

    return 0;
}


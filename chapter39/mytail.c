#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {

    // 1. Validate command-line arguments
    if (argc != 3 || argv[1][0] != '-') {
        fprintf(stderr, "Usage: %s -n file\n", argv[0]);
        return 1;
    }

    // Extract the requested number of lines, skipping '-'
    int readline = atoi(argv[1] + 1);

    if (readline <= 0)
        return 1;

    // 2. Open the file in read-only mode
    int fd = open(argv[2], O_RDONLY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    // 3. Move the file offset to the end of the file
    off_t position = lseek(fd, 0, SEEK_END);

    // Preserve the original end-of-file position
    off_t end = position; //EOF

    // Allocate a buffer to temporarily store file data
    char buffer[4096];

    // Keep track of the number of newlines encountered
    int count = 0;

    // 4. Read blocks backward until enough lines are found
    // or the beginning of the file is reached
    while (position > 0 && count < readline) {

        // Determine how many bytes to read
        // Prevent moving before the beginning of the file
        int size = position > 4096 ? 4096 : position;

        // Calculate the starting offset of the block
        position -= size;

        // Move the file offset to the beginning of the block
        lseek(fd, position, SEEK_SET);

        // Read the block into the buffer
        if (read(fd, buffer, size) != size) {
            close(fd);
            return 1;
        }

        // 5. Traverse the buffer backward
        for (int i = size - 1; i >= 0; i--) {

            // Detect newline characters
            // Ignore the final newline at EOF
            if (buffer[i] == '\n' && position + i != end - 1) {

                // Increment the count and check if we have
                // reached the requested number of lines
                if (++count == readline) {

                    // Calculate the exact starting byte offset
                    // of the requested lines
                    position += i + 1;

                    // Stop scanning backward
                    break;
                }
            }
        }
    }

    // 6. Reposition the offset to the identified line boundary
    lseek(fd, position, SEEK_SET);

    // 7. Read and print the remaining content forward
    ssize_t n;

    while ((n = read(fd, buffer, sizeof(buffer))) > 0)
        fwrite(buffer, 1, n, stdout);

    // 8. Release the file descriptor
    close(fd);

    return 0;
}

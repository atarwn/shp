#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define CUSTOM_SHELL "/bin/bash"

void run_and_print(const char *code) {
    char tmp[] = "/tmp/shpXXXXXX";
    int fd = mkstemp(tmp);
    if (fd == -1) return;

    write(fd, code, strlen(code));
    close(fd);

    char cmd[256];
    snprintf(cmd, sizeof(cmd), "%s %s", CUSTOM_SHELL, tmp);

    FILE *p = popen(cmd, "r");
    if (p) {
        char buf[1024];
        while (fgets(buf, sizeof(buf), p)) fputs(buf, stdout);
        pclose(p);
    }

    unlink(tmp);
}

char *read_file_to_buffer(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long length = ftell(f);
    rewind(f);
    char *buffer = malloc(length + 1);
    if (buffer) {
        fread(buffer, 1, length, f);
        buffer[length] = '\0';
    }
    fclose(f);
    return buffer;
}

int main() {
    const char *path = getenv("PATH_TRANSLATED");
    if (!path) {
        printf("Content-Type: text/plain\r\n\r\nNo PATH_TRANSLATED");
        return 1;
    }

    char *content = read_file_to_buffer(path);
    if (!content) {
        printf("Status: 404 Not Found\r\n\r\nFile not found.");
        return 1;
    }

    printf("Content-Type: text/html\r\n\r\n");

    char *ptr = content;
    while (*ptr) {
        char *start = strstr(ptr, "<?sh");
        if (!start) {
            fputs(ptr, stdout);
            break;
        }
        fwrite(ptr, 1, start - ptr, stdout);
        char *end = strstr(start, "?>");
        if (!end) {
            fputs(start, stdout);
            break;
        }
        *end = '\0';
        run_and_print(start + 4);
        ptr = end + 2;
    }

    free(content);
    return 0;
}
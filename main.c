#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUF 1024

static inline void strupper(char* restrict buffer, const size_t len) {
    for (size_t i = 0; i < len; ++i) {
        buffer[i] = (char) toupper(buffer[i]);
    }
}
int main(void) {
    static char buffer[BUF];
    static size_t len = 0;
    static FILE* fp = NULL;

    while (1) {
        fgets(buffer, BUF, stdin);
        len = strlen(buffer);
        strupper(buffer, len);
        
        fp = popen("wl-copy", "w");
        if (!fp) {
            fprintf(stderr, "copy failed\n");
            continue;
        }
        else {
            fprintf(fp, "%s", buffer);
            pclose(fp);
        }
    }
}

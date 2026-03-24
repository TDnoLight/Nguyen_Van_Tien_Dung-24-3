#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"
#define PORT 8888

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Kết nối thất bại");
        return 1;
    }

    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    int path_len = strlen(cwd);
    send(sock, &path_len, sizeof(int), 0);
    send(sock, cwd, path_len, 0);
    DIR *d = opendir(".");
    struct dirent *dir;
    struct stat st;
    int file_count = 0;
    while ((dir = readdir(d)) != NULL) {
        if (dir->d_type == DT_REG) file_count++;
    }
    rewinddir(d);
    send(sock, &file_count, sizeof(int), 0);
    while ((dir = readdir(d)) != NULL) {
        if (dir->d_type == DT_REG) {
            stat(dir->d_name, &st);
            long long f_size = (long long)st.st_size;
            int f_name_len = strlen(dir->d_name);

            send(sock, &f_size, sizeof(long long), 0);
            send(sock, &f_name_len, sizeof(int), 0);
            send(sock, dir->d_name, f_name_len, 0);
        }
    }

    closedir(d);
    close(sock);
    printf("Đã gửi dữ liệu.\n");
    return 0;
}
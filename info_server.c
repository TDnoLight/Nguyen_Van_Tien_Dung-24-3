#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, 3);

    printf("Server đang đợi kết nối tại cổng %d...\n", PORT);
    int client_sock = accept(server_fd, NULL, NULL);
    int path_len;
    recv(client_sock, &path_len, sizeof(int), 0);
    char *cwd = malloc(path_len + 1);
    recv(client_sock, cwd, path_len, 0);
    cwd[path_len] = '\0';
    printf("Thư mục khách: %s\n", cwd);
    int file_count;
    recv(client_sock, &file_count, sizeof(int), 0);
    for (int i = 0; i < file_count; i++) {
        long long f_size;
        int f_name_len;
        
        recv(client_sock, &f_size, sizeof(long long), 0);
        recv(client_sock, &f_name_len, sizeof(int), 0);
        
        char *f_name = malloc(f_name_len + 1);
        recv(client_sock, f_name, f_name_len, 0);
        f_name[f_name_len] = '\0';

        printf("%s - %lld bytes\n", f_name, f_size);
        free(f_name);
    }

    free(cwd);
    close(client_sock);
    close(server_fd);
    return 0;
}
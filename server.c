#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define TARGET "0123456789"
#define TARGET_LEN 10

int count_occurrences(const char *str, const char *target) {
    int count = 0;
    const char *tmp = str;
    while ((tmp = strstr(tmp, target))) {
        count++;
        tmp += 1; 
    }
    return count;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char carry_over[TARGET_LEN] = {0}; 
    long total_count = 0;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);

    printf("Server dang doi ket noi tai port %d...\n", PORT);
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);

    while (1) {
        int valread = read(new_socket, buffer, BUFFER_SIZE - 1);
        if (valread <= 0) break;
        buffer[valread] = '\0';

        char *process_buf = malloc(strlen(carry_over) + valread + 1);
        strcpy(process_buf, carry_over);
        strcat(process_buf, buffer);

        total_count += count_occurrences(process_buf, TARGET);
        printf("Tong so lan xuat hien hien tai: %ld\n", total_count);

        int total_len = strlen(process_buf);
        if (total_len >= TARGET_LEN) {
            strncpy(carry_over, process_buf + total_len - (TARGET_LEN - 1), TARGET_LEN - 1);
            carry_over[TARGET_LEN - 1] = '\0';
        } else {
            strcpy(carry_over, process_buf);
        }

        free(process_buf);
        memset(buffer, 0, BUFFER_SIZE);
    }

    close(new_socket);
    close(server_fd);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/upper_socket3"

int main(int argc, char *argv[])
{
    int client_fd;
    struct sockaddr_un addr;
    const char *text = (argc > 1) ? argv[1] : "Hello from a client!";
    client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (client_fd == -1) 
    { 
        perror("socket"); 
        exit(1); 
    }
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);
    if (connect(client_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect"); 
        close(client_fd); 
        exit(1);
    }
    printf("[КЛИЕНТ pid=%d] Подключён. Отправляю: \"%s\"\n", getpid(), text);
    fflush(stdout);
    write(client_fd, text, strlen(text));
    write(client_fd, "\n", 1);
    close(client_fd);
    printf("[КЛИЕНТ pid=%d] Отправлено, закрыто.\n", getpid());
    fflush(stdout);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/inotify.h>
#include <unistd.h>

#define EVENT_SIZE   sizeof(struct inotify_event)
#define BUF_LEN      (1024 * (EVENT_SIZE + 16))

int main(int argc, char *argv[]) {
    int fd, wd;
    char buffer[BUF_LEN];
    const char *caminho = (argc > 1) ? argv[1] : ".";

    // syscall: inotify_init1 -> cria uma instância do inotify
    fd = inotify_init1(0);
    if (fd == -1) {
        perror("inotify_init1");
        exit(EXIT_FAILURE);
    }

    // syscall: inotify_add_watch -> adiciona um diretório à lista de monitoramento
    wd = inotify_add_watch(fd, caminho,
                           IN_CREATE | IN_DELETE | IN_MODIFY | IN_MOVE);
    if (wd == -1) {
        perror("inotify_add_watch");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Monitorando: %s\n", caminho);
    printf("Pressione Ctrl+C para encerrar.\n");

    while (1) {
        // syscall: read -> lê os eventos ocorridos
        ssize_t len = read(fd, buffer, BUF_LEN);
        if (len == -1) {
            perror("read");
            break;
        }

        for (char *ptr = buffer; ptr < buffer + len;
             ptr += EVENT_SIZE + ((struct inotify_event*)ptr)->len) {

            struct inotify_event *evento = (struct inotify_event*)ptr;

            if (evento->mask & IN_CREATE)
                printf("Arquivo criado: %s\n", evento->name);
            if (evento->mask & IN_DELETE)
                printf("Arquivo removido: %s\n", evento->name);
            if (evento->mask & IN_MODIFY)
                printf("Arquivo modificado: %s\n", evento->name);
            if (evento->mask & IN_MOVED_FROM)
                printf("Arquivo movido (origem): %s\n", evento->name);
            if (evento->mask & IN_MOVED_TO)
                printf("Arquivo movido (destino): %s\n", evento->name);
        }
    }

    // syscall: close -> fecha o descritor do inotify
    close(fd);
    return 0;
}
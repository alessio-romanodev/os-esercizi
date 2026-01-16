#include "header_msg.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  key_t key_c = ftok("./", MSG_CONNECT);
  key_t key_a = ftok("./", MSG_ACK);
  pid_t pid;

  int id_conn = msgget(key_c, IPC_CREAT | 0666);
  if (id_conn < 0) {
    perror("Errore creazione coda connessioni");
    exit(1);
  }

  int id_ack = msgget(key_a, IPC_CREAT | 0666);
  if (id_ack < 0) {
    perror("Errore creazione coda ack");
    exit(1);
  }

  pid = fork();
  if (pid == 0) {
    execl("./server", "server", NULL);
    perror("Errore avvio server");
    exit(1);
  }

  pid = fork();
  if (pid == 0) {
    execl("./client", "client", NULL);
    perror("Errore avvio client");
    exit(1);
  }

  pid = fork();
  if (pid == 0) {
    execl("./client", "client", NULL);
    perror("Errore avvio client");
    exit(1);
  }

  for (int i = 0; i < 3; i++) {
    wait(NULL);
  }

  msgctl(id_conn, IPC_RMID, NULL);
  msgctl(id_ack, IPC_RMID, NULL);

  return 0;
}

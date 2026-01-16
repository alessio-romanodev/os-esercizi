#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#include "header_monitor.h"
#include "header_msg.h"

void *thread_worker(void *);

typedef struct {
  int id_coda_richieste;
  int id_coda_risposte;
  MonitorPC *m;
  pid_t pid_client;
} parametri_thread;

int main() {
  srand(getpid());

  key_t key_c = ftok("./", MSG_CONNECT);
  key_t key_a = ftok("./", MSG_ACK);

  int id_connect = msgget(key_c, 0666);
  int id_ack = msgget(key_a, 0666);

  MonitorPC *p = (MonitorPC *)malloc(sizeof(MonitorPC));
  init_monitorpc(p);

  pthread_t worker[2];

  for (int i = 0; i < 2; i++) {

    messaggio_connect msg_conn;
    msgrcv(id_connect, &msg_conn, sizeof(messaggio_connect) - sizeof(long),
           MSG_CONNECT, 0);

    pid_t pid = msg_conn.client_pid;

    int id_coda_richieste = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    int id_coda_risposte = msgget(IPC_PRIVATE, IPC_CREAT | 0666);

    messaggio_ack msg_ack;
    msg_ack.type = MSG_ACK;
    msg_ack.id_coda_req = id_coda_richieste;
    msg_ack.id_coda_res = id_coda_risposte;
    msgsnd(id_ack, &msg_ack, sizeof(messaggio_ack) - sizeof(long), 0);

    printf("[SERVER] Connesso client %d\n", pid);

    parametri_thread *par = malloc(sizeof(parametri_thread));
    par->id_coda_richieste = id_coda_richieste;
    par->id_coda_risposte = id_coda_risposte;
    par->m = p;
    par->pid_client = pid;
    pthread_create(&worker[i], NULL, thread_worker, par);
  }

  for (int i = 0; i < 2; i++) {
    pthread_join(worker[i], NULL);
  }

  remove_monitorpc(p);
  free(p);
}

void *thread_worker(void *arg) {
  parametri_thread *par = (parametri_thread *)arg;

  int id_coda_richieste = par->id_coda_richieste;
  int id_coda_risposte = par->id_coda_risposte;
  MonitorPC *p = par->m;
  pid_t pid = par->pid_client;

  // Ogni worker serve 6 richieste, e poi termina

  for (int i = 0; i < 6; i++) {
    printf("[SERVER] In attesa di richiesta dal client %d\n", pid);
    messaggio_richiesta msg_req;
    msgrcv(id_coda_richieste, &msg_req,
           sizeof(messaggio_richiesta) - sizeof(long), 0, 0);

    if (msg_req.type == MSG_PROD_REQ) {

      printf("[SERVER] Richiesta di produzione dal client %d\n", pid);
      int valore = msg_req.val;
      produci(p, valore);
      printf("[SERVER] Valore prodotto: %d (client %d)\n", valore, pid);

      messaggio_risposta msg_res;
      msg_res.type = MSG_PROD_RES;
      msg_res.val = 0;
      msgsnd(id_coda_risposte, &msg_res,
             sizeof(messaggio_risposta) - sizeof(long), 0);
      printf("[SERVER] Risposta inviata al client %d\n", pid);

    } else if (msg_req.type == MSG_CONS_REQ) {

      printf("[SERVER] Richiesta di consumazione dal client %d\n", pid);
      int valore = consuma(p);

      printf("[SERVER] Valore consumato: %d (client %d)\n", valore, pid);
      messaggio_risposta msg_res;
      msg_res.type = MSG_CONS_RES;
      msg_res.val = valore;

      msgsnd(id_coda_risposte, &msg_res,
             sizeof(messaggio_risposta) - sizeof(long), 0);

      printf("[SERVER] Risposta inviata al client %d\n", pid);
    }
  }

  free(par);
  pthread_exit(NULL);
}

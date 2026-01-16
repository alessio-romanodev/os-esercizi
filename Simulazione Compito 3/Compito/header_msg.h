#ifndef _HEADER_MSG_H_
#define _HEADER_MSG_H_

#include <sys/types.h>

#define NUM_CODE 2
#define MSG_CONNECT 0
#define MSG_ACK 1
#define MSG_PROD_REQ 2
#define MSG_PROD_RES 3
#define MSG_CONS_REQ 4
#define MSG_CONS_RES 5

typedef struct {
  long type;
  pid_t client_pid;
} messaggio_connect;

typedef struct {
  long type;
  int id_coda_req;
  int id_coda_res;
} messaggio_ack;

typedef struct {
  long type;
  int val;
} messaggio_richiesta;

typedef struct {
  long type;
  int val;
} messaggio_risposta;

#endif

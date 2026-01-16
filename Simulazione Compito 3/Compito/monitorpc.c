#include "header_monitor.h"

void init_monitorpc(MonitorPC *p) {
  p->testa = 0;
  p->coda = 0;
  p->count = 0;

  pthread_mutex_init(&p->mutex, NULL);
  pthread_cond_init(&p->spazio, NULL);
  pthread_cond_init(&p->inuso, NULL);
}

void remove_monitorpc(MonitorPC *p) {
  pthread_mutex_destroy(&p->mutex);
  pthread_cond_destroy(&p->spazio);
  pthread_cond_destroy(&p->inuso);
}

void produci(MonitorPC *p, int val) {

  pthread_mutex_lock(&p->mutex);
  while (p->count == DIM) {
    pthread_cond_wait(&p->spazio, &p->mutex);
  }

  p->buffer[p->coda] = val;
  p->coda = (p->coda + 1) % DIM;
  p->count++;

  pthread_cond_signal(&p->inuso);
  pthread_mutex_unlock(&p->mutex);
}

int consuma(MonitorPC *p) {
  int val;

  pthread_mutex_lock(&p->mutex);
  while (p->count == 0) {
    pthread_cond_wait(&p->inuso, &p->mutex);
  }

  val = p->buffer[p->testa];
  p->testa = (p->testa + 1) % DIM;
  p->count--;

  pthread_cond_signal(&p->spazio);
  pthread_mutex_unlock(&p->mutex);
  return val;
}

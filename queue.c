#include "queue.h"

#include <stdlib.h>

struct queue_node
{
   int senha;
   QueueNode *proximo;
};

struct queue
{
   QueueNode *primeiro;
   QueueNode *ultimo;
   int tamanho;
};

Queue *q_create(void)
{
   Queue *fila = malloc(sizeof(Queue));
   if (fila == NULL)
      exit(1);

   fila->primeiro = NULL;
   fila->ultimo = NULL;
   fila->tamanho = 0;
   return fila;
}

void q_enqueue(Queue *fila, int senha)
{
   QueueNode *no = malloc(sizeof(QueueNode));
   if (no == NULL)
      exit(1);

   no->senha = senha;
   no->proximo = NULL;

   if (fila->ultimo == NULL)
      fila->primeiro = no;
   else
      fila->ultimo->proximo = no;

   fila->ultimo = no;
   fila->tamanho++;
}

int q_dequeue(Queue *fila)
{
   QueueNode *no = fila->primeiro;
   int senha = no->senha;

   fila->primeiro = no->proximo;
   if (fila->primeiro == NULL)
      fila->ultimo = NULL;

   free(no);
   fila->tamanho--;
   return senha;
}

int q_size(Queue *fila)
{
   return fila->tamanho;
}

void q_free(Queue *fila)
{
   while (fila->tamanho > 0)
      q_dequeue(fila);

   free(fila);
}
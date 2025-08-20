#include <stdio.h>
#include <stdlib.h>

// Estrutura de uma célula da lista duplamente ligada
typedef struct Celula {
	int valor;					// Valor armazenado na célula
	struct Celula *proximo;		// Ponteiro para o próximo elemento
	struct Celula *anterior;	// Ponteiro para o elemento anterior
} Celula;

// Estrutura da fila com ponteiros para início e fim
typedef struct {
	Celula *head;	// Ponteiro para o primeiro elemento (início da fila)
	Celula *tail;	// Ponteiro para o último elemento (fim da fila)
	int qtde;		// Contador de elementos na fila
} Queue;

// Cria uma nova célula com o valor especificado
Celula *cria_celula(int valor){
  Celula *celula_nova = malloc(sizeof(Celula));
  celula_nova->valor = valor;
  celula_nova->proximo = NULL;
  celula_nova->anterior = NULL; 
  return celula_nova;
}

// Cria uma nova fila vazia
Queue *cria_queue(){
	Queue *queue_nova = malloc(sizeof(Queue));
    queue_nova->head = NULL;
    queue_nova->tail = NULL;
    queue_nova->qtde = 0;
    return queue_nova;
}

// Operação ENQUEUE: insere elemento no final da fila (FIFO)
void enqueue(Queue *queue, int valor){
    Celula *nova = cria_celula(valor);
	if (queue->qtde == 0){
        queue->head = nova;
    }
    else {
        
        nova->anterior = queue->tail;
        nova->anterior->proximo = nova;       
    }
    queue->tail = nova;
    queue->qtde++;
}

// Operação DEQUEUE: remove elemento do início da fila (FIFO)
int dequeue(Queue *queue){
	if (queue->qtde < 1 ){
        printf("erro");
        return -1;
    }
    Celula *remover = queue->head;
    int valor = remover->valor;      
    if (queue->qtde == 1){
        queue->head = NULL;
        queue->tail = NULL;
    }
    else{
        queue->head = queue->head->proximo;
        queue->head->anterior = NULL;
    }
    free(remover); 
    queue->qtde--;
    return valor;
}

// Exibe todos os elementos da fila (do início ao fim)
void show(Queue *queue){
    Celula *atual = queue->head;
	for(int i= 0; i < queue->qtde; i++){
        printf("%d ", atual->valor);
        atual = atual->proximo;
    }
}

int main(void) {
	// Implementar
	Queue *fila = cria_queue();
    int in[] = {10, 2, 0, 4, 5, 5, 6, 2, 8, 1, 9}; 
    printf("=== INSERINDO ELEMENTOS ===\n");
    for(int i = 0; i < sizeof(in)/sizeof(int); i++){
        enqueue(fila, in[i]);
        printf("Inserido %d: ",in[i]);
        show(fila);
        printf("\n");
    }
    printf("\n=== REMOVENDO ELEMENTOS ===\n");
        int qtde_fila = fila->qtde;
        for(int i =0; i < qtde_fila; i++){
            printf("Valor removido: %d, Fila restante: ", dequeue(fila));
            show(fila);
            printf("\n");
        }
	return 0;
}


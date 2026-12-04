#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

typedef struct VetoresDinamicos
{
    int *dados;
    int tamanho;
    int CapacidadeAtual;
} VetorDinamico;

void inserir(VetorDinamico *V, int valor)
{
    if (V == NULL) return;

    if (V->tamanho == V->CapacidadeAtual)
    {
        int Nova_Capacidade = V->CapacidadeAtual * 2;

        int *Temp = realloc(V->dados, Nova_Capacidade * sizeof(*V->dados));
        if (Temp == NULL)
        {
            printf("Falha ao realocar memória\n");
            abort();
        }

        V->dados = Temp;
        V->CapacidadeAtual = Nova_Capacidade;
    }

    V->dados[V->tamanho] = valor;
    V->tamanho++;
}

VetorDinamico *criar_vetor(int capacidade)
{
    if (capacidade <= 0) return NULL;

    VetorDinamico *V = malloc(sizeof(VetorDinamico));
    if (V == NULL)
    {
        return NULL;
    }

    V->dados = malloc(capacidade * sizeof(*V->dados));
    if (V->dados == NULL)
    {
        free(V);
        return NULL;
    }

    V->tamanho = 0;
    V->CapacidadeAtual = capacidade;

    return V;
}

void liberar_vetor(VetorDinamico *V)
{
    if (V == NULL) return;

    free(V->dados);
    free(V);
}

int remover_ultimo(VetorDinamico *V)
{
    if (V == NULL || V->tamanho == 0) return 0;

    V->tamanho -= 1;

    if (V->tamanho > 0 && V->tamanho <= V->CapacidadeAtual / 4 && V->CapacidadeAtual > 2)
    {
        int Nova_Capacidade = V->CapacidadeAtual / 2;
        int *Temp = realloc(V->dados, Nova_Capacidade * sizeof(*V->dados));

        if (Temp != NULL)
        {
            V->dados = Temp;
            V->CapacidadeAtual = Nova_Capacidade;
        }
    }

    return 1;
}

int main()
{
    setlocale(LC_ALL, "Portuguese");

    VetorDinamico *Vetor = criar_vetor(2);
    if (Vetor == NULL)
    {
        printf("Falha de alocação\n");
        return 1;
    }

    // Inserindo 5 elementos (capacidade sobe: 2 -> 4 -> 8)
    inserir(Vetor, 10);
    inserir(Vetor, 20);
    inserir(Vetor, 30);
    inserir(Vetor, 40);
    inserir(Vetor, 50);
    printf("Após inserções -> Tamanho: %d | Capacidade: %d\n", Vetor->tamanho, Vetor->CapacidadeAtual);

    // Removendo elementos até atingir 1/4 da capacidade (capacidade cai: 8 -> 4)
    remover_ultimo(Vetor); // tamanho = 4
    remover_ultimo(Vetor); // tamanho = 3
    remover_ultimo(Vetor); // tamanho = 2 (2 <= 8/4 -> shrink acionado!)
    printf("Após remoções  -> Tamanho: %d | Capacidade: %d\n\n", Vetor->tamanho, Vetor->CapacidadeAtual);

    printf("Elementos restantes:\n");
    for (int i = 0; i < Vetor->tamanho; i++)
    {
        printf("%d\n", Vetor->dados[i]);
    }

    liberar_vetor(Vetor);
    Vetor = NULL;

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Sala
{
    char nome[50];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// Cria uma sala com nome especificado
Sala *criarSala(const char *nome)
{
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    if (novaSala == NULL)
    {
        printf("Erro ao alocar memória para a sala.\n");
        exit(1);
    }
    strcpy(novaSala->nome, nome);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// navegar pela árvore binária da mansão
void explorarSalas(Sala *atual)
{
    char escolha;

    while (atual != NULL)
    {
        printf("\nVocê está na sala: %s\n", atual->nome);
        if (atual->esquerda == NULL && atual->direita == NULL)
        {
            printf("Você chegou ao fim do caminho. Fim da exploração!\n");
            break;
        }

        printf("Escolha um caminho: (e) esquerda, (d) direita, (s) sair: ");
        scanf(" %c", &escolha);

        if (escolha == 'e')
        {
            if (atual->esquerda != NULL)
            {
                atual = atual->esquerda;
            }
            else
            {
                printf("Não há caminho à esquerda.\n");
            }
        }
        else if (escolha == 'd')
        {
            if (atual->direita != NULL)
            {
                atual = atual->direita;
            }
            else
            {
                printf("Não há caminho à direita.\n");
            }
        }
        else if (escolha == 's')
        {
            printf("Exploração encerrada pelo jogador.\n");
            break;
        }
        else
        {
            printf("Opção inválida. Tente novamente.\n");
        }
    }
}

// Monta o mapa da mansão e starta a exploração
int main()
{
    // Criação das salas
    Sala *hall = criarSala("Hall de Entrada");
    Sala *salaEstar = criarSala("Sala de Estar");
    Sala *cozinha = criarSala("Cozinha");
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *jardim = criarSala("Jardim");
    Sala *porao = criarSala("Porão");

    // Montagem da árvore binária
    hall->esquerda = salaEstar;
    hall->direita = cozinha;
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;
    cozinha->direita = porao;

    // Início da exploração
    explorarSalas(hall);
    free(hall);
    free(salaEstar);
    free(cozinha);
    free(biblioteca);
    free(jardim);
    free(porao);

    return 0;
}

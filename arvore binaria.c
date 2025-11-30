#include <stdio.h>
#include <stdlib.h>


typedef struct No {
    int valor;
    struct No* esq;
    struct No* dir;
} No;


No* criarNo(int valor) {
    No* novo = (No*)malloc(sizeof(No));
    if (!novo) {
        printf("Erro de alocacao!\n");
        exit(1);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}


No* inserir(No* raiz, int valor) {
    if (raiz == NULL) {
        return criarNo(valor);
    }

    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    }
    else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }
    // valores iguais são ignorados (documentado)
    return raiz;
}


int buscar(No* raiz, int valor) {
    if (raiz == NULL) return 0;

    if (valor == raiz->valor) return 1;
    else if (valor < raiz->valor) return buscar(raiz->esq, valor);
    else return buscar(raiz->dir, valor);
}


No* encontrarMinimo(No* raiz) {
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    return raiz;
}


No* remover(No* raiz, int valor) {
    if (raiz == NULL) return NULL;

    if (valor < raiz->valor) {
        raiz->esq = remover(raiz->esq, valor);
    }
    else if (valor > raiz->valor) {
        raiz->dir = remover(raiz->dir, valor);
    }
    else { 
        // Encontramos o nó a remover
        // Caso 1: nó folha
        if (raiz->esq == NULL && raiz->dir == NULL) {
            free(raiz);
            return NULL;
        }
        // Caso 2: nó com um filho
        else if (raiz->esq == NULL) {
            No* tmp = raiz->dir;
            free(raiz);
            return tmp;
        }
        else if (raiz->dir == NULL) {
            No* tmp = raiz->esq;
            free(raiz);
            return tmp;
        }
        // Caso 3: nó com dois filhos
        else {
            // usamos o sucessor (menor da subárvore direita)
            No* sucessor = encontrarMinimo(raiz->dir);
            raiz->valor = sucessor->valor;
            raiz->dir = remover(raiz->dir, sucessor->valor);
        }
    }

    return raiz;
}


void preOrdem(No* raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->valor);
        preOrdem(raiz->esq);
        preOrdem(raiz->dir);
    }
}

void emOrdem(No* raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esq);
        printf("%d ", raiz->valor);
        emOrdem(raiz->dir);
    }
}

void posOrdem(No* raiz) {
    if (raiz != NULL) {
        posOrdem(raiz->esq);
        posOrdem(raiz->dir);
        printf("%d ", raiz->valor);
    }
}


void liberar(No* raiz) {
    if (raiz != NULL) {
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}


int main() {
    No* raiz = NULL;
    int opcao, valor;

    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1 - Inserir valor\n");
        printf("2 - Buscar valor\n");
        printf("3 - Remover valor\n");
        printf("4 - Percorrer arvore\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

        case 1:
            printf("Digite o valor para inserir: ");
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
            break;

        case 2:
            printf("Digite o valor para buscar: ");
            scanf("%d", &valor);
            if (buscar(raiz, valor))
                printf("Valor encontrado!\n");
            else
                printf("Valor NAO encontrado.\n");
            break;

        case 3:
            printf("Digite o valor para remover: ");
            scanf("%d", &valor);
            raiz = remover(raiz, valor);
            break;

        case 4: {
            int subop;
            printf("\n--- PERCURSOS ---\n");
            printf("1 - Pre-ordem\n");
            printf("2 - Em ordem\n");
            printf("3 - Pos-ordem\n");
            printf("Opcao: ");
            scanf("%d", &subop);

            switch (subop) {
                case 1: preOrdem(raiz); break;
                case 2: emOrdem(raiz); break;
                case 3: posOrdem(raiz); break;
                default: printf("Opcao invalida!\n");
            }
            printf("\n");
            break;
        }

        case 0:
            printf("Encerrando...\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    liberar(raiz);
    return 0;
}


#include <stdio.h>
#include <stdlib.h>

struct Produto {
    int codigo;
    char nome[30];
    int quant;
    float preco;
};

void cadastrar (struct Produto produto[15], int *total) {
    int n;
    printf("Quantos produtos quer cadastrar? ");
    scanf("%d", &n);

    if (*total + n > 15) {
        printf("Limite de 15 produtos excedido!\n");
        return;
    }

    for (int c = *total; c < *total + n; c++) {
        produto[c].codigo = c;
        getchar();
        printf("Digite o nome do produto: ");
        scanf("%29[^\n]", produto[c].nome);
        getchar();
        printf("Digite a quantidade: ");
        scanf("%d", &produto[c].quant);
        printf("Digite o preço: R$ ");
        scanf("%f", &produto[c].preco);
        system("clear");
    }
    *total = *total + n;
}

void listar (struct Produto produto[15], int total) {
    float maiortot = 0, totalestoque = 0;
    int posmaior = 0;

    for (int c = 0; c < total; c++) {
        printf("Código: %d\nProduto: %s\n Quantidade: %d\nPreço: R$%.2f\nValor total: R$%.2f\n",
        produto[c].codigo, produto[c].nome,
        produto[c].quant, produto[c].preco,
        produto[c].quant * produto[c].preco);

        totalestoque += produto[c].quant * produto[c].preco;

        if (produto[c].preco * produto[c].quant > maiortot || c == 0) {
            maiortot = produto[c].preco * produto[c].quant;
            posmaior = c;
        }
    }

    if (total > 0) {
        printf("\nValor total de todos os produtos: R$%.2f\n", totalestoque);
        printf("O produto com maior valor de estoque é o: %s\nCom: R$%.2f\n",
        produto[posmaior].nome,
        produto[posmaior].quant * produto[posmaior].preco);
    }
}

void repor (struct Produto produto[15], int total) {
    int escolha, achou = 0, quant;
    printf("Digite o código do produto a repor: ");
    scanf("%d", &escolha);

    for (int c = 0; c < total; c++) {
        if (escolha == produto[c].codigo) {
            printf("Digite a quantidade a ser colocada: ");
            scanf("%d", &quant);
            produto[c].quant = produto[c].quant + quant;
            achou = 1;
        }
    }

    if (achou == 0) {
        printf("Código não encontrado!\n");
    } else {
        printf("Alteração concluída!\n");
    }
}

void venda (struct Produto produto[15], int total) {
    int escolha, quant = 0, achou = 0;

    printf("Digite o código do produto a vender: ");
    scanf("%d", &escolha);

    for (int c = 0; c < total; c++) {
        if (escolha == produto[c].codigo) {
            achou = 1;
            printf("Digite a quantidade a ser vendida: ");
            scanf("%d", &quant);

            if (quant <= produto[c].quant) {
                produto[c].quant = produto[c].quant - quant;

                printf("========= VENDA ==========\n");
                printf("Código do produto: %d\n", produto[c].codigo);
                printf("Nome: %s\n", produto[c].nome);
                printf("Preço unitário: R$%.2f\n", produto[c].preco);
                printf("Preço total: R$%.2f\n", produto[c].preco * quant);
                printf("===========================\n");
            } else {
                printf("Quantidade em estoque insuficiente!\n");
            }
            break;
        }
    }

    if (achou == 0) {
        printf("Código não encontrado!\n");
    }
}

void consultar (struct Produto produto[15], int total) {
    int escolha, achou = 0;

    printf("Digite o código do produto a consultar: ");
    scanf("%d", &escolha);

    for (int c = 0; c < total; c++) {
        if (escolha == produto[c].codigo) {
            printf("Código: %d\nProduto: %s\n Quantidade: %d\nPreço: R$%.2f\n",
            produto[c].codigo, produto[c].nome,
            produto[c].quant, produto[c].preco);
            achou = 1;
            break;
        }
    }

    if (achou == 0) {
        printf("Código não encontrado!\n");
    }
}

int main()
{
    struct Produto produto[15];
    int escolha, total = 0;

    do {
        printf("0 - Sair: \n");
        printf("1 - Cadastrar produtos: \n");
        printf("2 - Listar produtos: \n");
        printf("3 - Repor estoque: \n");
        printf("4 - Registrar venda: \n");
        printf("5 - Consultar produto pelo código: \n");
        scanf("%d", &escolha);

        switch (escolha) {
            case 0: {
                printf("Encerrando...");
                break;
            }
            case 1: {
                cadastrar(produto, &total);
                break;
            }
            case 2: {
                listar(produto, total);
                break;
            }
            case 3: {
                repor(produto, total);
                break;
            }
            case 4: {
                venda(produto, total);
                break;
            }
            case 5: {
                consultar(produto, total);
                break;
            }
            default: {
                printf("Digite um valor válido!");
            }
        }
    } while (escolha != 0);

    return 0;
}

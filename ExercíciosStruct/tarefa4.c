
#include <stdio.h>
#include <stdlib.h>

struct Produto {
    int codigo;
    char nome[30];
    int estoque;
    float preco;
};

struct Venda {
    int codigoProduto;
    int quantidade;
    float total;
};

void cadastrar(struct Produto produto[10], int *total) {
    int n;
    printf("Quantos produtos deseja cadastrar? ");
    scanf("%d", &n);

    for (int c = *total; c < *total + n; c++) {
        produto[c].codigo = c + 1;

        getchar();
        printf("Nome do produto: ");
        scanf("%29[^\n]", produto[c].nome);

        printf("Preço: R$ ");
        scanf("%f", &produto[c].preco);

        printf("Quantidade em estoque: ");
        scanf("%d", &produto[c].estoque);
    }

    *total += n;
}

void registrarVenda(struct Produto produto[10], int total,
                    struct Venda venda[20], int *totalvendas) {
    int codigo, quant;

    printf("Digite o código do produto: ");
    scanf("%d", &codigo);

    for (int c = 0; c < total; c++) {
        if (produto[c].codigo == codigo) {
            printf("Quantidade a vender: ");
            scanf("%d", &quant);

            if (quant <= produto[c].estoque) {
                venda[*totalvendas].codigoProduto = codigo;
                venda[*totalvendas].quantidade = quant;

                venda[*totalvendas].total = quant * produto[c].preco;

                produto[c].estoque -= quant;

                printf("Venda registrada!\n");
                printf("Valor total: R$%.2f\n",
                venda[*totalvendas].total);

                (*totalvendas)++;
            } else {
                printf("Estoque insuficiente!\n");
            }

            break;
        }
    }
}

void listarProdutos(struct Produto produto[10], int total) {
    for (int c = 0; c < total; c++) {
        printf("\nCódigo: %d\n", produto[c].codigo);
        printf("Produto: %s\n", produto[c].nome);
        printf("Preço: R$%.2f\n", produto[c].preco);
        printf("Estoque: %d\n", produto[c].estoque);
    }
}

void faturamento(struct Produto produto[10], int total,
                 struct Venda venda[20], int totalvendas) {
    float totalgeral = 0;
    float maior = 0;
    int posmaior = 0;

    for (int c = 0; c < totalvendas; c++) {
        totalgeral += venda[c].total;
    }

    for (int c = 0; c < total; c++) {
        float valor = 0;

        for (int v = 0; v < totalvendas; v++) {
            if (produto[c].codigo == venda[v].codigoProduto) {
                valor += venda[v].total;
            }
        }

        if (valor > maior || c == 0) {
            maior = valor;
            posmaior = c;
        }
    }

    printf("\nFaturamento total: R$%.2f\n", totalgeral);

    printf("Produto com maior faturamento: %s\n",
    produto[posmaior].nome);

    printf("Faturamento do produto: R$%.2f\n", maior);
}

int main() {
    struct Produto produto[10];
    struct Venda venda[20];

    int escolha, total = 0, totalvendas = 0;

    do {
        printf("\n===== CONTROLE DE VENDAS =====\n");
        printf("0 - Sair\n");
        printf("1 - Cadastrar produtos\n");
        printf("2 - Registrar venda\n");
        printf("3 - Listar produtos\n");
        printf("4 - Consultar faturamento\n");
        scanf("%d", &escolha);

        switch (escolha) {
            case 0:
                printf("Encerrando...\n");
                break;

            case 1:
                cadastrar(produto, &total);
                break;

            case 2:
                registrarVenda(produto, total, venda, &totalvendas);
                break;

            case 3:
                listarProdutos(produto, total);
                break;

            case 4:
                faturamento(produto, total, venda, totalvendas);
                break;

            default:
                printf("Opção inválida!\n");
        }

    } while (escolha != 0);

    return 0;
}

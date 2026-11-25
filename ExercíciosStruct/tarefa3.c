#include <stdio.h>
#include <stdlib.h>

struct Funcionario {
    int codigo;
    char nome[30];
    char cargo[30];
    float salario, horasextras, horavalor;
    float salarioBruto, salarioLiquido;
};

void cadastrar(struct Funcionario funcionario[8], int *total) {
    int n;
    printf("Quantos funcionários deseja cadastrar? ");
    scanf("%d", &n);

    for (int c = *total; c < *total + n; c++) {
        funcionario[c].codigo = c + 1;

        getchar();
        printf("Digite o nome: ");
        scanf("%29[^\n]", funcionario[c].nome);
        getchar();

        printf("Digite o cargo: ");
        scanf("%29[^\n]", funcionario[c].cargo);

        printf("Digite o salário-base: R$ ");
        scanf("%f", &funcionario[c].salario);

        printf("Digite a quantidade de horas extras: ");
        scanf("%f", &funcionario[c].horasextras);
    }

    *total = *total + n;
}

void calcular(struct Funcionario funcionario[8], int total) {
    for (int c = 0; c < total; c++) {
        funcionario[c].horavalor = funcionario[c].salario / 160;

        funcionario[c].salarioBruto =
        funcionario[c].salario +
        (funcionario[c].horasextras * funcionario[c].horavalor * 1.5);

        funcionario[c].salarioLiquido =
        funcionario[c].salarioBruto -
        (funcionario[c].salarioBruto * 0.10);
    }

    printf("Salários calculados!\n");
}

void listar(struct Funcionario funcionario[8], int total) {
    float maior = 0, custo = 0;
    int posmaior = 0;

    for (int c = 0; c < total; c++) {
        printf("\nCódigo: %d\n", funcionario[c].codigo);
        printf("Nome: %s\n", funcionario[c].nome);
        printf("Cargo: %s\n", funcionario[c].cargo);
        printf("Salário-base: R$%.2f\n", funcionario[c].salario);
        printf("Valor da hora: R$%.2f\n", funcionario[c].horavalor);
        printf("Salário bruto: R$%.2f\n", funcionario[c].salarioBruto);
        printf("Salário líquido: R$%.2f\n", funcionario[c].salarioLiquido);

        custo += funcionario[c].salarioLiquido;

        if (funcionario[c].salarioLiquido > maior || c == 0) {
            maior = funcionario[c].salarioLiquido;
            posmaior = c;
        }
    }

    printf("\nMaior salário líquido: %s - R$%.2f\n",
    funcionario[posmaior].nome, maior);

    printf("Custo total da folha: R$%.2f\n", custo);
}

int main() {
    struct Funcionario funcionario[8];
    int escolha, total = 0;

    do {
        printf("\n===== FUNCIONÁRIOS =====\n");
        printf("0 - Sair\n");
        printf("1 - Cadastrar\n");
        printf("2 - Calcular salários\n");
        printf("3 - Listar resultados\n");
        scanf("%d", &escolha);

        switch (escolha) {
            case 0:
                printf("Encerrando...\n");
                break;

            case 1:
                cadastrar(funcionario, &total);
                break;

            case 2:
                calcular(funcionario, total);
                break;

            case 3:
                listar(funcionario, total);
                break;

            default:
                printf("Opção inválida!\n");
        }

    } while (escolha != 0);

    return 0;
}

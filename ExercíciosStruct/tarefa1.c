#include <stdio.h>
#include <stdlib.h>

struct Aluno {
    int matricula;
    char nome[30];
    float n1, n2, media;  
};

void cadastrar (struct Aluno aluno[10], int *total) {
    int n;
    printf("Quantos alunos quer cadastrar? ");
    scanf("%d", &n);
    
    for (int c = *total; c < *total + n; c++) {
        aluno[c].matricula = c + 1;
        getchar();
        printf("Digite o nome do aluno: ");
        scanf("%29[^\n]", aluno[c].nome);
        getchar();
        printf("Digite a 1ª nota: ");
        scanf("%f", &aluno[c].n1);
        printf("Digite a 2ª nota: ");
        scanf("%f", &aluno[c].n2);
        system("clear");
    }
    *total = *total + n;
}

void mediai (struct Aluno aluno[10], int total) {
    for (int c = 0; c < total; c++) {
        aluno[c].media = (aluno[c].n1 + aluno[c].n2) / 2;
    }
    printf("Média calculada\n");
}

void situacoes (struct Aluno aluno[10], int total) {
    for (int c = 0; c < total; c++) {
        if (aluno[c].media >= 6) {
            printf("Aluno: %s\n Situação: Aprovado\n", aluno[c].nome);
        } else {
            printf("Aluno: %s\n Situação: Reprovado\n", aluno[c].nome);
        }
    }
}

float mediat (struct Aluno aluno[10], int total) {
    float totalmedias = 0;
    
    for (int c = 0; c < total; c++) {
        totalmedias += aluno[c].media;
    }
    
    totalmedias = totalmedias / total;
    printf("Média geral da turma: %.1f\n", totalmedias);
    return totalmedias;
}

void resultado (struct Aluno aluno[10], int total, float mediag) {
    float menormedia = 10, maiormedia = 0;
    int posmenormedia, posmaiormedia, acimamedia = 0;
    for (int c = 0; c < total; c++) {
        printf("Aluno: %s\n Média: %.1f\n", aluno[c].nome, aluno[c].media);
        if (aluno[c].media > maiormedia) {
            maiormedia = aluno[c].media;
            posmaiormedia = c;
        } 
        if (aluno[c].media < menormedia) {
            menormedia = aluno[c].media;
            posmenormedia = c;
        } 
        if (aluno[c].media > mediag) {
            acimamedia++;
        }
    }
    printf("Aluno com maior média: %s\n Média: %.2f\n", aluno[posmaiormedia].nome, aluno[posmaiormedia].media);
    printf("Aluno com menor média: %s\n Média: %.2f\n", aluno[posmenormedia].nome, aluno[posmenormedia].media);
    printf("Nº de alunos acima da média geral: %d\n", acimamedia);
}

int main()
{
    struct Aluno aluno[10];
    int escolha, total = 0;
    float mediag;
    do {
        printf("0 - Sair: \n");
        printf("1 - Cadastrar: \n");
        printf("2 - Calcular média: \n");
        printf("3 - Situações: \n");
        printf("4 - Calcular média da turma: \n");
        printf("5 - Resultado geral da turma: \n");
        scanf("%d", &escolha);
        switch (escolha) {
            case 0: {
                printf("Encerrando...");
                break;
            }
            case 1: {
                cadastrar(aluno, &total);
                break;
            }
            case 2: {
                mediai(aluno, total);
                break;
            }
            case 3: {
                situacoes(aluno, total);
                break;
            }
            case 4: {
                mediag = mediat(aluno, total);
                break;
            }
            case 5: {
                resultado(aluno, total, mediag);
                break;
            }
            default: {
                printf("Digite um valor válido!");
            }
        }
    } while (escolha != 0);
    return 0;
}


#include <stdio.h>
#include <stdlib.h>

struct Data {
    int dia, mes, ano;
};

struct Paciente {
    int codigo;
    char nome[30];
};

struct Consulta {
    int codigoPaciente;
    struct Data data;
    char descricao[100];
};

void cadastrar(struct Paciente paciente[15], int *total) {
    int n;

    printf("Quantos pacientes deseja cadastrar? ");
    scanf("%d", &n);

    for (int c = *total; c < *total + n; c++) {
        paciente[c].codigo = c + 1;

        getchar();
        printf("Nome do paciente: ");
        scanf("%29[^\n]", paciente[c].nome);
    }

    *total += n;
}

void registrar(struct Consulta consulta[30], int *totalconsultas,
               struct Paciente paciente[15], int totalpacientes) {
    int codigo, achou = 0;

    printf("Digite o código do paciente: ");
    scanf("%d", &codigo);

    for (int c = 0; c < totalpacientes; c++) {
        if (paciente[c].codigo == codigo) {
            achou = 1;
            break;
        }
    }

    if (achou == 1) {
        consulta[*totalconsultas].codigoPaciente = codigo;

        printf("Digite o dia: ");
        scanf("%d", &consulta[*totalconsultas].data.dia);

        printf("Digite o mês: ");
        scanf("%d", &consulta[*totalconsultas].data.mes);

        printf("Digite o ano: ");
        scanf("%d", &consulta[*totalconsultas].data.ano);

        getchar();
        printf("Descrição do atendimento: ");
        scanf("%99[^\n]", consulta[*totalconsultas].descricao);

        (*totalconsultas)++;

        printf("Consulta registrada!\n");
    } else {
        printf("Paciente não encontrado!\n");
    }
}

void pesquisar(struct Consulta consulta[30], int totalconsultas,
               struct Paciente paciente[15], int totalpacientes) {
    int codigo, achou = 0;

    printf("Digite o código do paciente: ");
    scanf("%d", &codigo);

    for (int c = 0; c < totalconsultas; c++) {
        if (consulta[c].codigoPaciente == codigo) {
            for (int p = 0; p < totalpacientes; p++) {
                if (paciente[p].codigo == codigo) {
                    printf("\nPaciente: %s\n", paciente[p].nome);
                    break;
                }
            }

            printf("Data: %02d/%02d/%d\n",
            consulta[c].data.dia,
            consulta[c].data.mes,
            consulta[c].data.ano);

            printf("Descrição: %s\n", consulta[c].descricao);

            achou = 1;
        }
    }

    if (achou == 0) {
        printf("Nenhuma consulta encontrada!\n");
    }
}

void pesquisarData(struct Consulta consulta[30], int totalconsultas) {
    struct Data data;
    int achou = 0;

    printf("Digite o dia: ");
    scanf("%d", &data.dia);

    printf("Digite o mês: ");
    scanf("%d", &data.mes);

    printf("Digite o ano: ");
    scanf("%d", &data.ano);

    for (int c = 0; c < totalconsultas; c++) {
        if (consulta[c].data.dia == data.dia &&
            consulta[c].data.mes == data.mes &&
            consulta[c].data.ano == data.ano) {

            printf("\nCódigo do paciente: %d\n",
            consulta[c].codigoPaciente);

            printf("Descrição: %s\n", consulta[c].descricao);

            achou = 1;
        }
    }

    if (achou == 0) {
        printf("Nenhuma consulta nesta data!\n");
    }
}

void quantidade(struct Paciente paciente[15], int totalpacientes,
                struct Consulta consulta[30], int totalconsultas) {
    int maior = 0, posmaior = 0;

    for (int c = 0; c < totalpacientes; c++) {
        int cont = 0;

        for (int v = 0; v < totalconsultas; v++) {
            if (paciente[c].codigo == consulta[v].codigoPaciente) {
                cont++;
            }
        }

        printf("\nPaciente: %s\n", paciente[c].nome);
        printf("Número de consultas: %d\n", cont);

        if (cont > maior || c == 0) {
            maior = cont;
            posmaior = c;
        }
    }

    if (totalpacientes > 0) {
        printf("\nPaciente com maior número de atendimentos: %s\n",
        paciente[posmaior].nome);

        printf("Quantidade de atendimentos: %d\n", maior);
    }
}

int main() {
    struct Paciente paciente[15];
    struct Consulta consulta[30];

    int escolha, totalpacientes = 0, totalconsultas = 0;

    do {
        printf("\n===== CONTROLE DE CONSULTAS =====\n");
        printf("0 - Sair\n");
        printf("1 - Cadastrar pacientes\n");
        printf("2 - Registrar consulta\n");
        printf("3 - Pesquisar consultas por paciente\n");
        printf("4 - Listar consultas por data\n");
        printf("5 - Quantidade de consultas por paciente\n");
        scanf("%d", &escolha);

        switch (escolha) {
            case 0:
                printf("Encerrando...\n");
                break;

            case 1:
                cadastrar(paciente, &totalpacientes);
                break;

            case 2:
                registrar(consulta, &totalconsultas,
                paciente, totalpacientes);
                break;

            case 3:
                pesquisar(consulta, totalconsultas,
                paciente, totalpacientes);
                break;

            case 4:
                pesquisarData(consulta, totalconsultas);
                break;

            case 5:
                quantidade(paciente, totalpacientes,
                consulta, totalconsultas);
                break;

            default:
                printf("Opção inválida!\n");
        }

    } while (escolha != 0);

    return 0;
}

#include <locale.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char codigo[50];
    char descricao[200];
    float valor;
    int quantidade;
} Produto;

void validarArquivoJSON(const char *nomeArquivos);
int menu();
void cadastrarProduto();

int main()
{
    setlocale(LC_ALL, "");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const char *arquivo = "estoque.csv";
    validarArquivoJSON(arquivo);

    int opcao;

    do {
        removerTemp();
        opcao = menu();

        switch(opcao) {
            case 1:
                cadastrarProduto(arquivo);
                break;
            case 2:
                gerarEntrada(arquivo);
                break;
            case 3:
                gerarSaida(arquivo);
                break;
            case 4:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }

    } while (opcao != 4);

    return 0;
}

void validarArquivoJSON(const char *nomeArquivo)
{
    FILE *arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL)
    {
        printf("Arquivo não encontrado. Criando um novo...\n");

        arquivo = fopen(nomeArquivo, "w");
        if (arquivo == NULL)
        {
            printf("Erro ao criar o arquivo %s!\n", nomeArquivo);
            return;
        }

        fprintf(arquivo, "codigo;descricao;valor;quantidade\n");
        printf("Arquivo %s criado com sucesso!\n", nomeArquivo);
    } else {
        printf("Arquivo %s encontrado.\n", nomeArquivo);
    }

    fclose(arquivo);
}

int menu()
{
    int opcao;

    printf("\n===== CONTROLE DE ESTOQUE =====\n");
    printf("1 - Cadastrar produto\n");
    printf("2 - Gerar entrada no estoque\n");
    printf("3 - Gerar saída no estoque\n");
    printf("4 - Sair\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);

    return opcao;
}

void cadastrarProduto(const char *nomeArquivo)
{
    Produto novo;

    printf("\n=== Cadastro de Produto ===\n");
    getchar();

    printf("Codigo: ");
    fgets(novo.codigo, sizeof(novo.codigo), stdin);
    novo.codigo[strcspn(novo.codigo, "\n")] = '\0';

    if (codigoExiste(nomeArquivo, novo.codigo))
    {
        printf("Código %s já existente! Cadastro cancelado.\n", novo.codigo);
        return;
    }

    printf("Descrição: ");
    fgets(novo.descricao, sizeof(novo.descricao), stdin);
    novo.descricao[strcspn(novo.descricao, "\n")] = '\0';

    printf("Valor: ");
    scanf("%f", &novo.valor);

    FILE *arquivo = fopen(nomeArquivo, "a");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    fprintf(arquivo, "%s;%s;%.2f,%d\n", novo.codigo, novo.descricao, novo.valor, 0);
    fclose(arquivo);

    printf("Produto cadastrado com sucesso!\n");
}

int codigoExiste(const char *nomeArquivo, const char *codigo)
{
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL)
    {
        return 0;
    }

    char linha[300];

    fgets(linha, sizeof(linha), arquivo);

    while(fgets(linha, sizeof(linha), arquivo))
    {
        char cod[50];
        sscanf(linha, "%49[^;];", cod);

        if (strcmp(cod, codigo) == 0)
        {
            fclose(arquivo);
            return 1;
        }
    }

    fclose(arquivo);
    return 0;
}

void gerarEntrada(const char *nomeArquivo)
{
    char codigoBusca[50];
    int quantidadeEntrada;
    char linha[300];
    int encontrado = 0;

    printf("\n=== Entrada de Estoque ===\n");

    printf("Informe o código do produto: ");
    scanf(" %49[^\n]", codigoBusca);

    printf("Quantidade de entrada: ");
    scanf("%d", &quantidadeEntrada);

    FILE *arquivo = fopen(nomeArquivo, "r");
    if (!arquivo) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    FILE *temp = fopen("temp.csv", "w");
    if (!temp)
    {
        fclose(arquivo);
        printf("Erro ao criar arquivo temporário!\n");
        return;
    }

    fgets(linha, sizeof(linha), arquivo);
    fputs(linha, temp);

    while (fgets(linha, sizeof(linha), arquivo))
    {
        char codigo[50], descricao[200];
        float valor;
        int quantidade;

        sscanf(linha, "%[^;];%[^;];%f;%d", codigo, descricao, &valor, &quantidade);

        if (quantidade <= 0)
        {
            quantidade = 0;
        }

        if (strcmp(codigo, codigoBusca) == 0)
        {
            quantidade += quantidadeEntrada;
            encontrado = 1;
        }

        fprintf(temp, "%s;%s;%.2f;%d\n", codigo, descricao, valor, quantidade);
    }

    fclose(arquivo);
    fclose(temp);

    remove(nomeArquivo);
    rename("temp.csv", nomeArquivo);

    if (encontrado)
    {
        printf("Entrada registrada com sucesso!\n");
        remove(temp);
    } else {
        printf("Produto não encontrado!\n");
        remove(temp);
    }
}

void gerarSaida(const char *nomeArquivo)
{
    char codigoBusca[50];
    int quantidadeSaida;
    char linha[300];
    int encontrado = 0;

    printf("\n=== Saída de Estoque ===\n");

    printf("Informe o código do produto: ");
    scanf(" %49[^\n]", codigoBusca);

    printf("Quantidade da saída: ");
    scanf("%d", &quantidadeSaida);

    FILE *arquivo = fopen(nomeArquivo, "r");
    if (!arquivo) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    FILE *temp = fopen("temp.csv", "w");
    if (!temp)
    {
        fclose(arquivo);
        printf("Erro ao criar arquivo temporário!\n");
        return;
    }

    fgets(linha, sizeof(linha), arquivo);
    fputs(linha, temp);

    while (fgets(linha, sizeof(linha), arquivo))
    {
        char codigo[50], descricao[200];
        float valor;
        int quantidade;

        sscanf(linha, "%[^;];%[^;];%f;%d", codigo, descricao, &valor, &quantidade);

        if (quantidade <= 0)
        {
            quantidade = 0;
        }

        if (strcmp(codigo, codigoBusca) == 0)
        {
            if (quantidade - quantidadeSaida < 0)
            {
                printf("Saída inválida! Quantidade irá ficar negativa.");
                fclose(temp);
                fclose(arquivo);
                remove(temp);
                return;
            }
            quantidade -= quantidadeSaida;
            encontrado = 1;
        }

        fprintf(temp, "%s;%s;%.2f;%d\n", codigo, descricao, valor, quantidade);
    }

    fclose(arquivo);
    fclose(temp);

    remove(nomeArquivo);
    rename("temp.csv", nomeArquivo);

    if (encontrado)
    {
        printf("Saída registrada com sucesso!\n");
        remove(temp);
    } else {
        printf("Produto não encontrado!\n");
        remove(temp);
    }
}

void removerTemp()
{
    remove("temp.csv");
}

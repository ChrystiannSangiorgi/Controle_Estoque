#include <stdio.h>   // Biblioteca para entrada e saída (printf, scanf, fgets, etc)
#include <stdlib.h>  // Biblioteca padrão (malloc, free, exit, etc)
#include <string.h>  // Biblioteca para manipulação de strings
#include <ctype.h>   // Biblioteca para manipulação de caracteres (ex: toupper)
#define MAX 100      // Número máximo de produtos cadastrados

// Estrutura que representa um produto da loja
typedef struct {
    int id;                // Identificador único do produto
    char produto[50];      // Nome do produto
    char categoria[50];    // Categoria (Ex: Alimentos, Vestuário, Informática...)
    float preco;           // Preço do produto em reais
    int quantidade;        // Quantidade disponível em estoque
    char fornecedor[50];   // Nome do fornecedor
} Produto;

// Vetor para armazenar os produtos cadastrados
Produto lista[MAX];
int total = 0; // Contador de produtos cadastrados

// Função para salvar os produtos em um arquivo texto
void salvarArquivo() {
    FILE *f = fopen("loja7.txt", "w");  // Abre o arquivo para escrita
    for (int i = 0; i < total; i++) {
        fprintf(f, "%d|%s|%s|%.2f|%d|%s\n",
                lista[i].id,
                lista[i].produto,
                lista[i].categoria,
                lista[i].preco,
                lista[i].quantidade,
                lista[i].fornecedor);
    }
    fclose(f);
}

// Função para carregar dados do arquivo (caso já exista)
void carregarArquivo() {
    FILE *f = fopen("loja7.txt", "r");
    if (!f) return; // Se não existir, sai da função
    while (fscanf(f, "%d|%49[^|]|%49[^|]|%f|%d|%49[^\n]\n",
                  &lista[total].id,
                  lista[total].produto,
                  lista[total].categoria,
                  &lista[total].preco,
                  &lista[total].quantidade,
                  lista[total].fornecedor) == 6) {
        total++;
    }
    fclose(f);
}

// Gera um novo ID baseado no maior ID existente
int gerarID() {
    int maior = 0;
    for (int i = 0; i < total; i++)
        if (lista[i].id > maior)
            maior = lista[i].id;
    return maior + 1;
}

// Verifica se já existe um produto com o mesmo nome
int existeProduto(char *nome) {
    for (int i = 0; i < total; i++)
        if (strcasecmp(lista[i].produto, nome) == 0)
            return 1;
    return 0;
}

// Inserir novo produto
void inserir() {
    if (total >= MAX) {
        printf("Erro: Limite máximo de produtos cadastrados atingido (%d).\n", MAX);
        return;
    }

    Produto p;
    p.id = gerarID();

    printf("Produto: ");
    fgets(p.produto, 50, stdin);
    p.produto[strcspn(p.produto, "\n")] = 0;

    if (existeProduto(p.produto)) {
        printf("Produto já cadastrado.\n");
        return;
    }

    printf("Categoria: ");
    fgets(p.categoria, 50, stdin);
    p.categoria[strcspn(p.categoria, "\n")] = 0;

    printf("Preço (R$): ");
    char bufferPreco[20];
    fgets(bufferPreco, 20, stdin);
    char *virgula = strchr(bufferPreco, ','); // Procura a vírgula
    if (virgula) *virgula = '.'; // Se encontrou, substitui por ponto
    p.preco = atof(bufferPreco); // Converte string para float

    printf("Quantidade: ");
    char bufferQtd[20];
    fgets(bufferQtd, 20, stdin);
    p.quantidade = atoi(bufferQtd); // Converte string para int

    printf("Fornecedor: ");
    fgets(p.fornecedor, 50, stdin);
    p.fornecedor[strcspn(p.fornecedor, "\n")] = 0;

    lista[total++] = p;
    salvarArquivo();
    printf("Produto cadastrado com sucesso!\n");
}

// Listar todos os produtos
void listar() {
    printf("\n| ID | Produto            | Categoria         | Preço (R$) | Qtd | Fornecedor\n");
    printf("----------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++)
        printf("| %-2d | %-18s | %-17s | %-9.2f | %-3d | %-s\n",
               lista[i].id, lista[i].produto, lista[i].categoria,
               lista[i].preco, lista[i].quantidade, lista[i].fornecedor);
}

// Excluir produto por ID
void excluir() {
    int id;
    printf("ID para excluir: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < total; i++) {
        if (lista[i].id == id) {
            for (int j = i; j < total - 1; j++)
                lista[j] = lista[j + 1];
            total--;
            salvarArquivo();
            printf("Produto excluído.\n");
            return;
        }
    }
    printf("ID não encontrado.\n");
}

// Alterar produto por ID
void alterar() {
    int id;
    printf("ID para alterar: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < total; i++) {
        if (lista[i].id == id) {
            printf("Novo produto: ");
            fgets(lista[i].produto, 50, stdin);
            lista[i].produto[strcspn(lista[i].produto, "\n")] = 0;

            printf("Nova categoria: ");
            fgets(lista[i].categoria, 50, stdin);
            lista[i].categoria[strcspn(lista[i].categoria, "\n")] = 0;

            printf("Novo preço (R$): ");
            char bufferPreco[20];
            fgets(bufferPreco, 20, stdin);
            char *virgula = strchr(bufferPreco, ','); // Procura a vírgula
            if (virgula) *virgula = '.'; // Se encontrou, substitui por ponto
            lista[i].preco = atof(bufferPreco); // Converte string para float
            
            printf("Nova quantidade: ");
            char bufferQtd[20];
            fgets(bufferQtd, 20, stdin);
            lista[i].quantidade = atoi(bufferQtd); // Converte string para int

            printf("Novo fornecedor: ");
            fgets(lista[i].fornecedor, 50, stdin);
            lista[i].fornecedor[strcspn(lista[i].fornecedor, "\n")] = 0;

            salvarArquivo();
            printf("Produto alterado.\n");
            return;
        }
    }
    printf("ID não encontrado.\n");
}

// Buscar produto pelo nome
void buscarProduto() {
    char nome[50];
    printf("Buscar produto: ");
    fgets(nome, 50, stdin);
    nome[strcspn(nome, "\n")] = 0;

    for (int i = 0; i < total; i++) {
        if (strcasecmp(lista[i].produto, nome) == 0) {
            printf("| %-2d | %-18s | %-17s | %-9.2f | %-3d | %-s\n",
                   lista[i].id, lista[i].produto, lista[i].categoria,
                   lista[i].preco, lista[i].quantidade, lista[i].fornecedor);
        }
    }
}

// Buscar por categoria
void buscarCategoria() {
    char cat[50];
    printf("Buscar categoria: ");
    fgets(cat, 50, stdin);
    cat[strcspn(cat, "\n")] = 0;

    for (int i = 0; i < total; i++) {
        if (strcasecmp(lista[i].categoria, cat) == 0) {
            printf("| %-2d | %-18s | %-17s | %-9.2f | %-3d | %-s\n",
                   lista[i].id, lista[i].produto, lista[i].categoria,
                   lista[i].preco, lista[i].quantidade, lista[i].fornecedor);
        }
    }
}

// Ordenar produtos por nome (A-Z) 
void ordenarNomeAZ() {
    Produto temp;
    for (int i = 0; i < total - 1; i++)
        for (int j = 0; j < total - i - 1; j++)
            if (strcasecmp(lista[j].produto, lista[j + 1].produto) > 0) {
                temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
}

// Ordenar produtos por preço crescente
void ordenarPrecoAsc() {
    Produto temp;
    for (int i = 0; i < total - 1; i++)
        for (int j = 0; j < total - i - 1; j++)
            if (lista[j].preco > lista[j + 1].preco) {
                temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
}

// Ordenar produtos por preço decrescente
void ordenarPrecoDesc() {
    Produto temp;
    for (int i = 0; i < total - 1; i++)
        for (int j = 0; j < total - i - 1; j++)
            if (lista[j].preco < lista[j + 1].preco) {
                temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
}

// Função principal
int main() {
    int op;
    carregarArquivo(); // Carrega dados anteriores

    do {
        printf("\n===== MENU LOJA =====\n");
        printf("1. Inserir produto\n");
        printf("2. Listar produtos\n");
        printf("3. Alterar produto\n");
        printf("4. Excluir produto\n");
        printf("5. Buscar por nome\n");
        printf("6. Buscar por categoria\n");
        printf("7. Ordenar por nome (A-Z)\n");
        printf("8. Ordenar por preço (crescente)\n");
        printf("9. Ordenar por preço (decrescente)\n");
        printf("0. Sair\n");
        printf("Opção: ");
        scanf("%d", &op); // scanf para o menu é aceitável, pois é um número simples
        getchar();

        switch (op) {
            case 1: inserir(); break;
            case 2: listar(); break;
            case 3: alterar(); break;
            case 4: excluir(); break;
            case 5: buscarProduto(); break;
            case 6: buscarCategoria(); break;
            case 7: ordenarNomeAZ(); listar(); break;
            case 8: ordenarPrecoAsc(); listar(); break;
            case 9: ordenarPrecoDesc(); listar(); break;
        }
    } while (op != 0);

    return 0;
}

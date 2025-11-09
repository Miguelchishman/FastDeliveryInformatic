#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define ARQUIVO_USUARIOS "usuarios.txt"
#define ARQUIVO_PEDIDOS "pedidos.txt"
#define ARQUIVO_AVALIACOES "avaliacoes.txt"
#define TAM_MAX 50
#define NUM_PRODUTOS 20
#define MAX_ITENS_PEDIDO 20

typedef struct {
    char nome[50];
    char descricao[100];
    float preco;
} Produto;

typedef struct {
    char nome_produto[50];
    float preco;
} ItemPedido;

typedef struct {
    int id_pedido;
    char usuario[TAM_MAX];
    ItemPedido itens[MAX_ITENS_PEDIDO];
    int num_itens;
    float total;
} Pedido;

/* Produtos fixos do sistema */
Produto produtos[NUM_PRODUTOS] = {
    {"Notebook Dell", "Notebook Dell Inspiron 15 com 16GB RAM e SSD 512GB", 4899.90f},
    {"Mouse Logitech", "Mouse sem fio Logitech M170", 99.90f},
    {"Teclado Mecanico", "Teclado mecanico Redragon Kumara RGB", 299.90f},
    {"Monitor Samsung", "Monitor Samsung 24'' Full HD 75Hz", 849.90f},
    {"Headset HyperX", "Headset gamer HyperX Cloud Stinger", 399.90f},
    {"Impressora HP", "Impressora multifuncional HP DeskJet Ink Advantage", 499.90f},
    {"Cadeira Gamer", "Cadeira gamer ThunderX3 TGC12 com ajuste de altura", 1299.90f},
    {"HD Externo Seagate", "HD externo Seagate 2TB USB 3.0", 499.90f},
    {"SSD Kingston", "SSD Kingston A400 480GB SATA III", 259.90f},
    {"Pendrive SanDisk", "Pendrive SanDisk 64GB USB 3.0", 69.90f},
    {"Roteador TP-Link", "Roteador TP-Link Archer C6 AC1200 Dual Band", 299.90f},
    {"Webcam Logitech", "Webcam Logitech C270 HD", 219.90f},
    {"Microfone Fifine", "Microfone condensador Fifine K690 USB", 499.90f},
    {"Smartphone Samsung", "Samsung Galaxy A55 128GB 8GB RAM", 2199.90f},
    {"Tablet Lenovo", "Tablet Lenovo Tab M10 10.1'' 64GB", 999.90f},
    {"Smartwatch Amazfit", "Relogio inteligente Amazfit Bip 3 com GPS", 449.90f},
    {"Cabo HDMI", "Cabo HDMI 2.0 2 metros Ultra HD 4K", 49.90f},
    {"Carregador Anker", "Carregador rapido Anker PowerPort 20W USB-C", 149.90f},
    {"Caixa de Som JBL", "Caixa de som Bluetooth JBL Flip 6", 699.90f},
    {"Mochila para Notebook", "Mochila resistente a agua para notebook 15.6''", 189.90f}
};


/* ==========================================================
   Funções de Usuários
   ========================================================== */

/* Verifica se o usuário já está cadastrado */
int usuario_existe(const char *nome) {
    FILE *arquivo;
    char nome_lido[TAM_MAX], senha_lida[TAM_MAX];
    arquivo = fopen(ARQUIVO_USUARIOS, "r");
    if (arquivo == NULL) return 0;

    while (fscanf(arquivo, "%s %s", nome_lido, senha_lida) == 2) {
        if (strcmp(nome, nome_lido) == 0) {
            fclose(arquivo);
            return 1;
        }
    }
    fclose(arquivo);
    return 0;
}

/* Registra um novo usuário */
void registrar_usuario() {
    char nome[TAM_MAX], senha[TAM_MAX];
    FILE *arquivo;

    printf("Digite o nome de usuario: ");
    scanf("%s", nome);

    if (usuario_existe(nome)) {
        printf("Usuario ja cadastrado!\n");
        return;
    }

    printf("Digite a senha: ");
    scanf("%s", senha);

    arquivo = fopen(ARQUIVO_USUARIOS, "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    fprintf(arquivo, "%s %s\n", nome, senha);
    fclose(arquivo);
    printf("Usuario registrado com sucesso!\n");
}

/* ==========================================================
   Funções de Produtos
   ========================================================== */

/* Lista todos os produtos disponíveis */
void listar_todos_produtos() {
    int i;
    printf("\n=== Lista de Produtos ===\n");
    for (i = 0; i < NUM_PRODUTOS; i++) {
        printf("%d) %s - R$ %.2f\n   %s\n",
               i + 1, produtos[i].nome, produtos[i].preco, produtos[i].descricao);
    }
}


/* Gera o próximo ID de pedido */
int proximo_id_pedido() {
    FILE *f;
    int id, max_id = 0;
    char linha[512];
    f = fopen(ARQUIVO_PEDIDOS, "r");
    if (!f) return 1;

    while (fgets(linha, sizeof(linha), f)) {
        if (sscanf(linha, "%d;", &id) == 1) {
            if (id > max_id) max_id = id;
        }
    }
    fclose(f);
    return max_id + 1;
}

/* Salva os pedidos no arquivo */
void salvar_pedidos_em_arquivo(Pedido *pedidos, int total) {
    FILE *f;
    int i, j;
    f = fopen(ARQUIVO_PEDIDOS, "w");
    if (!f) return;

    for (i = 0; i < total; i++) {
        fprintf(f, "%d;%s;", pedidos[i].id_pedido, pedidos[i].usuario);
        for (j = 0; j < pedidos[i].num_itens; j++) {
            fprintf(f, "%s,%.2f", pedidos[i].itens[j].nome_produto, pedidos[i].itens[j].preco);
            if (j < pedidos[i].num_itens - 1) fprintf(f, "|");
        }
        fprintf(f, ";%.2f\n", pedidos[i].total);
    }

    fclose(f);
}

/* Carrega os pedidos do arquivo */
int carregar_pedidos(Pedido *pedidos) {
    FILE *f;
    char linha[512];
    char itens_str[300];
    int total = 0;

    f = fopen(ARQUIVO_PEDIDOS, "r");
    if (!f) return 0;

    while (fgets(linha, sizeof(linha), f)) {
        if (sscanf(linha, "%d;%[^;];%[^;];%f",
                   &pedidos[total].id_pedido, pedidos[total].usuario,
                   itens_str, &pedidos[total].total) == 4) {
            char *item = strtok(itens_str, "|");
            pedidos[total].num_itens = 0;
            while (item && pedidos[total].num_itens < MAX_ITENS_PEDIDO) {
                sscanf(item, "%[^,],%f",
                       pedidos[total].itens[pedidos[total].num_itens].nome_produto,
                       &pedidos[total].itens[pedidos[total].num_itens].preco);
                pedidos[total].num_itens++;
                item = strtok(NULL, "|");
            }
            total++;
        }
    }

    fclose(f);
    return total;
}

/* Cadastra um novo pedido */
void cadastrar_pedido(const char *usuario) {
    Pedido p;
    int escolha;
    FILE *f;
    p.id_pedido = proximo_id_pedido();
    strcpy(p.usuario, usuario);
    p.num_itens = 0;
    p.total = 0.0f;

    do {
        listar_todos_produtos();
        printf("\nDigite o numero do produto (0 para finalizar): ");
        scanf("%d", &escolha);

        if (escolha == 0) break;
        if (escolha < 1 || escolha > NUM_PRODUTOS) {
            printf("Opcao invalida!\n");
            continue;
        }

        strcpy(p.itens[p.num_itens].nome_produto, produtos[escolha - 1].nome);
        p.itens[p.num_itens].preco = produtos[escolha - 1].preco;
        p.total += produtos[escolha - 1].preco;
        p.num_itens++;

        printf("Produto '%s' adicionado. Total parcial: R$ %.2f\n",
               produtos[escolha - 1].nome, p.total);

    } while (p.num_itens < MAX_ITENS_PEDIDO);

    if (p.num_itens == 0) {
        printf("Nenhum produto adicionado. Pedido cancelado.\n");
        return;
    }

    f = fopen(ARQUIVO_PEDIDOS, "a");
    if (!f) {
        printf("Erro ao abrir arquivo de pedidos!\n");
        return;
    }

    fprintf(f, "%d;%s;", p.id_pedido, p.usuario);
    for (escolha = 0; escolha < p.num_itens; escolha++) {
        fprintf(f, "%s,%.2f", p.itens[escolha].nome_produto, p.itens[escolha].preco);
        if (escolha < p.num_itens - 1) fprintf(f, "|");
    }
    fprintf(f, ";%.2f\n", p.total);
    fclose(f);

    printf("Pedido #%d cadastrado com sucesso! Total: R$ %.2f\n",
           p.id_pedido, p.total);
}

/* Lista todos os pedidos do usuário */
void listar_pedidos(const char *usuario) {
    Pedido pedidos[100];
    int total, i, j;
    total = carregar_pedidos(pedidos);

    printf("\n=== Pedidos de %s ===\n", usuario);
    for (i = 0; i < total; i++) {
        if (strcmp(pedidos[i].usuario, usuario) == 0) {
            printf("\nPedido #%d:\n", pedidos[i].id_pedido);
            for (j = 0; j < pedidos[i].num_itens; j++) {
                printf(" - %s (R$ %.2f)\n",
                       pedidos[i].itens[j].nome_produto,
                       pedidos[i].itens[j].preco);
            }
            printf("Total: R$ %.2f\n", pedidos[i].total);
        }
    }
}

/* Edita um pedido existente */
void editar_pedido(const char *usuario) {
    Pedido pedidos[100];
    int total, i, j, escolha, opcao, novo_produto, remover;
    total = carregar_pedidos(pedidos);

    if (total == 0) {
        printf("Nenhum pedido encontrado.\n");
        return;
    }

    printf("\n=== Seus pedidos ===\n");
    for (i = 0; i < total; i++) {
        if (strcmp(pedidos[i].usuario, usuario) == 0)
            printf("%d) Pedido #%d (%.2f)\n", i + 1, pedidos[i].id_pedido, pedidos[i].total);
    }

    printf("Escolha o numero do pedido para editar: ");
    scanf("%d", &escolha);

    if (escolha < 1 || escolha > total) {
        printf("Opcao invalida!\n");
        return;
    }

    i = escolha - 1;
    if (strcmp(pedidos[i].usuario, usuario) != 0) {
        printf("Voce so pode editar seus proprios pedidos.\n");
        return;
    }

    do {
        printf("\n=== Editar Pedido #%d ===\n", pedidos[i].id_pedido);
        for (j = 0; j < pedidos[i].num_itens; j++)
            printf("%d) %s (R$ %.2f)\n", j + 1,
                   pedidos[i].itens[j].nome_produto,
                   pedidos[i].itens[j].preco);
        printf("Total atual: R$ %.2f\n", pedidos[i].total);

        printf("\n1 - Adicionar produto\n");
        printf("2 - Remover produto\n");
        printf("3 - Finalizar edicao\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            listar_todos_produtos();
            printf("Escolha o numero do produto para adicionar: ");
            scanf("%d", &novo_produto);

            if (novo_produto < 1 || novo_produto > NUM_PRODUTOS) {
                printf("Produto invalido.\n");
            } else if (pedidos[i].num_itens >= MAX_ITENS_PEDIDO) {
                printf("Limite de itens atingido.\n");
            } else {
                strcpy(pedidos[i].itens[pedidos[i].num_itens].nome_produto,
                       produtos[novo_produto - 1].nome);
                pedidos[i].itens[pedidos[i].num_itens].preco =
                    produtos[novo_produto - 1].preco;
                pedidos[i].num_itens++;
                pedidos[i].total += produtos[novo_produto - 1].preco;
                printf("Produto adicionado!\n");
            }
        } else if (opcao == 2) {
            if (pedidos[i].num_itens == 0) {
                printf("Nenhum produto para remover.\n");
                continue;
            }
            printf("Digite o numero do produto para remover: ");
            scanf("%d", &remover);
            if (remover < 1 || remover > pedidos[i].num_itens) {
                printf("Numero invalido.\n");
            } else {
                pedidos[i].total -= pedidos[i].itens[remover - 1].preco;
                for (j = remover - 1; j < pedidos[i].num_itens - 1; j++) {
                    pedidos[i].itens[j] = pedidos[i].itens[j + 1];
                }
                pedidos[i].num_itens--;
                printf("Produto removido.\n");
            }
        }
    } while (opcao != 3);

    salvar_pedidos_em_arquivo(pedidos, total);
    printf("Pedido atualizado com sucesso!\n");
}

/* Remove um pedido do usuário */
void remover_pedido(const char *usuario) {
    Pedido pedidos[100];
    int total = carregar_pedidos(pedidos);
    int i, escolha, novo_total = 0;

    if (total == 0) {
        printf("Nenhum pedido encontrado.\n");
        return;
    }

    printf("\n=== Seus pedidos ===\n");
    for (i = 0; i < total; i++) {
        if (strcmp(pedidos[i].usuario, usuario) == 0)
            printf("%d) Pedido #%d (Total R$ %.2f)\n", i + 1, pedidos[i].id_pedido, pedidos[i].total);
    }

    printf("Escolha o numero do pedido para remover: ");
    scanf("%d", &escolha);

    if (escolha < 1 || escolha > total) {
        printf("Opcao invalida!\n");
        return;
    }

    i = escolha - 1;
    if (strcmp(pedidos[i].usuario, usuario) != 0) {
        printf("Voce so pode remover seus proprios pedidos.\n");
        return;
    }

    for (int j = 0; j < total; j++) {
        if (j != i) {
            pedidos[novo_total++] = pedidos[j];
        }
    }

    salvar_pedidos_em_arquivo(pedidos, novo_total);
    printf("Pedido removido com sucesso!\n");
}

/* ==========================================================
   Função de Avaliação
   ========================================================== */

/* Permite o usuário avaliar um produto */
void avaliar_produto(const char *usuario) {
    int escolha;
    float nota;
    FILE *f;

    listar_todos_produtos();
    printf("\nDigite o numero do produto que deseja avaliar (0 para cancelar): ");
    scanf("%d", &escolha);

    if (escolha < 1 || escolha > NUM_PRODUTOS) {
        printf("Operacao cancelada.\n");
        return;
    }

    printf("Digite uma nota de 0 a 5: ");
    scanf("%f", &nota);

    if (nota < 0.0f || nota > 5.0f) {
        printf("Nota invalida. Deve estar entre 0 e 5.\n");
        return;
    }

    f = fopen(ARQUIVO_AVALIACOES, "a");
    if (!f) {
        printf("Erro ao abrir o arquivo de avaliacoes!\n");
        return;
    }

    fprintf(f, "%s;%s;%.1f\n", usuario, produtos[escolha - 1].nome, nota);
    fclose(f);

    printf("Avaliacao registrada com sucesso!\n");
}

/* ==========================================================
   Login e Menu
   ========================================================== */

/* Realiza login e exibe menu do usuário */
int login_usuario() {
    char nome[TAM_MAX], senha[TAM_MAX];
    char nome_lido[TAM_MAX], senha_lida[TAM_MAX];
    FILE *arquivo;
    int opcao;

    printf("Digite o nome de usuario: ");
    scanf("%s", nome);
    printf("Digite a senha: ");
    scanf("%s", senha);

    arquivo = fopen(ARQUIVO_USUARIOS, "r");
    if (!arquivo) {
        printf("Nenhum usuario cadastrado.\n");
        return 0;
    }

    while (fscanf(arquivo, "%s %s", nome_lido, senha_lida) == 2) {
        if (strcmp(nome, nome_lido) == 0 && strcmp(senha, senha_lida) == 0) {
            fclose(arquivo);
            printf("\nLogin bem sucedido! Bem-vindo ao FastDeliveryInfomatic, %s.\n", nome);

            do {
                printf("\n=== FastDeliveryInfomatic (%s) ===\n", nome);
                printf("1 - Listar produtos\n");
                printf("2 - Cadastrar pedido\n");
                printf("3 - Listar meus pedidos\n");
                printf("4 - Editar pedido\n");
                printf("5 - Remover pedido\n");
                printf("6 - Avaliar produto\n");
                printf("7 - Logout\n");
                printf("Escolha: ");
                scanf("%d", &opcao);

                switch (opcao) {
                    case 1: listar_todos_produtos(); break;
                    case 2: cadastrar_pedido(nome); break;
                    case 3: listar_pedidos(nome); break;
                    case 4: editar_pedido(nome); break;
                    case 5: remover_pedido(nome); break;
                    case 6: avaliar_produto(nome); break;
                    case 7: printf("Logout realizado.\n"); break;
                    default: printf("Opcao invalida!\n");
                }
            } while (opcao != 7);
            return 1;
        }
    }
    fclose(arquivo);
    printf("Usuario ou senha incorretos.\n");
    return 0;
}

/* ==========================================================
   Função Principal
   ========================================================== */

/* Exibe o menu principal do sistema */
int main() {
    int opcao;
    do {
        printf("\n=== FastDeliveryInfomatic ===\n");
        printf("1 - Registrar usuario\n");
        printf("2 - Fazer login\n");
        printf("3 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: registrar_usuario(); break;
            case 2: login_usuario(); break;
            case 3: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");

    } 
    } while (opcao != 3);
}
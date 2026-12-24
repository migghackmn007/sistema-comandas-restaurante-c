#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQ_COMANDAS "comandas.txt"
#define ARQ_PRODUTOS "produtos.txt"
#define ARQ_VENDAS   "historico_vendas.txt"
#define ARQ_TEMP     "temp.txt"
#define CAB_COMANDAS "numero_mesa,itens_consumidos,total_conta"
#define MAX_ITENS    150
#define MAX_NOME     40
#define MAX_MESAS    30
#define TAXA         0.10f      

enum { CONSULTAR, ATUALIZAR, FECHAR };   

typedef struct {                
    int   numero_mesa;
    char  itens_consumidos[MAX_ITENS];
    float total_conta;
} Comanda;

typedef struct {                
    int   codigo;
    char  nome[MAX_NOME];
    float preco;
} Produto;

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void garantir_arquivo(const char *nome, const char *cabecalho) {
    FILE *arq = fopen(nome, "a");      

    if (arq == NULL)
        return;
    fseek(arq, 0, SEEK_END);
    if (ftell(arq) == 0)               
        fprintf(arq, "%s\n", cabecalho);
    fclose(arq);
}

void pular_cabecalho(FILE *arq) {
    char linha[200];
    fgets(linha, sizeof(linha), arq);
}

void ler_texto(const char *msg, char *destino, int tam) {
    int i;
    do {
        printf("%s", msg);
        if (fgets(destino, tam, stdin) == NULL)
            exit(0);
        destino[strcspn(destino, "\n")] = '\0';
    } while (destino[0] == '\0');
    for (i = 0; destino[i] != '\0'; i++)
        if (destino[i] == ',')
            destino[i] = '-';
}

int ler_comanda(FILE *arq, Comanda *c) {
    return fscanf(arq, "%d,%149[^,],%f\n", &c->numero_mesa,
                  c->itens_consumidos, &c->total_conta) == 3;
}

void gravar_comanda(FILE *arq, Comanda *c) {
    fprintf(arq, "%d,%s,%.2f\n", c->numero_mesa, c->itens_consumidos,
            c->total_conta);
}

int buscar_produto(int codigo, Produto *p) {
    int achou = 0;
    FILE *arq = fopen(ARQ_PRODUTOS, "r");

    if (arq == NULL)
        return 0;
    pular_cabecalho(arq);
    while (!achou && fscanf(arq, "%d,%39[^,],%f\n", &p->codigo, p->nome,
                            &p->preco) == 3)
        if (p->codigo == codigo)
            achou = 1;
    fclose(arq);
    return achou;
}

void lancar_itens(Comanda *c) {
    Produto p;
    char desc[MAX_NOME + 20];
    int codigo, qtd;

    while (1) {
        printf("\nCódigo do produto (-1 = terminar): ");
        codigo = 0;
        scanf("%d", &codigo);
        limpar_buffer();
        if (codigo == -1)
            break;
        printf("\nQuantidade: ");
        qtd = 0;
        scanf("%d", &qtd);  limpar_buffer();
        if (qtd <= 0 || !buscar_produto(codigo, &p)) {
            printf("\nProduto não encontrado ou quantidade inválida.\n");
            continue;
        }
        snprintf(desc, sizeof(desc), "%dx %s", qtd, p.nome);
        if (strlen(c->itens_consumidos) + strlen(desc) + 4 >= MAX_ITENS) {
            printf("\nLimite de itens da comanda atingido.\n");
            break;
        }
        if (c->itens_consumidos[0] != '\0')
            strcat(c->itens_consumidos, " / ");
        strcat(c->itens_consumidos, desc);
        c->total_conta += p.preco * qtd;
        printf("\nLançado! Subtotal: R$ %.2f\n", c->total_conta);
    }
}

void abrir_lancar_comanda(void) {
    Comanda c, outra;
    int existe = 0;
    FILE *arq = fopen(ARQ_COMANDAS, "r");

    c.numero_mesa = 0;
    printf("\nNúmero da mesa: ");
    scanf("%d", &c.numero_mesa);
    limpar_buffer();
    if (arq != NULL) {                
        pular_cabecalho(arq);
        while (ler_comanda(arq, &outra))
            if (outra.numero_mesa == c.numero_mesa)
                existe = 1;
        fclose(arq);
    }
    if (c.numero_mesa < 1 || existe) {
        printf("\nMesa inválida ou já possui comanda aberta.\n");
        return;
    }
    c.itens_consumidos[0] = '\0';  c.total_conta = 0;
    lancar_itens(&c);               
    arq = fopen(ARQ_COMANDAS, "a");    
    if (c.itens_consumidos[0] == '\0' || arq == NULL) {
        printf("\nComanda nao aberta (nenhum item ou erro no arquivo).\n");
        if (arq) fclose(arq);
        return;
    }
    gravar_comanda(arq, &c);
    fclose(arq);
    printf("\nComanda da mesa %d aberta com sucesso!\n", c.numero_mesa);
}

void listar_mesas_ativas(void) {
    Comanda mesas[MAX_MESAS];
    int n = 0, i;
    FILE *arq = fopen(ARQ_COMANDAS, "r");

    if (arq == NULL)
        return;
    pular_cabecalho(arq);
    while (n < MAX_MESAS && ler_comanda(arq, &mesas[n]))
        n++;
    fclose(arq);
    printf("\n%-5s %-70s %s\n", "MESA", "ITENS", "SUBTOTAL");
    if (n == 0)
        printf("\nNenhuma mesa ativa.\n");
    for (i = 0; i < n; i++)
        printf("%-5d %-70s R$ %.2f\n", mesas[i].numero_mesa,
               mesas[i].itens_consumidos, mesas[i].total_conta);
}

void processar_mesa(int modo) {
    const char *formas[] = {"Dinheiro", "Cartão", "Pix"};
    int mesa = 0, achou = 0, forma;
    float taxa, total;
    Comanda c;
    FILE *vendas, *arq = fopen(ARQ_COMANDAS, "r");
    FILE *temp = fopen(ARQ_TEMP, "w");

    if (arq == NULL || temp == NULL) {
        printf("\nErro ao abrir os arquivos.\n");
        if (arq) fclose(arq);         
        if (temp) fclose(temp);
        return;
    }
    printf("\nNúmero da mesa: ");
    scanf("%d", &mesa);
    limpar_buffer();
    fprintf(temp, "%s\n", CAB_COMANDAS);
    pular_cabecalho(arq);
    while (ler_comanda(arq, &c)) {
        if (c.numero_mesa == mesa) {
            achou = 1;
            taxa = c.total_conta * TAXA;
            total = c.total_conta + taxa;
            printf("\n===== MESA %d =====\nItens:    %s\n", mesa,
                   c.itens_consumidos);
            printf("\nSubtotal: R$ %.2f\nTaxa 10%%: R$ %.2f\nTOTAL:    R$ %.2f\n",
                   c.total_conta, taxa, total);
            if (modo == ATUALIZAR)
                lancar_itens(&c);
            if (modo == FECHAR) {      
                do {
                    printf("\nPagamento (1-Dinheiro 2-Cartão 3-Pix): ");
                    forma = 0;
                    scanf("%d", &forma);
                    limpar_buffer();
                } while (forma < 1 || forma > 3);
                vendas = fopen(ARQ_VENDAS, "a");
                if (vendas != NULL) {
                    fprintf(vendas, "%.2f,%s\n", total, formas[forma - 1]);
                    fclose(vendas);
                }
                continue;
            }
        }
        gravar_comanda(temp, &c);
    }
    fclose(arq);  fclose(temp);
    if (achou && modo != CONSULTAR) {
        remove(ARQ_COMANDAS);
        rename(ARQ_TEMP, ARQ_COMANDAS);
    } else {
        remove(ARQ_TEMP);
    }
    if (!achou)
        printf("\nMesa %d não possui comanda aberta.\n", mesa);
}

void cadastrar_produto(void) {
    Produto p, outro;
    FILE *arq;

    p.codigo = 0;
    printf("\nCódigo do produto: ");
    scanf("%d", &p.codigo);
    limpar_buffer();
    if (p.codigo <= 0 || buscar_produto(p.codigo, &outro)) {
        printf("\nCódigo inválido ou já cadastrado.\n");
        return;
    }
    ler_texto("Nome do produto: ", p.nome, MAX_NOME);
    printf("\nPreço unitário (R$): ");
    p.preco = -1;
    scanf("%f", &p.preco);
    limpar_buffer();
    arq = fopen(ARQ_PRODUTOS, "a");
    if (p.preco < 0 || arq == NULL) {
        printf("Preço inválido ou erro no arquivo.\n");
        if (arq) fclose(arq);
        return;
    }
    fprintf(arq, "%d,%s,%.2f\n", p.codigo, p.nome, p.preco);
    fclose(arq);
    printf("\nProduto cadastrado com sucesso!\n");
}

int main(void) {
    int opcao;

    garantir_arquivo(ARQ_COMANDAS, CAB_COMANDAS);
    garantir_arquivo(ARQ_PRODUTOS, "codigo,nome,preco");
    garantir_arquivo(ARQ_VENDAS, "valor,pagamento");
    while (1) {                        
        printf("\n===== RESTAURANTE E COMANDAS =====\n\n");
        printf("1-Abrir comanda\n2-Listar mesas ativas\n3-Consultar mesa\n");
        printf("4-Adicionar consumo\n5-Fechar conta\n6-Cadastrar produto\n");
        printf("7-Sair\n\nSelecione uma opção: ");
        if (scanf("%d", &opcao) != 1)
            opcao = 0;                 
        limpar_buffer();
        switch (opcao) {
            case 1: abrir_lancar_comanda();       break;
            case 2: listar_mesas_ativas();        break;
            case 3: processar_mesa(CONSULTAR);    break;
            case 4: processar_mesa(ATUALIZAR);    break;
            case 5: processar_mesa(FECHAR);       break;
            case 6: cadastrar_produto();          break;
            case 7:
                printf("Encerrando o programa...\n");
                return 0;
            default: printf("Opçao inválida! Digite um número de 1 a 7.\n");
        }
    }
    return 0;
}

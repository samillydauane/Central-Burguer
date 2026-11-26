#include <stdio.h>

typedef struct {
    int id;
    char nome[50];
    int preco_centavos;
} Produto;

Produto produtos[] = {
    {1, "Central Classico", 2290},
    {2, "Central Bacon", 2790},
    {3, "Central Duplo", 2990},
    {4, "Central Cheddar", 2690},
    {5, "Central ESpecial", 3990},
    {6, "Central Vegetariano", 2590},
    {7, "Coca-Cola", 600},
    {8, "Guarana Antartica", 600},
    {9, "Fanta Laranja", 600},
    {10, "Agua Mineral", 300}
};

int main () {
    int total = sizeof(produtos) / sizeof(produtos[0]);

    int quantidades[10] = {0};
    int opcao;
    int quantidade;
    int continuar = 1;
    int valor_total = 0;

    while (continuar == 1) {
        printf("\n===== CARDAPIO CENTRAL BURGUER =====\n");
        for (int i = 0; i < total; i++) {
            printf("%d - %s: R$ %d,%02d\n",
                produtos[i].id,
                produtos[i].nome,
                produtos[i].preco_centavos / 100,
                produtos[i].preco_centavos % 100);

        }

        printf("\nEscolha o numero do produto: ");
        scanf("%d", &opcao);

        if (opcao < 1 || opcao > total) {
            printf("Opcao invalida!\n");
            continue;
        }

        printf("Digite a quantidade: ");
        scanf("%d", &quantidade);

        if (quantidade <= 0) {
            printf("Quantidade invalida!\n");
            continue;
        }

        quantidades[opcao - 1] += quantidade;

        printf("\nProduto adicionado ao carrinho!\n");

        printf("Deseja continuar comprando?\n");
        printf("1 - Sim\n");
        printf("0 - Nao\n");
        scanf("%d", &continuar);
        
    }

    printf("\n===== RESUMO DO PEDIDO =====\n");

    for(int i = 0; i < total; i++) {

        if (quantidades[i] > 0) {

            int subtotal = quantidades[i] * produtos[i].preco_centavos;

            valor_total += subtotal;

            printf("%s | Quantidade: %d | Subtotal: R$ %d,%02d\n",
            produtos[i].nome,
            quantidades[i],
            subtotal / 100,
            subtotal % 100);
    
        }
    }

    printf("\nTOTAL DO PEDIDO: R$ %d,%02d\n",
    valor_total / 100,
    valor_total % 100);
    

    return 0;
}
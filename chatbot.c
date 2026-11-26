#include <stdio.h>
#include <string.h>

void mostrarcardapio() {
    printf("O cardapio do Central Burguer e:\n");
    printf("1 - Coca-Cola\n");
    printf("2 - Guarana Antarctica\n");
    printf("3 - Fanta Laranja\n");
    printf("4 - Agua Mineral\n");
    printf("5 - Central Cheddar\n");
    printf("6 - Central Especial\n");
    printf("7 - Central Vegetariano\n");
    printf("8 - Central Bacon\n");
    printf("9 - Central Duplo\n");
    printf("10 - Central Classico\n");
}

void horariodeatendimento() {
    printf("Horario de atendimento:\n");
    printf("Segunda a sexta: 19h - 22h\n");
    printf("Sabado e domingo: 19h - 23h\n");
}

const char *responderchatbot(int opcao) {
    if (opcao == 1) {
        return "Para fazer seu pedido, escolha os produtos no cardapio e adicione ao carrinho.";
    }
    else if (opcao == 2) {
        return "Para consultar seu pedido, informe o numero do pedido.";
    }
    else if (opcao == 3) {
        return "Segunda a sexta: 19h - 22h. Sabado e domingo: 19h - 23h.";
    }
    else if (opcao == 4) {
        return "Obrigado por conversar com o Central Burguer! Ate logo!";
    }
    else {
        return "Opcao invalida. Escolha uma opcao de 1 a 4.";
    }
}
#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string.h>
#include <sqlite3.h>
#define TAMANHO_REQUISICAO 8192
const char *responderchatbot(int opcao);

typedef struct {
    int id;
    const char *nome;
    int preco_centavos;
} Produto;

Produto produtos[] = {
    {1, "Central Clássico", 2290},
    {2, "Central Bacon", 2790},
    {3, "Central Duplo", 2990},
    {4, "Central Cheddar", 2690},
    {5, "Central Especial", 3990},
    {6, "Central Vegetariano", 2590},
    {7, "Coca-Cola", 600},
    {8, "Guaraná Antarctica", 600},
    {9, "Fanta Laranja", 600},
    {10, "Água Mineral", 300}
};

const Produto *buscarProduto(int id) {
    for (int i = 0; i < 10; i++) {
        if (produtos[i].id == id) {
            return &produtos[i];
        }
    }

    return NULL;
}

int salvarPedido(sqlite3 *banco, int total_centavos) {
    sqlite3_stmt *comando;

    const char *sql =
        "INSERT INTO pedidos (total_centavos) VALUES (?);";

    int resultado = sqlite3_prepare_v2(
        banco, sql, -1, &comando, NULL
    );

    if (resultado != SQLITE_OK) {
        printf("Erro ao preparar pedido: %s\n", sqlite3_errmsg(banco));
        return 0;
    }

    sqlite3_bind_int(comando, 1, total_centavos);

    resultado = sqlite3_step(comando);

    sqlite3_finalize(comando);

    if (resultado != SQLITE_DONE) {
        printf("Erro ao salvar pedido: %s\n", sqlite3_errmsg(banco));
        return 0;
    }

   int pedido_id = (int)sqlite3_last_insert_rowid(banco);

printf("Pedido salvo! ID: %d\n", pedido_id);

return pedido_id;

}

int salvarItem(sqlite3 *banco, int pedido_id, const Produto *produto, int quantidade) {
    sqlite3_stmt *comando;

    const char *sql =
        "INSERT INTO itens_pedido "
        "(pedido_id, produto_id, nome, quantidade, preco_unitario_centavos) "
        "VALUES (?, ?, ?, ?, ?);";

    int resultado = sqlite3_prepare_v2(
        banco, sql, -1, &comando, NULL
    );

    if (resultado != SQLITE_OK) {
        printf("Erro ao preparar item: %s\n", sqlite3_errmsg(banco));
        return 0;
    }

    sqlite3_bind_int(comando, 1, pedido_id);
    sqlite3_bind_int(comando, 2, produto->id);
    sqlite3_bind_text(comando, 3, produto->nome, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(comando, 4, quantidade);
    sqlite3_bind_int(comando, 5, produto->preco_centavos);

    resultado = sqlite3_step(comando);

    sqlite3_finalize(comando);

    if (resultado != SQLITE_DONE) {
        printf("Erro ao salvar item: %s\n", sqlite3_errmsg(banco));
        return 0;
    }

    return 1;
}

int iniciarTransacao(sqlite3 *banco) {
    char *erro = NULL;

    int resultado = sqlite3_exec(
        banco, "BEGIN TRANSACTION;", NULL, NULL, &erro
    );

    if (resultado != SQLITE_OK) {
        printf("Erro ao iniciar transacao: %s\n", erro);
        sqlite3_free(erro);
        return 0;
    }

    return 1;
}

int confirmarTransacao(sqlite3 *banco) {
    int resultado = sqlite3_exec(banco, "COMMIT;", NULL, NULL, NULL);

    if (resultado != SQLITE_OK) {
        printf("Erro ao confirmar transacao: %s\n", sqlite3_errmsg(banco));
        return 0;
    }

    return 1;
}

void cancelarTransacao(sqlite3 *banco) {
    sqlite3_exec(banco, "ROLLBACK;", NULL, NULL, NULL);
}

int consultarPedido(sqlite3 *banco, int pedido_id, int *total_centavos) {
    sqlite3_stmt *comando = NULL;

    const char *sql =
        "SELECT total_centavos FROM pedidos WHERE id = ?;";

    if (pedido_id <= 0) {
        return 0;
    }

    int resultado = sqlite3_prepare_v2(
        banco, sql, -1, &comando, NULL
    );

    if (resultado != SQLITE_OK) {
        printf("Erro ao consultar pedido: %s\n", sqlite3_errmsg(banco));
        return 0;
    }

    sqlite3_bind_int(comando, 1, pedido_id);

    resultado = sqlite3_step(comando);

    if (resultado == SQLITE_ROW) {
        *total_centavos = sqlite3_column_int(comando, 0);
        sqlite3_finalize(comando);
        return 1;
    }

    sqlite3_finalize(comando);
    return 0;
}

void consultarItensPedido(sqlite3 *banco, int pedido_id,
                         char *mensagem, int tamanho) {

    sqlite3_stmt *comando = NULL;

    const char *sql =
        "SELECT nome, quantidade, preco_unitario_centavos "
        "FROM itens_pedido WHERE pedido_id = ?;";

    if (sqlite3_prepare_v2(banco, sql, -1, &comando, NULL) != SQLITE_OK) {
        printf("Erro ao consultar itens: %s\n", sqlite3_errmsg(banco));
        return;
    }

    sqlite3_bind_int(comando, 1, pedido_id);

    int usado = (int)strlen(mensagem);

    while (sqlite3_step(comando) == SQLITE_ROW) {

        const char *nome =
            (const char *)sqlite3_column_text(comando, 0);

        int quantidade = sqlite3_column_int(comando, 1);

        int preco = sqlite3_column_int(comando, 2);

        if (usado >= tamanho - 1) {
            break;
        }

        int escrito = snprintf(
            mensagem + usado,
            tamanho - usado,
            "%s - %d unidade(s) - R$ %.2f\n",
            nome ? nome : "Produto",
            quantidade,
            (preco * quantidade) / 100.0
        );

        if (escrito < 0) {
            break;
        }

        if (escrito >= tamanho - usado) {
            usado = tamanho - 1;
            break;
        }

        usado += escrito;
    }

    sqlite3_finalize(comando);
}

int main () {
    WSADATA dados;
    SOCKET servidor;
    struct sockaddr_in endereco;

    sqlite3 *banco;

int resultado = sqlite3_open("../central_burguer.db", &banco);

if (resultado != SQLITE_OK) {
    printf("Erro ao abrir banco: %s\n", sqlite3_errmsg(banco));
    sqlite3_close(banco);
    return 1;
}

printf("Banco de dados conectado com sucesso!\n");

sqlite3_stmt *verificacao;

int status = sqlite3_prepare_v2(
    banco,
    "SELECT name FROM sqlite_master WHERE type='table' AND name='pedidos';",
    -1,
    &verificacao,
    NULL
);

if (status != SQLITE_OK) {
    printf("Erro ao consultar banco: %s\n", sqlite3_errmsg(banco));
    sqlite3_close(banco);
    return 1;
}

if (sqlite3_step(verificacao) == SQLITE_ROW) {
    printf("Tabela pedidos encontrada!\n");
} else {
    printf("ERRO: tabela pedidos nao encontrada!\n");
}

sqlite3_finalize(verificacao);

    WSAStartup(MAKEWORD(2, 2), &dados);

    servidor = socket(AF_INET, SOCK_STREAM, 0);

    endereco.sin_family = AF_INET;
    endereco.sin_port = htons(8080);
    endereco.sin_addr.s_addr = INADDR_ANY;

    bind(servidor, (struct sockaddr*)&endereco, sizeof(endereco));

    listen(servidor, 5);

    printf("Central Burguer rodando na porta 8080!\n");

    while (1) {
        SOCKET cliente = accept(servidor, NULL, NULL);

        if (cliente != INVALID_SOCKET) {

             int pedido_salvo = 0;

            char requisicao[TAMANHO_REQUISICAO];

            int recebido = 0;
int tamanho_cabecalho = -1;
int tamanho_corpo = 0;
int leitura_completa = 0;

while (recebido < TAMANHO_REQUISICAO - 1) {
    int bytes = recv(
        cliente,
        requisicao + recebido,
        TAMANHO_REQUISICAO - 1 - recebido,
        0
    );

    if (bytes <= 0) {
        break;
    }

    recebido += bytes;
    requisicao[recebido] = '\0';

    char *separador = strstr(requisicao, "\r\n\r\n");

    if (separador != NULL) {
        tamanho_cabecalho = (int)(separador - requisicao) + 4;

        char *campo = strstr(requisicao, "Content-Length:");

        tamanho_corpo = 0;

        if (campo != NULL && campo < separador) {
            sscanf(campo, "Content-Length: %d", &tamanho_corpo);
        }

        if (tamanho_corpo >= 0 &&
            tamanho_corpo <= TAMANHO_REQUISICAO - tamanho_cabecalho - 1 &&
            recebido >= tamanho_cabecalho + tamanho_corpo) {
            leitura_completa = 1;
            break;
        }
    }
}

if (recebido > 0) {
    requisicao[recebido] = '\0';

    printf("Requisicao recebida:\n%s\n", requisicao);
}

          if (leitura_completa &&
    recebido > 0 &&
    strncmp(requisicao, "POST /pedidos ", 14) == 0) {
    printf("Um pedido foi enviado pelo site!\n");

    char *corpo = strstr(requisicao, "\r\n\r\n");

    if (corpo != NULL) {
        corpo += 4;

       int id, quantidade;
int total_centavos = 0;

const Produto *produtos_pedido[10];
int quantidades_pedido[10];
int quantidade_itens = 0;
int pedido_valido = 1;

char *item = strtok(corpo, ",");

        while (item != NULL) {
           char extra;

if (sscanf(item, " %d:%d %c", &id, &quantidade, &extra) == 2) {
    const Produto *produto = buscarProduto(id);

               if (produto != NULL && quantidade > 0 &&
    quantidade <= 100 && quantidade_itens < 10) {

    int subtotal = produto->preco_centavos * quantidade;
    total_centavos += subtotal;

    produtos_pedido[quantidade_itens] = produto;
    quantidades_pedido[quantidade_itens] = quantidade;
    quantidade_itens++;

    printf("Produto: %s | Quantidade: %d | Subtotal: R$ %.2f\n",
           produto->nome,
           quantidade,
           subtotal / 100.0);

} else {
    pedido_valido = 0;
    printf("Produto ou quantidade invalida!\n");
}
            }

            else {
    pedido_valido = 0;
    printf("Formato de item invalido!\n");
}

            item = strtok(NULL, ",");
        }


        printf("TOTAL DO PEDIDO: R$ %.2f\n", total_centavos / 100.0);

        if (pedido_valido && quantidade_itens > 0 && total_centavos > 0) {

    if (iniciarTransacao(banco)) {

        int pedido_id = salvarPedido(banco, total_centavos);
        int salvamento_ok = (pedido_id > 0);

        for (int i = 0; i < quantidade_itens && salvamento_ok; i++) {
            if (!salvarItem(
                banco,
                pedido_id,
                produtos_pedido[i],
                quantidades_pedido[i]
            )) {
                salvamento_ok = 0;
            }
        }

       if (salvamento_ok && confirmarTransacao(banco)) {
    pedido_salvo = 1;
    printf("PEDIDO COMPLETO SALVO NO SQLITE!\n");
}
        
        else {
            cancelarTransacao(banco);
            printf("Erro: pedido nao foi salvo.\n");
        }
    }

} else {
    printf("Pedido invalido. Nada foi salvo.\n");
}
    }
}

const char *resposta;

char resposta_chatbot[2048];

char resposta_consulta[2048];
int opcao_chatbot;
int numero_consulta = 0;
int total_consulta = 0;

if (leitura_completa &&
    sscanf(requisicao, "GET /consultar-pedido?id=%d", &numero_consulta) == 1) {

    if (consultarPedido(banco, numero_consulta, &total_consulta)) {
        snprintf(
            resposta_consulta,
            sizeof(resposta_consulta),
            "HTTP/1.1 200 OK\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Connection: close\r\n"
            "\r\n"
           "Pedido numero %d encontrado!\n\n"
"Produtos:\n",
numero_consulta

        );

        consultarItensPedido(
    banco,
    numero_consulta,
    resposta_consulta,
    sizeof(resposta_consulta)
);

int usado = (int)strlen(resposta_consulta);

if (usado < sizeof(resposta_consulta)) {
    snprintf(
        resposta_consulta + usado,
        sizeof(resposta_consulta) - usado,
        "\nTotal: R$ %.2f",
        total_consulta / 100.0
    );
}

    } else {
        snprintf(
            resposta_consulta,
            sizeof(resposta_consulta),
            "HTTP/1.1 404 Not Found\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Connection: close\r\n"
            "\r\n"
            "Pedido nao encontrado."
        );
    }

    resposta = resposta_consulta;
}
else



if (leitura_completa &&
    sscanf(requisicao, "GET /chatbot?opcao=%d", &opcao_chatbot) == 1 &&
    opcao_chatbot >= 1 && opcao_chatbot <= 4) {

    const char *mensagem = responderchatbot(opcao_chatbot);

    snprintf(
        resposta_chatbot,
        sizeof(resposta_chatbot),
        "HTTP/1.1 200 OK\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Content-Type: text/plain; charset=utf-8\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        mensagem
    );

    resposta = resposta_chatbot;
}
else

if (pedido_salvo) {
    resposta =
        "HTTP/1.1 200 OK\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Content-Type: text/plain; charset=utf-8\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Pedido salvo com sucesso!";
} else {
    resposta =
        "HTTP/1.1 400 Bad Request\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Content-Type: text/plain; charset=utf-8\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Pedido nao foi salvo.";
}

            printf("Uma conexao foi recebida!\n");

          int enviado = send(cliente, resposta, (int)strlen(resposta), 0);

            if (enviado == SOCKET_ERROR) {
                printf("Erro ao enviar resposta:%d\n", WSAGetLastError());
            } else {
                printf("Resposta enviada ao navegador!\n");

                printf("Bytes enviados: %d\n", enviado);
                printf("Tamanho da resposta: %d\n",(int)strlen(resposta));
            }

            closesocket(cliente);
        }
    }

    closesocket(servidor);
    WSACleanup();

    return 0;
}
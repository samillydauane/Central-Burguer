import sqlite3
from pathlib import Path

caminho = Path(__file__).resolve().parent.parent / "central_burguer.db"

conexao = sqlite3.connect(caminho)
cursor = conexao.cursor()

for tabela in ["pedidos", "itens_pedido"]:
    print(f"\nTabela: {tabela}")

    cursor.execute(f"PRAGMA table_info({tabela})")

    for coluna in cursor.fetchall():
        print(coluna)

conexao.close()
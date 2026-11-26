import sqlite3

conexao = sqlite3.connect("central_burguer.db")

cursor = conexao.cursor()

cursor.execute("""
CREATE TABLE IF NOT EXISTS pedidos (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    data_hora DATETIME DEFAULT CURRENT_TIMESTAMP,
    total_centavos INTEGER NOT NULL
)
""")

cursor.execute("""
CREATE TABLE IF NOT EXISTS itens_pedido (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    pedido_id INTEGER NOT NULL,
    produto_id INTEGER NOT NULL,
    nome TEXT NOT NULL,
    quantidade INTEGER NOT NULL,
    preco_unitario_centavos INTEGER NOT NULL,
    FOREIGN KEY (pedido_id) REFERENCES pedidos(id)
)
""")

conexao.commit()
cursor.execute("""
SELECT name FROM sqlite_master
WHERE type='table'
""")

print("Tabelas criadas:", cursor.fetchall())
conexao.close()

print("Banco de dados Central Burguer criado com sucesso!")
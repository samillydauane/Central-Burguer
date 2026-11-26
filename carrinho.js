console.log("JavaScript carregado!");
const painel =
document.getElementById("painel-carrinho");

document.getElementById("abrir-carrinho").onclick = function() {
    painel.style.display = "block";
};

document.getElementById("fechar-carrinho").onclick = function() {
    painel.style.display = "none";
};

const carrinho = [];
const produtos = [
    { id: 1, nome: "Central Clássico", preco: 22.90 },
    { id: 2, nome: "Central Bacon", preco: 27.90 },
    { id: 3, nome: "Central Duplo", preco: 29.90 },
    { id: 4, nome: "Central Cheddar", preco: 26.90 },
    { id: 5, nome: "Central Especial", preco: 39.90 },
    { id: 6, nome: "Central Vegetariano", preco: 25.90 },
    { id: 7, nome: "Coca-Cola", preco: 6.00 },
    { id: 8, nome: "Guaraná Antarctica", preco: 6.00 },
    { id: 9, nome: "Fanta Laranja", preco: 6.00 },
    { id: 10, nome: "Água Mineral", preco: 3.00 }

];

function adicionarCarrinho(id, botao) {
    const produto = produtos.find(item => item.id === id);

    const existente = carrinho.find(item => item.id === id);

    if (existente) {
        existente.quantidade++;
    } else {
        carrinho.push({ ...produto,quantidade: 1});
    }

    animarCarrinho(botao);
    atualizarCarrinho();
}

function animarCarrinho(botao) {
    const origem =
    botao.getBoundingClientRect();
    const destino =
    document.getElementById("abrir-carrinho").getBoundingClientRect();

    const hamburguer =
    document.createElement("div");
    hamburguer.textContent = "🍔";

    hamburguer.style.position = "fixed";
    hamburguer.style.left = origem.left + origem.width / 2 + "px"
    hamburguer.style.top = origem.top + "px";
    hamburguer.style.fontSize = "28px";
    hamburguer.style.zIndex = "9999"
    hamburguer.style.pointerEvents = "none"

    document.body.appendChild(hamburguer);
    hamburguer.animate([
        {
            transform: "translate(0,0)scale(1)",
            opacity: 1

        },
        {
            transform: `translate(${destino.left - origem.left}px, ${destino.top - origem.top}px)scale(0.3)`,
            opacity: 0
        }
    ], {
        duration: 700,
        easing: "ease-in"
    
    }).onfinish = function() {
        hamburguer.remove();
    };
}

function atualizarCarrinho() {
    const itens =
    document.getElementById("itens-carrinho");

    itens.innerHTML = "";
    carrinho.forEach(produto => { 

    itens.innerHTML += `
    <div class="item-carrinho">
    <strong>${produto.nome}</strong>
    <div class="controles-carrinho">
    <button
    onclick="alterarQuantidade(${produto.id}, -1)">-</button>
    <span>${produto.quantidade}x</span>
    <button onclick="alterarQuantidade(${produto.id}, 1)">+</button>
    <strong>R$ ${(produto.preco * produto.quantidade).toFixed(2).replace(".",",")}</strong>
    </div>
    </div>

    `;

});

    const total = carrinho.reduce((soma,produto) => soma + (produto.preco * produto.quantidade), 0);

    document.getElementById("total-carrinho").textContent =
    "R$" + total.toFixed(2).replace(".",",");

    const quantidadeTotal = carrinho.reduce((soma, produto) => soma + produto.quantidade, 0);

    document.getElementById("contador-carrinho").textContent = quantidadeTotal;
}

function alterarQuantidade(id,valor) {
    const produto = carrinho.find(item => item.id === id);

    produto.quantidade += valor;

    if (produto.quantidade <= 0){
        carrinho.splice(carrinho.indexOf(produto), 1);
    }

    atualizarCarrinho();
}

document.getElementById("voltar-topo").onclick = function() {
    window.scrollTo({
        top: 0,
        behavior: "smooth"
    });
};

document.getElementById("finalizar-pedido").onclick = async function() {
    if (carrinho.length === 0) {
        alert("Seu carrinho está vazio!");
        return;
    }

    const pedido = carrinho.map(produto =>
        `${produto.id}:${produto.quantidade}`
    ).join(",");

    try {
        const resposta = await fetch("http://localhost:8080/pedidos", {
            method: "POST",
            headers: {
                "Content-Type": "text/plain"
            },
            body: pedido
        });

        if (!resposta.ok) {
            throw new Error("Erro ao enviar pedido");
        }

        alert("Pedido enviado ao servidor!");
    } catch (erro) {
        alert("Não foi possível conectar ao servidor.");
        console.error(erro);
    }
};
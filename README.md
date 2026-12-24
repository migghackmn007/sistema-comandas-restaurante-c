# sistema-comandas-restaurante-c
Sistema de gerenciamento de comandas e vendas para restaurantes em C com cálculo de taxa de serviço e persistência de dados.

# 🍽️ Sistema de Gestão de Comandas e Restaurante em C

Projeto desenvolvido **individualmente** em linguagem C durante o curso no **SENAI**, arquitetado e programado do zero para automatizar o atendimento de mesas, o controle de consumo e o fechamento de caixa em restaurantes.

## 🚀 Funcionalidades Principais

O sistema funciona via terminal com um menu interativo completo que gerencia todo o fluxo do estabelecimento:

* **Catálogo de Produtos:** Cadastro de itens com código único, descrição e preço unitário, com bloqueio de códigos duplicados.
* **Abertura e Lançamento de Comandas:** Associação de pedidos por número de mesa (até 30 mesas), validando se a mesa já está ocupada e somando os subtotais automaticamente.
* **Gestão de Mesas Ativas:** Painel de visualização rápida listando todas as mesas abertas, os itens consumidos em cada uma e o valor parcial da conta.
* **Consulta e Atualização de Consumo:** Permite verificar o extrato detalhado de uma mesa específica ou adicionar novos pedidos a uma comanda já em andamento.
* **Fechamento de Conta e Caixa:** Calcula automaticamente a taxa de serviço (10%), registra a forma de pagamento (`Dinheiro`, `Cartão` ou `Pix`), libera a mesa e salva a venda no histórico financeiro.

## 🛠️ Tecnologias e Conceitos Aplicados

* **Linguagem C** (`stdio.h`, `stdlib.h`, `string.h`)
* **Arquitetura e Desenvolvimento Individual:** Planejamento completo das regras de negócio, fluxo de menus e tratamento de erros.
* **Persistência em Arquivos CSV/TXT:** Criação automática de cabeçalhos e manipulação segura de registros nos arquivos `comandas.txt`, `produtos.txt` e `historico_vendas.txt` (utilizando arquivo temporário para atualizações e exclusões).
* **Enums e Structs:** Organização modular dos estados de operação (`CONSULTAR`, `ATUALIZAR`, `FECHAR`) e das entidades `Comanda` e `Produto`.
* **Tratamento de Entrada e Strings:** Limpeza de buffer, leitura segura com `fgets` e sanitização de caracteres para evitar quebra na formatação dos arquivos.

## 💻 Como Executar

1. Baixe o arquivo `sistema_comandas_restaurante.c`.
2. Compile o código usando um compilador C (como o GCC) ou execute diretamente no [OnlineGDB](https://onlinegdb.com):
   ```bash
   gcc sistema_comandas_restaurante.c -o restaurante
   ./restaurante
   ```

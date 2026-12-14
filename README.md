# Projeto de POO em C++ – Farmácia Bem-Estar

Projeto da disciplina de Programação Orientada a Objetos. Autor: Caio Paiva, 3º período de Ciência de Dados e Inteligência Artificial (UFPB).

## O tema

A Farmácia Bem-Estar é uma farmácia de bairro que anotava o estoque num caderno. O sistema guarda os medicamentos com nome, princípio ativo, quantidade, preço, lote e validade. Dá para cadastrar, buscar, remover, repor e ver o valor total do estoque, e ele não aceita dois medicamentos com o mesmo nome.

Cada tipo de medicamento sai de um jeito diferente. O isento (MIP) sai sem receita, o de tarja vermelha só sai com receita e o controlado só sai com receita, que fica retida e é escriturada. Os controlados ficam num armário separado, e todo pedido de dispensação passa por uma conferência que pode recusar o pedido e dizer o motivo. O projeto continua o sistema que fiz na Unidade I.

## Como compilar e rodar

Precisa de CMake 3.16 ou mais novo, compilador com C++17 e make. Para a interface gráfica, precisa também do Qt 6 (Widgets).

```bash
make            # configura e compila o terminal (app) e a janela (app_gui)
make roda       # compila e roda a demonstração no terminal
make janela     # compila e abre a janela
make verifica   # compila com -Werror, roda e confere se a última linha é vivos=0
make limpa      # apaga a pasta build/
```

Sem o Qt, dá para desligar a interface gráfica:

```bash
make verifica GUI=OFF
```

Ou direto pelo CMake:

```bash
cmake -S . -B build -DFARMACIA_GUI=OFF
cmake --build build
./build/app
```

## Classes

| Classe | Papel | Herança |
|---|---|---|
| `Produto` | Classe abstrata com os dados de todo medicamento; monta a ficha e repõe estoque (`+=`) | Base |
| `Escrituravel` | Interface para escriturar as saídas com receita retida | Interface pura, sem atributos |
| `MedicamentoIsento` | Sai sem receita | Pública de `Produto` e de `ContadorDeInstancias<MedicamentoIsento>`, `final` |
| `MedicamentoSobPrescricao` | Tarja vermelha, sai só com receita | Pública de `Produto` e de `ContadorDeInstancias<MedicamentoSobPrescricao>`, `final` |
| `MedicamentoControlado` | Sai só com receita, que fica retida e é escriturada | Múltipla: `Produto`, `Escrituravel` e `ContadorDeInstancias<MedicamentoControlado>`, `final` |
| `Acervo<T>` | Template: guarda medicamentos do tipo `T` e é dono deles. `Estoque` é `Acervo<Produto>` e `ArmarioDeControlados` é `Acervo<MedicamentoControlado>` | Privada de `std::vector<std::unique_ptr<T>>` |
| `ContadorDeInstancias<T>` | Template CRTP: conta `vivos` e `criados` de cada concreta | Base protegida, sem `virtual` |
| `ErroFarmacia`, `PedidoRecusado`, `MedicamentoIndisponivel` | Exceções da farmácia | `ErroFarmacia` deriva de `std::runtime_error`; as outras duas derivam dela |
| `Balcao` | Interface do balcão de atendimento: mostra o estoque, a dispensação e a recusa. O terminal e a janela implementam | Interface pura |
| `JanelaFarmacia` | A janela em Qt (pasta `gui/`), que conversa com o núcleo | Pública de `QWidget` (primeiro) e de `Balcao` |

O `include/poo/contrato.hpp` tem os `static_assert` que conferem essa hierarquia quando compila. As respostas sobre as escolhas, as mensagens do compilador e o registro do uso de assistente de IA estão no [DECISAO.md](DECISAO.md).

## Saída do `make roda`

```
=== 1. o acervo polimorfico ===
  Cadastrar Dipirona de novo (nome repetido): RECUSADO
  Dipirona x20, sem receita: OK
  Losartana x30, sem receita: RECUSADO
  Losartana x30, receita REC-010: OK
  Clonazepam x2, receita B1-778: OK
  Clonazepam x500, receita B1-779: RECUSADO
  - Dipirona     | Dipirona sodica      | Qtd: 80   | R$ 4.50 | Lote DP2026A (val. 12/2027) | Tarja livre (MIP) | venda sem receita
  - Losartana    | Losartana potassica  | Qtd: 50   | R$ 9.75 | Lote LS2026C (val. 08/2028) | Tarja vermelha | venda com receita (sem retencao)
  - Clonazepam   | Clonazepam           | Qtd: 28   | R$ 18.40 | Lote CZ2026F (val. 06/2028) | Tarja preta | receita retida, 2 un. escriturada(s)
  Balanco: 3 medicamento(s), valor R$ 1362.70, sem escrituracao

=== 2. os operadores ===
  operator<< : Losartana    | Losartana potassica  | Qtd: 50   | R$ 9.75 | Lote LS2026C (val. 08/2028) | Tarja vermelha | venda com receita (sem retencao)
  operator+= : Losartana += 50 -> Qtd 100

=== 3. os contadores ===
  dentro do escopo: MedicamentoIsento vivos=1 criados=2
  dentro do escopo: MedicamentoSobPrescricao vivos=1 criados=1
  dentro do escopo: MedicamentoControlado vivos=1 criados=1
  depois do escopo: MedicamentoIsento vivos=0 criados=2
  depois do escopo: MedicamentoSobPrescricao vivos=0 criados=1
  depois do escopo: MedicamentoControlado vivos=0 criados=1

=== 4. os templates ===
  Estoque geral (Acervo<Produto>):
  - Dipirona     | Dipirona sodica      | Qtd: 100  | R$ 4.50 | Lote DP2026A (val. 12/2027) | Tarja livre (MIP) | venda sem receita
  - Paracetamol  | Paracetamol          | Qtd: 120  | R$ 5.20 | Lote PC2026E (val. 10/2027) | Tarja livre (MIP) | venda sem receita
  - Losartana    | Losartana potassica  | Qtd: 80   | R$ 9.75 | Lote LS2026C (val. 08/2028) | Tarja vermelha | venda com receita (sem retencao)
  Balanco: 3 medicamento(s), valor R$ 1854.00, sem escrituracao
  Armario de controlados (Acervo<MedicamentoControlado>):
  - Clonazepam   | Clonazepam           | Qtd: 27   | R$ 18.40 | Lote CZ2026F (val. 06/2028) | Tarja preta | receita retida, 3 un. escriturada(s)
  - Amoxicilina  | Amoxicilina          | Qtd: 40   | R$ 22.90 | Lote AM2026B (val. 03/2027) | Tarja vermelha | receita retida, 0 un. escriturada(s)
  Balanco: 2 medicamento(s), valor R$ 1412.80, 3 un. escriturada(s) no SNGPC
  CRTP, um contador por tipo:
  dentro do escopo: MedicamentoIsento vivos=2 criados=4
  dentro do escopo: MedicamentoSobPrescricao vivos=1 criados=2
  dentro do escopo: MedicamentoControlado vivos=2 criados=3

=== 5. os erros ===
  variant (interpretarPedido):
  Dipirona x10, sem receita -> OK: 10 un. de Dipirona
  Omeprazol x1, sem receita -> RECUSADO: medicamento nao cadastrado no estoque
  Paracetamol x0, sem receita -> RECUSADO: quantidade invalida
  Losartana x500, receita REC-020 -> RECUSADO: estoque insuficiente
  Losartana x10, sem receita -> RECUSADO: medicamento exige receita e ela nao foi apresentada
  optional (ultimaReceita):
  Clonazepam -> B1-901
  Amoxicilina -> nenhuma receita retida (nullopt)
  o par, com a mesma entrada (Losartana x10, sem receita):
  interpretarPedido responde: medicamento exige receita e ela nao foi apresentada
  exigirPedido lanca PedidoRecusado: pedido recusado: medicamento exige receita e ela nao foi apresentada
vivos=0
```
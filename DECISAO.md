# Decisões do projeto

## 1. Por que a base é abstrata?

Porque não dá para dispensar um "produto" sem saber que tipo de medicamento ele é. O isento sai sem receita, o de tarja vermelha precisa de receita e o controlado precisa de receita e ainda tem que ser escriturado. Por isso deixei `dispensar()`, `tarja()` e `condicaoDeVenda()` como puras. Se `dispensar()` tivesse um corpo padrão, tipo liberar sem receita, um medicamento novo que eu esquecesse de sobrescrever ia ser vendido sem receita e o compilador não ia reclamar. Sendo pura, ele nem compila.

## 2. Por que cada herança é da forma que é?

Pública: todo medicamento é um produto do estoque, então os três podem ser usados onde o estoque espera um `Produto`.

Múltipla: o controlado é um produto e também tem a obrigação de escriturar as saídas com receita retida. Por isso herda de `Produto` e de `Escrituravel`. Como a interface não tem atributos, nada fica repetido.

Privada: o estoque usa um vector por dentro, mas não deveria ser mexido como um vector qualquer. Só deixei `size` e `empty`. Não deixei `push_back`, `insert` e `emplace_back`, porque aí daria para colocar um medicamento repetido sem passar pelo `adicionar()`. Não deixei `operator[]`, `at`, `front`, `back`, `begin` e `end`, porque daria para trocar ou tirar um medicamento do estoque sem controle. Não deixei `erase`, `clear` e `pop_back`, porque na farmácia o medicamento sai pelo nome, com `remover()`. E `resize`, `reserve` e `capacity` não fazem sentido para a farmácia.

## 3. Quem é dono de quê?

O `Estoque` é dono dos medicamentos, e isso aparece no tipo, porque ele guarda `std::unique_ptr<Produto>`. Quando um medicamento é removido ou quando o estoque acaba no fim do escopo, o `unique_ptr` apaga o medicamento. Como o destrutor é virtual, roda o destrutor da classe certa, e é por isso que o `vivos` chega a zero. Os `Produto*` que o `main` pega com `buscar()` só servem para acessar, eles não apagam nada. Cada medicamento é dono dos seus próprios dados, e o controlado também é dono da lista de receitas retidas.

## 4. Por que cada operador é membro ou livre?

O `operator<<` é livre porque do lado esquerdo fica o `cout`, que é um `ostream`, e essa classe não é minha. O `operator+=` é membro do `Produto` porque do lado esquerdo fica o próprio medicamento que está sendo reposto. Ele aumenta a quantidade e devolve o próprio objeto, igual ao `+=` de um `int`.

# Unidade III

## 5. Por que a sua classe virou um template?

Os medicamentos controlados precisam ficar num armário separado e trancado, e esse armário faz as mesmas coisas que o estoque: adicionar sem repetir nome, buscar, remover e somar o valor. Sem template, eu teria uma segunda classe igual ao `Estoque`, só trocando `Produto` por `MedicamentoControlado`. E se eu usasse o `Estoque` de `Produto` para o armário, o `buscar()` ia devolver `Produto*` e eu precisaria de `dynamic_cast` para ver a escrituração. Com `Acervo<T>`, o armário é `Acervo<MedicamentoControlado>` e o `buscar()` já devolve `MedicamentoControlado*`. O contador `vivos`/`criados` também estava escrito três vezes, uma em cada concreta, e agora está escrito uma vez só no `ContadorDeInstancias<T>`.

## 6. Qual a razão de domínio de cada restrição?

`is_base_of_v<Produto, T>`: o acervo busca pelo nome e soma quantidade vezes preço. Um `Acervo<Escrituravel>` ou `Acervo<std::string>` seria um armário de qualquer coisa, que não tem nome de medicamento nem preço.

`has_virtual_destructor_v<T>`: o acervo destrói os medicamentos pelo tipo `T`. Se `T` fosse uma base sem destrutor virtual, ao remover um medicamento o destrutor da classe concreta não ia rodar, o `vivos` dela não ia diminuir e a contagem de medicamentos ficaria errada.

## 7. Por que cada operação de erro tem a forma que tem?

`optional` em `ultimaReceita()`: um controlado que ainda não foi vendido não tem receita retida. Quem pergunta (numa fiscalização, por exemplo) segue normalmente, só não tem nada para mostrar.

`variant` em `interpretarPedido()`: o balconista precisa do motivo para saber o que fazer. Se falta receita, ele pede a receita. Se o estoque não dá, ele oferece menos. Se o medicamento não está cadastrado, ele oferece outro. Se a quantidade é inválida, ele corrige o pedido.

Exceção em `exigirPedido()`: essa função promete devolver uma dispensação pronta, e quem chama vai entregar o medicamento logo depois. Se o pedido não serve, não tem como continuar ali, então o erro sobe para quem pode tratar. Por isso a mesma entrada (Losartana sem receita) gera uma resposta numa função e uma exceção na outra.

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?

O `ContadorDeInstancias` não é um tipo de medicamento. Ninguém guarda nem apaga um medicamento por um ponteiro para o contador, ele só serve para contar. Por isso não precisa de destrutor virtual, e cada medicamento não paga o custo da tabela virtual por causa dele. O construtor e o destrutor são protegidos para que ninguém crie um contador sozinho nem apague um medicamento por um ponteiro para o contador: ele só existe como parte de um medicamento.

## O que o compilador disse

Mensagens copiadas do meu terminal (MSYS2 UCRT64, comando `make`). Depois de cada quebra eu desfiz a mudança.

### Quebra 1: instanciar o `Acervo` com um `T` proibido

Acrescentei no `main.cpp` a linha `poo::Acervo<poo::Escrituravel> teste;`.

```
In file included from C:/Users/monte/Projeto-POO/include/poo/Estoque.hpp:4,
                 from C:/Users/monte/Projeto-POO/include/poo/contrato.hpp:5,
                 from C:/Users/monte/Projeto-POO/src/main.cpp:3:
C:/Users/monte/Projeto-POO/include/poo/Acervo.hpp: In instantiation of 'class poo::Acervo<poo::Escrituravel>':
C:/Users/monte/Projeto-POO/src/main.cpp:154:36:   required from here
  154 |     poo::Acervo<poo::Escrituravel> teste;
      |                                    ^~~~~
C:/Users/monte/Projeto-POO/include/poo/Acervo.hpp:22:24: error: static assertion failed: Acervo<T>: T tem de ser um Produto, porque o acervo busca pelo nome e soma quantidade x preco de cada medicamento
   22 |     static_assert(std::is_base_of_v<Produto, T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~
In file included from C:/Users/monte/Projeto-POO/include/poo/contrato.hpp:4:
  • 'poo::Produto' is not a base of 'poo::Escrituravel'
    C:/Users/monte/Projeto-POO/include/poo/Escrituravel.hpp:8:7:
        8 | class Escrituravel {
          |       ^~~~~~~~~~~~
```

Disparou o `static_assert(std::is_base_of_v<Produto, T>, ...)`. O segundo (destrutor virtual) não disparou, porque `Escrituravel` tem destrutor virtual.

### Quebra 2: trocar `if constexpr` por `if` no `Acervo::balanco()`

```
In file included from C:/Users/monte/Projeto-POO/include/poo/Estoque.hpp:4,
                 from C:/Users/monte/Projeto-POO/include/poo/contrato.hpp:5,
                 from C:/Users/monte/Projeto-POO/src/main.cpp:3:
C:/Users/monte/Projeto-POO/include/poo/Acervo.hpp: In instantiation of 'std::string poo::Acervo<T>::balanco() const [with T = poo::Produto; std::string = std::__cxx11::basic_string<char>]':
C:/Users/monte/Projeto-POO/include/poo/Acervo.hpp:93:46:   required from 'std::ostream& poo::operator<<(std::ostream&, const Acervo<Produto>&)'
   93 |         return os << "  Balanco: " << acervo.balanco();
      |                                       ~~~~~~~^~~~~~~
C:/Users/monte/Projeto-POO/src/main.cpp:85:22:   required from here
   85 |         std::cout << estoque << '\n';
      |                      ^~~~~~~
C:/Users/monte/Projeto-POO/include/poo/Acervo.hpp:80:35: error: 'class poo::Produto' has no member named 'totalEscriturado'
   80 |                 escriturado += p->totalEscriturado();
      |                                ~~~^~~~~~~~~~~~~~~~
```

O ramo da escrituração (`p->totalEscriturado()`) deixou de valer para `T = Produto`, ou seja, para o `Estoque`. Para `T = MedicamentoControlado`, o armário, ele continua valendo. Com `if constexpr` esse ramo nem é compilado para o `Estoque`.

### Quebra 3: um motivo novo no `MotivoRecusa` sem tratar no `switch`

Acrescentei `ReceitaVencida` no `enum class MotivoRecusa`.

```
C:/Users/monte/Projeto-POO/src/Atendimento.cpp: In function 'poo::Dispensacao poo::exigirPedido(const Estoque&, const std::string&, int, const std::string&)':
C:/Users/monte/Projeto-POO/src/Atendimento.cpp:33:12: error: enumeration value 'ReceitaVencida' not handled in switch [-Werror=switch]
   33 |     switch (motivo) {
      |            ^
cc1plus.exe: all warnings being treated as errors
```

O aviso é o `[-Wswitch]`, que o portão transforma em erro. O `make` parou no primeiro arquivo, mas o `switch` do `descrever()` no `Erros.cpp` daria o mesmo aviso.

## Uso de assistente de IA

Todo o código foi lido, compilado e testado por mim com `make verifica` antes de cada commit. 

| Data | Etapa | Para que usei |
|---|---|---|
| 23/11/2026 | Unidade II, Bloco A (R1 a R3) | Montar a estrutura de pastas, o `.gitignore`, o `CMakeLists.txt` com a biblioteca separada e o portão `-Werror`
| 03/12/2026 | Unidade III (T1 a T4, E1 a E4) | Transformar o `Estoque` no template `Acervo<T>`, as exceções|

#ifndef POO_ATENDIMENTO_HPP
#define POO_ATENDIMENTO_HPP

#include "poo/Erros.hpp"
#include "poo/Estoque.hpp"
#include "poo/Produto.hpp"

#include <string>
#include <variant>

namespace poo {

struct Dispensacao {
    Produto* produto;
    int quantidade;
    std::string receita;
};

std::variant<Dispensacao, MotivoRecusa> interpretarPedido(const Estoque& estoque,
                                                          const std::string& nome,
                                                          int quantidade,
                                                          const std::string& receita);

Dispensacao exigirPedido(const Estoque& estoque, const std::string& nome, int quantidade,
                         const std::string& receita);

} 

#endif 
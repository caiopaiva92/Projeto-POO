#ifndef POO_BALCAO_HPP
#define POO_BALCAO_HPP

#include "poo/Atendimento.hpp"
#include "poo/Erros.hpp"
#include "poo/Estoque.hpp"

#include <string>

namespace poo {

class Balcao {
public:
    virtual ~Balcao() = default;

    virtual void mostrarEstoque(const Estoque& estoque) = 0;
    virtual void mostrarDispensacao(const Dispensacao& dispensacao) = 0;
    virtual void mostrarRecusa(MotivoRecusa motivo) = 0;
};

void conferirPedido(Balcao& balcao, const Estoque& estoque, const std::string& nome,
                    int quantidade, const std::string& receita);

}

#endif

#ifndef POO_MEDICAMENTOSOBPRESCRICAO_HPP
#define POO_MEDICAMENTOSOBPRESCRICAO_HPP

#include "poo/ContadorDeInstancias.hpp"
#include "poo/Produto.hpp"

#include <string>

namespace poo {

class MedicamentoSobPrescricao final
    : public Produto,
      public ContadorDeInstancias<MedicamentoSobPrescricao> {
public:
    MedicamentoSobPrescricao(std::string nome, std::string principioAtivo, int quantidade,
                             double preco, std::string lote, std::string validade);

    bool dispensar(int qtd, const std::string& receita) override;
    std::string tarja() const override;
    std::string condicaoDeVenda() const override;
    bool exigeReceita() const override;
};

} 

#endif 
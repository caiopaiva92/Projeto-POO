#include "poo/MedicamentoSobPrescricao.hpp"

#include <utility>

namespace poo {

MedicamentoSobPrescricao::MedicamentoSobPrescricao(std::string nome,
                                                   std::string principioAtivo,
                                                   int quantidade, double preco,
                                                   std::string lote, std::string validade)
    : Produto(std::move(nome), std::move(principioAtivo), quantidade, preco,
              std::move(lote), std::move(validade)) {}

bool MedicamentoSobPrescricao::dispensar(int qtd, const std::string& receita) {
    if (receita.empty()) {
        return false;  
    }
    return retirar(qtd);
}

std::string MedicamentoSobPrescricao::tarja() const {
    return "vermelha";
}

std::string MedicamentoSobPrescricao::condicaoDeVenda() const {
    return "venda com receita (sem retencao)";
}

bool MedicamentoSobPrescricao::exigeReceita() const {
    return true;
}

} 
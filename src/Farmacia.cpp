#include "poo/Farmacia.hpp"

#include "poo/MedicamentoControlado.hpp"
#include "poo/MedicamentoIsento.hpp"
#include "poo/MedicamentoSobPrescricao.hpp"

#include <memory>

namespace poo {

void abastecer(Estoque& estoque) {
    estoque.adicionar(std::make_unique<MedicamentoIsento>(
        "Dipirona", "Dipirona sodica", 100, 4.50, "DP2026A", "12/2027"));
    estoque.adicionar(std::make_unique<MedicamentoIsento>(
        "Paracetamol", "Paracetamol", 120, 5.20, "PC2026E", "10/2027"));
    estoque.adicionar(std::make_unique<MedicamentoSobPrescricao>(
        "Losartana", "Losartana potassica", 80, 9.75, "LS2026C", "08/2028"));
}

int medicamentosVivos() {
    return MedicamentoIsento::vivos + MedicamentoSobPrescricao::vivos +
           MedicamentoControlado::vivos;
}

}

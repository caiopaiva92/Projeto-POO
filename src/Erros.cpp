#include "poo/Erros.hpp"

namespace poo {

std::string_view descrever(MotivoRecusa motivo) {
    switch (motivo) {
        case MotivoRecusa::MedicamentoNaoCadastrado:
            return "medicamento nao cadastrado no estoque";
        case MotivoRecusa::QuantidadeInvalida:
            return "quantidade invalida";
        case MotivoRecusa::EstoqueInsuficiente:
            return "estoque insuficiente";
        case MotivoRecusa::ReceitaAusente:
            return "medicamento exige receita e ela nao foi apresentada";
    }
    return "?";
}

ErroFarmacia::ErroFarmacia(const std::string& mensagem) : std::runtime_error(mensagem) {}

PedidoRecusado::PedidoRecusado(MotivoRecusa motivoRecusa)
    : ErroFarmacia("pedido recusado: " + std::string(descrever(motivoRecusa))),
      motivo_(motivoRecusa) {}

MotivoRecusa PedidoRecusado::motivo() const noexcept {
    return motivo_;
}

MedicamentoIndisponivel::MedicamentoIndisponivel(MotivoRecusa motivoRecusa,
                                                 int unidadesDisponiveis)
    : ErroFarmacia("medicamento indisponivel: " + std::string(descrever(motivoRecusa)) +
                   " (disponivel: " + std::to_string(unidadesDisponiveis) + " un.)"),
      motivo_(motivoRecusa),
      disponivel_(unidadesDisponiveis) {}

MotivoRecusa MedicamentoIndisponivel::motivo() const noexcept {
    return motivo_;
}

int MedicamentoIndisponivel::disponivel() const noexcept {
    return disponivel_;
}

} 
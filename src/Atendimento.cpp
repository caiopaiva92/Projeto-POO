#include "poo/Atendimento.hpp"

namespace poo {

std::variant<Dispensacao, MotivoRecusa> interpretarPedido(const Estoque& estoque,
                                                          const std::string& nome,
                                                          int quantidade,
                                                          const std::string& receita) {
    Produto* produto = estoque.buscar(nome);
    if (produto == nullptr) {
        return MotivoRecusa::MedicamentoNaoCadastrado;
    }
    if (quantidade <= 0) {
        return MotivoRecusa::QuantidadeInvalida;
    }
    if (quantidade > produto->getQuantidade()) {
        return MotivoRecusa::EstoqueInsuficiente;
    }
    if (produto->exigeReceita() && receita.empty()) {
        return MotivoRecusa::ReceitaAusente;
    }
    return Dispensacao{produto, quantidade, receita};
}

Dispensacao exigirPedido(const Estoque& estoque, const std::string& nome, int quantidade,
                         const std::string& receita) {
    auto resposta = interpretarPedido(estoque, nome, quantidade, receita);
    if (auto* dispensacao = std::get_if<Dispensacao>(&resposta)) {
        return *dispensacao;
    }

    const MotivoRecusa motivo = std::get<MotivoRecusa>(resposta);
    switch (motivo) {
        case MotivoRecusa::MedicamentoNaoCadastrado:
        case MotivoRecusa::EstoqueInsuficiente: {
            const Produto* produto = estoque.buscar(nome);
            throw MedicamentoIndisponivel(motivo, produto ? produto->getQuantidade() : 0);
        }
        case MotivoRecusa::QuantidadeInvalida:
        case MotivoRecusa::ReceitaAusente:
            throw PedidoRecusado(motivo);
    }
    throw PedidoRecusado(motivo);
}

} 
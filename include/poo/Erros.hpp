#ifndef POO_ERROS_HPP
#define POO_ERROS_HPP

#include <stdexcept>
#include <string>
#include <string_view>

namespace poo {

enum class MotivoRecusa {
    MedicamentoNaoCadastrado,
    QuantidadeInvalida,
    EstoqueInsuficiente,
    ReceitaAusente,
};

std::string_view descrever(MotivoRecusa motivo);

class ErroFarmacia : public std::runtime_error {
public:
    explicit ErroFarmacia(const std::string& mensagem);
};

class PedidoRecusado final : public ErroFarmacia {
public:
    explicit PedidoRecusado(MotivoRecusa motivoRecusa);
    MotivoRecusa motivo() const noexcept;

private:
    MotivoRecusa motivo_;
};

class MedicamentoIndisponivel final : public ErroFarmacia {
public:
    MedicamentoIndisponivel(MotivoRecusa motivoRecusa, int unidadesDisponiveis);
    MotivoRecusa motivo() const noexcept;
    int disponivel() const noexcept;

private:
    MotivoRecusa motivo_;
    int disponivel_;
};

} 

#endif 
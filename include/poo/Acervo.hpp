#ifndef POO_ACERVO_HPP
#define POO_ACERVO_HPP

#include "poo/Escrituravel.hpp"
#include "poo/Produto.hpp"

#include <algorithm>
#include <iomanip>
#include <memory>
#include <ostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace poo {

template <typename T>
class Acervo : private std::vector<std::unique_ptr<T>> {
    // T2 - Restricoes na definicao
    static_assert(std::is_base_of_v<Produto, T>,
                  "Acervo<T>: T tem de ser um Produto, porque o acervo busca pelo nome "
                  "e soma quantidade x preco de cada medicamento");
    static_assert(std::has_virtual_destructor_v<T>,
                  "Acervo<T>: T tem de ter destrutor virtual, porque o acervo destroi "
                  "os medicamentos pelo tipo T e o destrutor da classe concreta precisa rodar");

    using Base = std::vector<std::unique_ptr<T>>;

public:
    
    using Base::size;
    using Base::empty;

    bool adicionar(std::unique_ptr<T> item) {
        if (!item || buscar(item->getNome()) != nullptr) {
            return false;
        }
        this->push_back(std::move(item));
        return true;
    }

    bool remover(const std::string& nome) {
        auto it = std::find_if(this->begin(), this->end(),
                               [&nome](const std::unique_ptr<T>& p) {
                                   return p->getNome() == nome;
                               });
        if (it == this->end()) {
            return false;
        }
        this->erase(it);  
        return true;
    }

    T* buscar(const std::string& nome) const {
        for (const auto& p : *this) {
            if (p->getNome() == nome) {
                return p.get();
            }
        }
        return nullptr;
    }

    template <typename Funcao>
    void paraCada(Funcao funcao) const {
        for (const auto& p : *this) {
            funcao(static_cast<const T&>(*p));
        }
    }

    double valorTotal() const {
        double total = 0.0;
        for (const auto& p : *this) {
            total += p->valorEmEstoque();
        }
        return total;
    }

    std::string balanco() const {
        std::ostringstream os;
        os << this->size() << " medicamento(s), valor R$ " << std::fixed
           << std::setprecision(2) << valorTotal();
        if constexpr (std::is_base_of_v<Escrituravel, T>) {
            int escriturado = 0;
            for (const auto& p : *this) {
                escriturado += p->totalEscriturado();
            }
            os << ", " << escriturado << " un. escriturada(s) no SNGPC";
        } else {
            os << ", sem escrituracao";
        }
        return os.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Acervo& acervo) {
        for (const auto& p : acervo) {
            os << "  - " << *p << '\n';
        }
        return os << "  Balanco: " << acervo.balanco();
    }
};

} 

#endif 
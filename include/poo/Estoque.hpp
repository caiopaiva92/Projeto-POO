#ifndef POO_ESTOQUE_HPP
#define POO_ESTOQUE_HPP

#include "poo/Acervo.hpp"
#include "poo/MedicamentoControlado.hpp"
#include "poo/Produto.hpp"

namespace poo {

using Estoque = Acervo<Produto>;
using ArmarioDeControlados = Acervo<MedicamentoControlado>;

} 

#endif 
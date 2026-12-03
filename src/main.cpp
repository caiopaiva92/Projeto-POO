// Farmacia Bem-Estar - demonstracao do sistema de estoque.

#include "poo/contrato.hpp"

#include "poo/Atendimento.hpp"
#include "poo/Erros.hpp"
#include "poo/Estoque.hpp"
#include "poo/MedicamentoControlado.hpp"
#include "poo/MedicamentoIsento.hpp"
#include "poo/MedicamentoSobPrescricao.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <variant>

using poo::ArmarioDeControlados;
using poo::Dispensacao;
using poo::Estoque;
using poo::MedicamentoControlado;
using poo::MedicamentoIsento;
using poo::MedicamentoSobPrescricao;
using poo::MotivoRecusa;
using poo::Produto;

namespace {

void mostrar(const char* acao, bool ok) {
    std::cout << "  " << acao << ": " << (ok ? "OK" : "RECUSADO") << '\n';
}

int totalVivos() {
    return MedicamentoIsento::vivos + MedicamentoSobPrescricao::vivos +
           MedicamentoControlado::vivos;
}

void mostrarContadores(const char* momento) {
    std::cout << "  " << momento << ": MedicamentoIsento vivos=" << MedicamentoIsento::vivos
              << " criados=" << MedicamentoIsento::criados << '\n'
              << "  " << momento
              << ": MedicamentoSobPrescricao vivos=" << MedicamentoSobPrescricao::vivos
              << " criados=" << MedicamentoSobPrescricao::criados << '\n'
              << "  " << momento
              << ": MedicamentoControlado vivos=" << MedicamentoControlado::vivos
              << " criados=" << MedicamentoControlado::criados << '\n';
}

void mostrarPedido(const Estoque& estoque, const char* rotulo, const std::string& nome,
                   int quantidade, const std::string& receita) {
    auto resposta = poo::interpretarPedido(estoque, nome, quantidade, receita);
    std::cout << "  " << rotulo << " -> ";
    if (const auto* ok = std::get_if<Dispensacao>(&resposta)) {
        std::cout << "OK: " << ok->quantidade << " un. de " << ok->produto->getNome() << '\n';
    } else {
        std::cout << "RECUSADO: " << poo::descrever(std::get<MotivoRecusa>(resposta)) << '\n';
    }
}

} 

int main() {
    {
        Estoque estoque;

        std::cout << "=== 1. o acervo polimorfico ===\n";
        estoque.adicionar(std::make_unique<MedicamentoIsento>(
            "Dipirona", "Dipirona sodica", 100, 4.50, "DP2026A", "12/2027"));
        estoque.adicionar(std::make_unique<MedicamentoSobPrescricao>(
            "Losartana", "Losartana potassica", 80, 9.75, "LS2026C", "08/2028"));
        estoque.adicionar(std::make_unique<MedicamentoControlado>(
            "Clonazepam", "Clonazepam", 30, 18.40, "CZ2026F", "06/2028", "preta"));
        mostrar("Cadastrar Dipirona de novo (nome repetido)",
                estoque.adicionar(std::make_unique<MedicamentoIsento>(
                    "Dipirona", "Dipirona sodica", 10, 4.50, "DP2026X", "01/2028")));

        Produto* dipirona = estoque.buscar("Dipirona");
        Produto* losartana = estoque.buscar("Losartana");
        Produto* clonazepam = estoque.buscar("Clonazepam");

        mostrar("Dipirona x20, sem receita", dipirona->dispensar(20, ""));
        mostrar("Losartana x30, sem receita", losartana->dispensar(30, ""));
        mostrar("Losartana x30, receita REC-010", losartana->dispensar(30, "REC-010"));
        mostrar("Clonazepam x2, receita B1-778", clonazepam->dispensar(2, "B1-778"));
        mostrar("Clonazepam x500, receita B1-779", clonazepam->dispensar(500, "B1-779"));
        std::cout << estoque << '\n';

        std::cout << "\n=== 2. os operadores ===\n";
        std::cout << "  operator<< : " << *losartana << '\n';
        *losartana += 50;
        std::cout << "  operator+= : Losartana += 50 -> Qtd " << losartana->getQuantidade()
                  << '\n';

        std::cout << "\n=== 3. os contadores ===\n";
        mostrarContadores("dentro do escopo");
    }
    mostrarContadores("depois do escopo");

    {
        std::cout << "\n=== 4. os templates ===\n";
        Estoque estoque;
        estoque.adicionar(std::make_unique<MedicamentoIsento>(
            "Dipirona", "Dipirona sodica", 100, 4.50, "DP2026A", "12/2027"));
        estoque.adicionar(std::make_unique<MedicamentoIsento>(
            "Paracetamol", "Paracetamol", 120, 5.20, "PC2026E", "10/2027"));
        estoque.adicionar(std::make_unique<MedicamentoSobPrescricao>(
            "Losartana", "Losartana potassica", 80, 9.75, "LS2026C", "08/2028"));

        ArmarioDeControlados armario;
        armario.adicionar(std::make_unique<MedicamentoControlado>(
            "Clonazepam", "Clonazepam", 30, 18.40, "CZ2026F", "06/2028", "preta"));
        armario.adicionar(std::make_unique<MedicamentoControlado>(
            "Amoxicilina", "Amoxicilina", 40, 22.90, "AM2026B", "03/2027", "vermelha"));

        MedicamentoControlado* clonazepam = armario.buscar("Clonazepam");
        clonazepam->dispensar(3, "B1-901");

        std::cout << "  Estoque geral (Acervo<Produto>):\n" << estoque << '\n';
        std::cout << "  Armario de controlados (Acervo<MedicamentoControlado>):\n"
                  << armario << '\n';
        std::cout << "  CRTP, um contador por tipo:\n";
        mostrarContadores("dentro do escopo");

        std::cout << "\n=== 5. os erros ===\n";
        std::cout << "  variant (interpretarPedido):\n";
        mostrarPedido(estoque, "Dipirona x10, sem receita", "Dipirona", 10, "");
        mostrarPedido(estoque, "Omeprazol x1, sem receita", "Omeprazol", 1, "");
        mostrarPedido(estoque, "Paracetamol x0, sem receita", "Paracetamol", 0, "");
        mostrarPedido(estoque, "Losartana x500, receita REC-020", "Losartana", 500, "REC-020");
        mostrarPedido(estoque, "Losartana x10, sem receita", "Losartana", 10, "");

        std::cout << "  optional (ultimaReceita):\n";
        for (const char* nome : {"Clonazepam", "Amoxicilina"}) {
            auto receita = armario.buscar(nome)->ultimaReceita();
            std::cout << "  " << nome << " -> "
                      << (receita ? *receita : std::string("nenhuma receita retida (nullopt)"))
                      << '\n';
        }

        std::cout << "  o par, com a mesma entrada (Losartana x10, sem receita):\n";
        auto resposta = poo::interpretarPedido(estoque, "Losartana", 10, "");
        if (const auto* motivo = std::get_if<MotivoRecusa>(&resposta)) {
            std::cout << "  interpretarPedido responde: " << poo::descrever(*motivo) << '\n';
        }
        try {
            poo::exigirPedido(estoque, "Losartana", 10, "");
            std::cout << "  exigirPedido devolveu a dispensacao\n";
        } catch (const poo::PedidoRecusado& e) {
            std::cout << "  exigirPedido lanca PedidoRecusado: " << e.what() << '\n';
        } catch (const poo::MedicamentoIndisponivel& e) {
            std::cout << "  exigirPedido lanca MedicamentoIndisponivel: " << e.what() << '\n';
        }
    }

    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
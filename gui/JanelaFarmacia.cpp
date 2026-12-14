#include "JanelaFarmacia.hpp"

#include "poo/Atendimento.hpp"
#include "poo/Erros.hpp"
#include "poo/Produto.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include <string>

namespace {

QString paraQString(std::string_view texto) {
    return QString::fromStdString(std::string(texto));
}

}

JanelaFarmacia::JanelaFarmacia(poo::Estoque& estoque, QWidget* pai)
    : QWidget(pai),
      estoque_(estoque),
      campoNome_(new QLineEdit(this)),
      campoQuantidade_(new QLineEdit(this)),
      campoReceita_(new QLineEdit(this)),
      botaoConferir_(new QPushButton("Conferir pedido", this)),
      botaoDispensar_(new QPushButton("Dispensar", this)),
      lista_(new QListWidget(this)),
      status_(new QLabel("Escolha um medicamento e confira o pedido.", this)) {
    setWindowTitle("Farmacia Bem-Estar");
    resize(900, 420);

    campoNome_->setPlaceholderText("Dipirona");
    campoQuantidade_->setPlaceholderText("10");
    campoReceita_->setPlaceholderText("vazio se nao tiver receita");

    auto* linhaCampos = new QHBoxLayout;
    linhaCampos->addWidget(new QLabel("Medicamento:", this));
    linhaCampos->addWidget(campoNome_);
    linhaCampos->addWidget(new QLabel("Quantidade:", this));
    linhaCampos->addWidget(campoQuantidade_);
    linhaCampos->addWidget(new QLabel("Receita:", this));
    linhaCampos->addWidget(campoReceita_);

    auto* linhaBotoes = new QHBoxLayout;
    linhaBotoes->addWidget(botaoConferir_);
    linhaBotoes->addWidget(botaoDispensar_);
    linhaBotoes->addStretch();

    auto* principal = new QVBoxLayout(this);
    principal->addWidget(new QLabel("Estoque da Farmacia Bem-Estar", this));
    principal->addWidget(lista_);
    principal->addLayout(linhaCampos);
    principal->addLayout(linhaBotoes);
    principal->addWidget(status_);

    connect(botaoConferir_, &QPushButton::clicked, this, &JanelaFarmacia::conferir);
    connect(botaoDispensar_, &QPushButton::clicked, this, &JanelaFarmacia::dispensar);
    connect(lista_, &QListWidget::itemClicked, this, &JanelaFarmacia::escolherItem);

    mostrarEstoque(estoque_);
}

void JanelaFarmacia::mostrarEstoque(const poo::Estoque& estoque) {
    lista_->clear();
    estoque.paraCada([this](const poo::Produto& produto) {
        auto* item = new QListWidgetItem(QString::fromStdString(produto.ficha()), lista_);
        item->setData(Qt::UserRole, QString::fromStdString(produto.getNome()));
    });
}

void JanelaFarmacia::mostrarDispensacao(const poo::Dispensacao& dispensacao) {
    status_->setText(QString("OK: %1 un. de %2")
                         .arg(dispensacao.quantidade)
                         .arg(QString::fromStdString(dispensacao.produto->getNome())));
}

void JanelaFarmacia::mostrarRecusa(poo::MotivoRecusa motivo) {
    status_->setText("RECUSADO: " + paraQString(poo::descrever(motivo)));
}

int JanelaFarmacia::lerQuantidade() const {
    bool ok = false;
    int quantidade = campoQuantidade_->text().toInt(&ok);
    if (!ok) {
        return 0;
    }
    return quantidade;
}

void JanelaFarmacia::conferir() {
    poo::conferirPedido(*this, estoque_, campoNome_->text().toStdString(), lerQuantidade(),
                        campoReceita_->text().toStdString());
}

void JanelaFarmacia::dispensar() {
    std::string nome = campoNome_->text().toStdString();
    std::string receita = campoReceita_->text().toStdString();
    try {
        poo::Dispensacao dispensacao =
            poo::exigirPedido(estoque_, nome, lerQuantidade(), receita);
        dispensacao.produto->dispensar(dispensacao.quantidade, dispensacao.receita);
        mostrarDispensacao(dispensacao);
        mostrarEstoque(estoque_);
    } catch (const poo::MedicamentoIndisponivel& erro) {
        QMessageBox::warning(this, "Medicamento indisponivel",
                             QString("%1\n\nDisponivel no estoque: %2 un.")
                                 .arg(erro.what())
                                 .arg(erro.disponivel()));
    } catch (const poo::PedidoRecusado& erro) {
        QMessageBox::warning(this, "Pedido recusado", erro.what());
    }
}

void JanelaFarmacia::escolherItem(QListWidgetItem* item) {
    campoNome_->setText(item->data(Qt::UserRole).toString());
}
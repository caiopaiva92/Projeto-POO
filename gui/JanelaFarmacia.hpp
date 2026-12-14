#ifndef JANELAFARMACIA_HPP
#define JANELAFARMACIA_HPP

#include "poo/Balcao.hpp"
#include "poo/Estoque.hpp"

#include <QWidget>

class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QPushButton;

class JanelaFarmacia : public QWidget, public poo::Balcao {
    Q_OBJECT

public:
    explicit JanelaFarmacia(poo::Estoque& estoque, QWidget* pai = nullptr);

    void mostrarEstoque(const poo::Estoque& estoque) override;
    void mostrarDispensacao(const poo::Dispensacao& dispensacao) override;
    void mostrarRecusa(poo::MotivoRecusa motivo) override;

private slots:
    void conferir();
    void dispensar();
    void escolherItem(QListWidgetItem* item);

private:
    int lerQuantidade() const;

    poo::Estoque& estoque_;
    QLineEdit* campoNome_;
    QLineEdit* campoQuantidade_;
    QLineEdit* campoReceita_;
    QPushButton* botaoConferir_;
    QPushButton* botaoDispensar_;
    QListWidget* lista_;
    QLabel* status_;
};

#endif

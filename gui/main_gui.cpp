#include "JanelaFarmacia.hpp"

#include "poo/Estoque.hpp"
#include "poo/Farmacia.hpp"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    poo::Estoque estoque;
    poo::abastecer(estoque);

    JanelaFarmacia janela(estoque);
    janela.show();

    return app.exec();
}

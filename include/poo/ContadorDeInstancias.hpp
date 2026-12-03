#ifndef POO_CONTADORDEINSTANCIAS_HPP
#define POO_CONTADORDEINSTANCIAS_HPP

namespace poo {

template <typename T>
class ContadorDeInstancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

protected:
    ContadorDeInstancias() {
        ++vivos;
        ++criados;
    }
    ContadorDeInstancias(const ContadorDeInstancias&) {
        ++vivos;
        ++criados;
    }
    ContadorDeInstancias& operator=(const ContadorDeInstancias&) = default;
    ~ContadorDeInstancias() {
        --vivos;
    }
};

} 

#endif 
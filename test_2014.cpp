
#include "src/include/int2048.h"
#include <iostream>
#include <cassert>

int main() {
    sjtu::int2048 a("12345678901234567890");
    sjtu::int2048 b("98765432109876543210");
    
    a.print(); std::cout << std::endl;
    b.print(); std::cout << std::endl;
    
    sjtu::int2048 c = sjtu::add(a, b);
    c.print(); std::cout << std::endl;
    
    sjtu::int2048 d = sjtu::minus(a, b);
    d.print(); std::cout << std::endl;
    
    sjtu::int2048 e("-100");
    sjtu::int2048 f("50");
    sjtu::add(e, f).print(); std::cout << std::endl;
    
    return 0;
}

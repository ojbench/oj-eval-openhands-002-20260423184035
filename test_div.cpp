
#include "src/include/int2048.h"
#include <iostream>

int main() {
    sjtu::int2048 a(10), b(3);
    std::cout << a / b << " " << (sjtu::int2048(-10) / 3) << " " << (sjtu::int2048(10) / -3) << " " << (sjtu::int2048(-10) / -3) << std::endl;
    
    std::cout << a % b << " " << (sjtu::int2048(-10) % 3) << " " << (sjtu::int2048(10) % -3) << " " << (sjtu::int2048(-10) % -3) << std::endl;
    return 0;
}

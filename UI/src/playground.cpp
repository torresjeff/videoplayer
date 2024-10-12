#include <iostream>
#include <Decoder/decoder.h>

int main() {
    Decoder d;
    std::cout << "Decoder state before init: " << d.getState() << std::endl;
    d.initialize();
    std::cout << "Decoder state after init: " << d.getState() << std::endl;
    return 0;
}

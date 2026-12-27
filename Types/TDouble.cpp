#include "TDouble.h"
#include "Util/tools.h"

#include <cstdint>

double readDoubleRaw(SOCKET socket) {
    union {
        double d;
        char v[sizeof(double)];
    };

    for (int i = 7; i >= 0; i--) {
        char a = readByte(socket);
        v[i] = a;
    }

    //return std::bit_cast<double>(value);
    return d;
}
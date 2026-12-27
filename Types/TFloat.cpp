#include "TFloat.h"

#include <cstdint>

#include "Util/tools.h"

float readFloatRaw(SOCKET socket) {
    union {
        float f;
        char v[sizeof(float)];
    };

    for (int i = 3; i >= 0; i--) {
        char a = readByte(socket);
        v[i] = a;
    }

    //return std::bit_cast<float>(value);
    return f;
}

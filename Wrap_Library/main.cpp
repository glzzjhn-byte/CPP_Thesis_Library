#include <cstdio>
#include <stdexcept>
#include "wrap.hpp"
// TEST API
// Fake functions lang for testing the wrapper
int  readSensor(int fd)        { return fd == 3 ? 0 : -5; }
void blink()                   {}
void boom()                    { throw std::runtime_error("kaboom"); }

int main() {
    // 1) C-STYLE API : 0 means OK
    auto a = WRAP_CALL(wrap::zeroIsOk, readSensor, 3);
    if (a) std::puts("sensor OK");

    // 2) THIS ONE FAILS : already logged for you, ikaw na bahala how to handle it
    auto b = WRAP_CALL(wrap::zeroIsOk, readSensor, 99);
    if (!b) std::puts("sensor failed, mag-fallback");

    // 3) VOID FUNCTION : nothing returned, just runs
    WRAP_CALL(wrap::alwaysOk, blink);

    // 4) EXCEPTION TEST : function throws, wrapper catches it
    auto c = WRAP_CALL(wrap::alwaysOk, boom);

    // 5) POINTER RESULT : null means failed
    auto f = WRAP_CALL(wrap::notNull, std::fopen, "wala.txt", "r");
    return 0;
}
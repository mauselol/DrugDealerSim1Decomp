// address: 0x1404990e0
// name: Unknown_1404990e0
// uses: _Query_perf_frequency = 0x141e3967d
// uses: _Query_perf_counter = 0x141e39677
#include "core.h"

// The body is MSVC's std::chrono::steady_clock::now().
extern "C" long long _Query_perf_frequency();
extern "C" long long _Query_perf_counter();

static inline long long ToNanoseconds(long long ctr, long long freq)
{
    const long long whole = (ctr / freq) * 1000000000;
    const long long part = (ctr % freq) * 1000000000 / freq;
    return whole + part;
}

long long* Unknown_1404990e0(long long* result)
{
    const long long freq = _Query_perf_frequency();
    const long long ctr = _Query_perf_counter();
    if (freq == 10000000)
        *result = ctr * 100;
    else if (freq == 24000000)
        *result = ToNanoseconds(ctr, 24000000);
    else
        *result = ToNanoseconds(ctr, freq);
    return result;
}

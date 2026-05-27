#include "RateLimiter.h"

int main()
{
    RateLimiter rl(3, 1000); // 3 requests per 1000ms

    cout << rl.allow(0);    // true  — 1 request in window [-1000, 0)
    cout << rl.allow(100);  // true  — 2 requests in window [-900, 100)
    cout << rl.allow(200);  // true  — 3 requests in window [-800, 200)
    cout << rl.allow(300);  // false — window [-700, 300) already has 3 allowed requests
    cout << rl.allow(1001); // true  — window [1, 1001): only timestamps 100 and 200 qualify → 2 in window
    return 0;
}
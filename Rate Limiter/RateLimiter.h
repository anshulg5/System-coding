#include <bits/stdc++.h>

using namespace std;

class RateLimiter
{
public:
    RateLimiter(int maxRequests, long long windowMs);
    bool allow(long long timestamp);

private:
    // Add private state here
    queue<long long> allowedRequests;
    int maxRequests;
    long long windowMs;
};
#include "RateLimiter.h"

RateLimiter::RateLimiter(int maxRequests, long long windowMs) : maxRequests(maxRequests), windowMs(windowMs) {}

bool RateLimiter::allow(long long timestamp) {
  long long windowStartTimestamp = timestamp - windowMs;

  while (!allowedRequests.empty() && allowedRequests.front() < windowStartTimestamp) {
    allowedRequests.pop();
  }

  if (allowedRequests.size() >= maxRequests)
    return false;
  allowedRequests.push(timestamp);
  return true;
}
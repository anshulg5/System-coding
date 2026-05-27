#include <bits/stdc++.h>
#include "Pattern.h"

using namespace std;

struct RouteMatch
{
    string pattern;
    vector<pair<string, string>> params;
};

class Router
{
public:
    Router();
    void registerRoute(const string &method, const string &pattern);
    RouteMatch match(const string &method, const string &url) const;

private:
    unordered_map<string, vector<Pattern>> routes;
};
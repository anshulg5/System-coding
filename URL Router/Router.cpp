#include "Router.h"
#include "Util.h"

Router::Router() {}

void Router::registerRoute(const string &method, const string &pattern)
{
    Pattern p = createPattern(pattern);
    routes[method].push_back(p);
}

RouteMatch Router::match(const string &method, const string &url) const
{
    if (!routes.contains(method))
        return RouteMatch{};
    Url path = createUrl(url);

    const vector<Pattern> patterns = routes.at(method);
    vector<PatternMatch> matches;

    for (auto &pattern : patterns)
    {
        auto match = pattern.match(path);
        if (match.isMatched)
            matches.push_back(match);
    }
    if (matches.empty())
        return RouteMatch{};

    sort(matches.begin(), matches.end()); // find the best match
    return RouteMatch{matches.begin()->pattern, matches.begin()->params};
}
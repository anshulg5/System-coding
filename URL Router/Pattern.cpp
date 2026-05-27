#include "Pattern.h"

Pattern::Pattern(const vector<Segment> &segments, const string &path) : segments(segments), path(path) {}

PatternMatch Pattern::match(const Url &url) const
{
    if (segments.size() != url.segments.size())
        return PatternMatch{false};
    int sz = segments.size();

    vector<pair<string, string>> params;
    vector<int> paramIdx;

    for (int idx = 0; idx < sz; ++idx)
    {
        auto &patternSegment = segments[idx];
        auto &urlSegment = url.segments[idx];

        if (!patternSegment.match(urlSegment))
            return PatternMatch{false};
        if (segments[idx].isParameterized)
        {
            paramIdx.push_back(idx);
            params.push_back({patternSegment.name, urlSegment.name});
        }
    }
    return PatternMatch{true, path, params, paramIdx};
}

Segment::Segment(const string &s, bool isParameterized) : name(s), isParameterized(isParameterized) {}

bool Segment::match(const Segment &urlSegment) const
{
    return this->isParameterized || this->name == urlSegment.name;
}

bool Segment::match(const string &urlSegment) const
{
    return this->isParameterized || this->name == urlSegment;
}

bool operator<(const PatternMatch &lhs, const PatternMatch &rhs)
{
    if (lhs.isMatched != rhs.isMatched)
        return lhs.isMatched;
    else if (lhs.isMatched == false)
        return true;

    int idx1 = 0, idx2 = 0;
    const auto &paramsIdx1 = lhs.paramIdx;
    const auto &paramsIdx2 = rhs.paramIdx;
    while (idx1 < paramsIdx1.size() && idx2 < paramsIdx2.size())
    {
        if (paramsIdx1[idx1] != paramsIdx2[idx2])
            return paramsIdx1[idx1] < paramsIdx2[idx2];
        ++idx1;
        ++idx2;
    }
    return (idx1 == paramsIdx1.size());
}
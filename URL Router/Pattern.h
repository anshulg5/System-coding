#pragma once

#include <bits/stdc++.h>

using namespace std;

struct Segment
{
    Segment(const string &s, bool isParameterized);
    bool match(const string &urlSegment) const;
    bool match(const Segment &urlSegment) const;

    string name;
    bool isParameterized;
};

struct PatternMatch
{
    bool isMatched;
    string pattern;
    vector<pair<string, string>> params;
    vector<int> paramIdx;
};
bool operator<(const PatternMatch &lhs, const PatternMatch &rhs);

struct Url
{
    const vector<Segment> segments;
};

class Pattern
{
public:
    Pattern(const vector<Segment> &segments, const string &path);
    PatternMatch match(const Url &url) const;

private:
    const vector<Segment> segments;
    const string path;
};
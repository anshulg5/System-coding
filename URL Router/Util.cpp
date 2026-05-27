#include "Util.h"

vector<Segment> splitIntoSegments(const string &pattern)
{
    vector<Segment> segments;
    int st = 0, next = 0;
    while (next != string::npos)
    {
        next = pattern.find('/', st);
        string part = pattern.substr(st, next - st);
        // cout << "pattern: " << pattern << " " << st << " " << next << " " << part << endl;
        if (!part.empty())
        {
            bool isParameterized = (part[0] == ':');
            if (isParameterized)
                part = part.substr(1);
            segments.push_back(Segment(part, isParameterized));
        }
        st = next + 1;
    }
    return segments;
}

Pattern createPattern(const string &pattern)
{
    vector<Segment> segments = splitIntoSegments(pattern);
    return Pattern(segments, pattern);
}

Url createUrl(const string &url)
{
    return Url{splitIntoSegments(url)};
}
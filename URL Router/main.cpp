#include "Router.h"
#include "Pattern.h"

using namespace std;

ostream &operator<<(ostream &os, vector<pair<string, string>> params)
{
    os << "[";
    for (auto &[key, val] : params)
        os << "(" << key << " , " << val << "), ";
    os << "]";
    return os;
}

ostream &operator<<(ostream &os, RouteMatch rm)
{
    os << "pattern: " << rm.pattern << " params : " << rm.params << endl;
    return os;
}

int main()
{
    Router r;

    r.registerRoute("GET", "/users/:id");
    r.registerRoute("POST", "/users");
    r.registerRoute("GET", "/users/me"); // static beats :id
    r.registerRoute("GET", "/users/:id/:loc/search");
    r.registerRoute("GET", "/users/:id/ind/search");

    cout << r.match("GET", "/users/me") << endl;   // pattern="/users/me",   params=[]
    cout << r.match("GET", "/users/42") << endl;   // pattern="/users/:id",  params=[("id","42")]
    cout << r.match("POST", "/users") << endl;     // pattern="/users",      params=[]
    cout << r.match("DELETE", "/users/1") << endl; // pattern="",            params=[] (not found)
    cout << r.match("GET", "/users/42/us/search/") << endl;
    cout << r.match("GET", "/users/42//us/search/") << endl;
    cout << r.match("GET", "/users/42/us/search/") << endl;
    cout << r.match("GET", "/users/42/ind/search") << endl;

    return 0;
}

#define _USE_MATH_DEFINES
#include <bits/stdc++.h>

#define PI M_PI
#define E M_E

using namespace std;

mt19937 rnd(random_device{}());
int rndd(int l, int r){return rnd() % (r - l + 1) + l;}

using ll = long long;
using unll = unsigned long long;
using uint = unsigned int;
using ld = long double;

template < typename T = int > inline T read(void){
    T ret(0);
    short flag(1);
    char c = getchar();
    while(c != '-' && !isdigit(c))c = getchar();
    if(c == '-')flag = -1, c = getchar();
    while(isdigit(c)){
        ret *= 10;
        ret += int(c - '0');
        c = getchar();
    }
    ret *= flag;
    return ret;
}

struct Edge{
    Edge* nxt;
    int to;
};

class DSU{
private:
    vector < int > fa, siz;
public:
    DSU(int N = 0){init(N);}
    void init(int N){fa.resize(N + 1), siz.assign(N + 1, 1), iota(fa.begin(), fa.end(), 0);}
    int Find(int x){return x == fa[x] ? x : fa[x] = Find(fa[x]);}
    bool Union(int x, int y){
        x = Find(x), y = Find(y);
        if(x == y)return false;
        // if(siz[x] < siz[y])swap(x, y);
        fa[y] = x, siz[x] += siz[y];
        return true;
    }
    bool Same(int x, int y){return Find(x) == Find(y);}
    int Size(int x){return siz[Find(x)];}
    int Count(void){
        int ret(0);
        for(int i = 1; i < (int)fa.size(); ++i)ret += Find(i) == i;
        return ret;
    }
}dsu;

int main(){
    int N = read(), root = read();
    dsu.init(N);
    vector < int > C(N + 1, 0);
    vector < Edge* > head(N + 1, nullptr);
    for(int i = 1; i <= N; ++i)C[i] = read();
    for(int i = 1; i <= N - 1; ++i){
        int s = read(), t = read();
        head[s] = new Edge{head[s], t};
        head[t] = new Edge{head[t], s};
    }

    vector < int > fa(N + 1, 0);
    auto dfs = [&](auto&& self, int p)->void{
        for(auto i = head[p]; i; i = i->nxt)
            if(i->to != fa[p])fa[i->to] = p, self(self, i->to);
    }; dfs(dfs, root);

    vector < pair < int, int > > vals(N + 1); // first / second
    for(int i = 1; i <= N; ++i)vals[i] = {C[i], 1};

    vector < list < int > > ordered(N + 1);
    for(int i = 1; i <= N; ++i)ordered[i].push_back(i);

    set <int, function < bool(const int&, const int&) > > nodes([&](const int &a, const int &b)->bool{
        auto lhs = (ll)vals[a].first * vals[b].second, rhs = (ll)vals[b].first * vals[a].second;
        return lhs == rhs ? a < b : lhs > rhs;
    });
    for(int i = 1; i <= N; ++i)if(i != root)nodes.insert(i);

    while(!nodes.empty()){
        int p = dsu.Find(*nodes.begin()); nodes.erase(nodes.begin());
        int rp = dsu.Find(p), rfa = dsu.Find(fa[p]);
        if(rfa != root)nodes.erase(nodes.find(rfa));
        ordered[rfa].splice(ordered[rfa].end(), ordered[rp]);
        vals[rfa] = {vals[rfa].first + vals[rp].first, dsu.Size(p) + dsu.Size(fa[p])};
        if(rfa != root)nodes.insert(rfa);
        dsu.Union(fa[p], p);
    }

    int T(0);
    ll res(0);
    for(auto it : ordered[dsu.Find(root)])
        res += (++T) * C[it];
    printf("%lld\n", res);
    
    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
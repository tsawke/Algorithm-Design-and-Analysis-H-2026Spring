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
}dsu;

int main(){
    int N = read(); dsu.init(N);
    priority_queue <
        tuple < int, int, int >,
        vector < tuple < int, int, int > >,
        less < tuple < int, int, int > >
    > cur;
    basic_string < int > T, W;
    for(int i = 1; i <= N; ++i)T += read();
    for(int i = 1; i <= N; ++i)W += read();
    for(int i = 1; i <= N; ++i)cur.push({W.at(i - 1), T.at(i - 1), i});
    int res(0);
    while(!cur.empty()){
        auto [w, t, idx] = cur.top(); cur.pop();
        if(dsu.Find(t) == 0){res += w; continue;}
        dsu.Union(dsu.Find(t) - 1, t);
        // printf("[INFO] idx = %d\n", idx);
    }printf("%d\n", res);

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
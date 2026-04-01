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
    int Count(void){
        int ret(0);
        for(int i = 1; i < (int)fa.size(); ++i)ret += Find(i) == i;
        return ret;
    }
}dsu;

int main(){
    int N = read(), M = read(), T = read(); dsu.init(N);
    while(M--){
        int s = read(), t = read();
        if(read() < T)dsu.Union(s, t);
    }printf("%d\n", dsu.Count());

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
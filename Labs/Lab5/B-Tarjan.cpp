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
    return ret * flag;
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
    bool Link(int x, int y){
        x = Find(x), y = Find(y);
        if(x == y)return false;
        fa[x] = y, siz[y] += siz[x];
        return true;
    }
    void Reset(int x){fa[x] = x, siz[x] = 1;}
    bool Same(int x, int y){return Find(x) == Find(y);}
    int Size(int x){return siz[Find(x)];}
    int Count(void){
        int ret(0);
        for(int i = 1; i < (int)fa.size(); ++i)ret += Find(i) == i;
        return ret;
    }
}dsu;

class Heap{
private:
    struct Node{
        int ls, rs, dist, ref;
        ll val, tag;
    };
    vector < Node > tr;
public:
    Heap(int N = 0){init(N);}
    void init(int N){tr.assign(N + 1, {0, 0, 0, -1, 0, 0});}
    int Dist(int p){return p ? tr[p].dist : 0;}
    int Ref(int p){return tr[p].ref;}
    ll Val(int p){return tr[p].val;}
    bool Empty(int p){return !p;}
    void SetNode(int p, ll val, int ref){tr[p] = {0, 0, 1, ref, val, 0};}
    void Apply(int p, ll v){
        if(!p)return;
        tr[p].val += v, tr[p].tag += v;
    }
    void Pushdown(int p){
        if(!p || !tr[p].tag)return;
        Apply(tr[p].ls, tr[p].tag), Apply(tr[p].rs, tr[p].tag), tr[p].tag = 0;
    }
    int Meld(int x, int y){
        if(!x || !y)return x | y;
        if(tr[x].val > tr[y].val || (tr[x].val == tr[y].val && tr[x].ref > tr[y].ref))swap(x, y);
        Pushdown(x), tr[x].rs = Meld(tr[x].rs, y);
        if(Dist(tr[x].ls) < Dist(tr[x].rs))swap(tr[x].ls, tr[x].rs);
        return tr[x].dist = Dist(tr[x].rs) + 1, x;
    }
    int Pop(int p){
        if(!p)return 0;
        return Pushdown(p), Meld(tr[p].ls, tr[p].rs);
    }
}hp;

struct Edge{
    int from, to;
    ll w, originalW;
};

signed main(){
    int N = read(), M = read();
    vector < Edge > edges;
    edges.reserve(M + N);

    const ll BASE = N, INF = (ll)1e12;
    const int S = N;

    for(int i = 1; i <= M; ++i){
        int s = read(), t = read(), w = read();
        edges.push_back({s, t, BASE * w, w});
    }
    for(int i = 0; i < N; ++i)
        edges.push_back({S, i, INF + i, INF + i});

    auto DMST_Tarjan = [&](int nodeCnt, int root, const vector < Edge >& curEdges, vector < int >& chosen)->bool{
        int edgeCnt = (int)curEdges.size(), lim = (nodeCnt << 1) + 10;
        int tot(nodeCnt);

        dsu.init(lim + 10), hp.init(edgeCnt + 10);

        vector < int > rt(lim, 0), vis(lim, -1), inEdge(lim, -1), parentCycle(lim, -1);
        vector < ll > inVal(lim, 0);
        vector < vector < int > > child(lim), childEdge(lim);

        for(int i = 0; i < edgeCnt; ++i){
            int p = i + 1;
            hp.SetNode(p, curEdges[i].w, i);
            rt[curEdges[i].to] = hp.Meld(rt[curEdges[i].to], p);
        }

        auto ExtractMin = [&](int x)->int{
            x = dsu.Find(x);
            while(rt[x]){
                int p = rt[x], e = hp.Ref(p);
                if(dsu.Find(curEdges[e].from) != x){
                    inVal[x] = hp.Val(p), rt[x] = hp.Pop(p);
                    return e;
                }
                rt[x] = hp.Pop(p);
            }return -1;
        };

        for(int i = 0; i < nodeCnt; ++i){
            if(i == root)continue;
            int cur = dsu.Find(i);

            while(cur != root && vis[cur] != i){
                vis[cur] = i;

                if(!~inEdge[cur]){
                    inEdge[cur] = ExtractMin(cur);
                    if(!~inEdge[cur])return false;
                }

                int nxt = dsu.Find(curEdges[inEdge[cur]].from);
                if(nxt == cur)continue;

                if(vis[nxt] == i){
                    int cyc = tot++;
                    dsu.Reset(cyc);

                    vector < int > nodes;
                    int p = nxt;
                    while(true){
                        p = dsu.Find(p), nodes.push_back(p);
                        p = dsu.Find(curEdges[inEdge[p]].from);
                        if(p == nxt)break;
                    }
                    for(auto p : nodes){
                        child[cyc].push_back(p), childEdge[cyc].push_back(inEdge[p]), parentCycle[p] = cyc;
                        if(rt[p])hp.Apply(rt[p], -inVal[p]);
                        rt[cyc] = hp.Meld(rt[cyc], rt[p]), dsu.Link(p, cyc);
                    }cur = cyc;
                }else cur = nxt;
            }
        }

        chosen.assign(nodeCnt, -1);

        auto GetDirectChild = [&](int cyc, int x)->int{
            while(parentCycle[x] != cyc){
                if(parentCycle[x] == -1)return -1;
                x = parentCycle[x];
            }return x;
        };

        auto Expand = [&](auto&& self, int x, int enterEdge)->void{
            if(x < nodeCnt){
                if(x != root)chosen[x] = enterEdge;
                return;
            }
            int target = GetDirectChild(x, curEdges[enterEdge].to);
            for(int i = 0; i < (int)child[x].size(); ++i){
                int y = child[x][i], e = (y == target ? enterEdge : childEdge[x][i]);
                self(self, y, e);
            }
        };

        vector < bool > done(tot, false);
        for(int i = 0; i < nodeCnt; ++i){
            if(i == root)continue;
            int x = dsu.Find(i);
            if(x == root || done[x])continue;
            done[x] = true;
            if(!~inEdge[x])return false;
            Expand(Expand, x, inEdge[x]);
        }return true;
    };

    vector < int > chosen;
    if(!DMST_Tarjan(N + 1, S, edges, chosen))printf("impossible\n"), exit(0);

    int manager(-1), cnt(0);
    ll res(0);
    vector < int > parent(N, -1);

    for(int i = 0; i < N; ++i){
        if(!~chosen[i])printf("impossible\n"), exit(0);
        auto const& [s, t, w, W] = edges[chosen[i]];
        if(s == S)++cnt, manager = i;
        else res += W, parent[i] = s;
    }

    if(cnt != 1)printf("impossible\n"), exit(0);

    printf("%lld %d\n", res, manager);
    for(int i = 0; i < N; ++i)
        i == manager ? printf("%d\n", i) : printf("%d %d\n", i, parent[i]);

    return 0;
}
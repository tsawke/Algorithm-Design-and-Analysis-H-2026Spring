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
    int from, to;
    ll w;
    ll originalW;
    int ref;
};

int main(){
    int N = read(), M = read();
    vector < Edge > edges;

    const ll BASE = N;
    const ll INF = (ll)1e12;
    const int S = N;

    for(int i = 1; i <= M; ++i){
        int s = read(), t = read(), w = read();
        edges.push_back({s, t, BASE * w, w});
    }
    for(int i = 0; i < N; ++i)
        edges.push_back({S, i, INF + i, INF + i});
    
    auto DMST_ChuLiu = [&](auto&& self, int N, int root, const vector < Edge >& curEdges, vector < int >& chosen)->bool{
        vector < ll > mn(N, LLONG_MAX >> 2);
        vector < int > pre(N, -1);
        
        mn[root] = 0;
        for(int i = 0; i < (int)curEdges.size(); ++i){
            auto const& [s, t, w, W, ref] = curEdges.at(i);
            if(s == t || t == root)continue;
            if(w < mn[t])mn[t] = w, pre[t] = i;
        }

        for(int i = 0; i < N; ++i)
            if(i != root && !~pre[i])return false;

        vector < int > SCC(N, -1), vis(N, -1);

        int cycCnt(0);
        for(int p = 0; p < N; ++p){
            int cur(p);
            while(cur != root && !~SCC[cur] && vis[cur] != p)
                vis[cur] = p, cur = curEdges.at(pre[cur]).from;
            if(cur != root && !~SCC[cur]){
                SCC[cur] = cycCnt;
                for(int p = curEdges[pre[cur]].from; p != cur; p = curEdges[pre[p]].from)
                    SCC[p] = cycCnt;
                ++cycCnt;
            }
        }

        chosen.assign(N, -1);

        if(!cycCnt){
            for(int i = 0; i < N; ++i)
                if(i != root)chosen[i] = pre[i];
            return true;
        }

        int cnt(cycCnt);
        for(int i = 0; i < N; ++i)
                if(!~SCC[i])SCC[i] = cnt++;
        
        vector < basic_string < int > > nodes(cnt);
        for(int i = 0; i < N; ++i)
            nodes[SCC[i]] += i;

        vector < bool > inCyc(N, false);
        for(int i = 0; i < cycCnt; ++i)
            inCyc[i] = true;

        vector < Edge > nxtEdges;

        for(int i = 0; i < (int)curEdges.size(); ++i){
            auto const& [s, t, w, W, ref] = curEdges.at(i);
            if(SCC[s] == SCC[t])continue;
            nxtEdges.push_back({SCC[s], SCC[t], w - mn[t], 0, i});
        }

        vector < int > nxtChosen;
        if(!self(self, cnt, SCC[root], nxtEdges, nxtChosen))return false;

        vector < int > realChosen(cnt, -1);
        for(int i = 0; i < cnt; ++i)
            if(~nxtChosen[i])realChosen[i] = nxtEdges[nxtChosen[i]].ref;

        for(int i = 0; i < cnt; ++i){
            if(inCyc[i]){
                if(!~realChosen[i])return false;
                chosen[curEdges[realChosen[i]].to] = realChosen[i];
                for(auto p : nodes[i])
                    if(p != curEdges[realChosen[i]].to)chosen[p] = pre[p];
            }else{
                if(*nodes[i].begin() == root)continue;
                chosen[*nodes[i].begin()] = realChosen[i];
            }
        }return true;
    };

    vector < int > chosen;
    if(!DMST_ChuLiu(DMST_ChuLiu, N + 1, S, edges, chosen))printf("impossible\n"), exit(0);

    int manager(-1), cnt(0);
    ll res(0);
    vector < int > parent(N, -1);

    for(int i = 0; i < N; ++i){
        if(!~chosen[i])printf("impossible\n"), exit(0);
        auto const& [s, t, _, W, __] = edges[chosen[i]];
        s == S ? (++cnt, manager = i) : (res += W, parent[i] = s);
    }

    if(cnt != 1)printf("impossible\n"), exit(0);

    printf("%lld %d\n", res, manager);
    for(int i = 0; i < N; ++i)
        i == manager ? printf("%d\n", i) : printf("%d %d\n", i, parent[i]);

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
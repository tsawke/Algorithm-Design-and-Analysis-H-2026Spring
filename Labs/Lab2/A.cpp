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



int main(){
    int N = read(), M = read();
    vector < int > cap(M + 10, 0);
    for(int i = 1; i <= M; ++i)cap[i] = read();

    vector < vector < int > > S(N + 10, vector < int >(M + 10, 0));
    vector < vector < int > > C(M + 10, vector < int >(N + 10, 0));
    for(int i = 1; i <= N; ++i)
        for(int j = 1; j <= M; ++j)
            S[i][j] = read();
    for(int i = 1; i <= M; ++i)
        for(int j = 1; j <= N; ++j)
            C[i][j] = read();
    
    vector < vector < int > > cols(N + 10, vector < int >(M));
    for(int i = 1; i <= N; ++i)
        iota(cols[i].begin(), cols[i].end(), 1),
        sort(cols[i].begin(), cols[i].end(), [&, i](const int &a, const int &b)->bool{return S[i][a] > S[i][b];});
    
    vector < priority_queue < int, vector < int >, function < bool(const int&, const int&) > > > curr(M + 10);

    for(int i = 1; i <= M; ++i)
        curr[i] = priority_queue < int, vector < int >, function < bool(const int&, const int&) > >(
            [&, i](const int &a, const int &b)->bool{return C[i][a] > C[i][b];}
        );

    vector < int > curp(N + 10, 1);
    stack < int > todos;
    for(int i = 1; i <= N; ++i)todos.push(i);

    while(!todos.empty()){
        int p = todos.top(); todos.pop();
        while(curp[p] <= M && (C[cols[p][curp[p] - 1]][p] < 0 || S[p][cols[p][curp[p] - 1]] < 0))++curp[p];
        if(curp[p] > M)continue;
        // printf("[INFO] Suc %d -> %d\n", p, cols[p][curp[p] - 1]);
        int target = cols[p][curp[p] - 1];
        curr[target].push(p);
        if((int)curr[target].size() > cap[target]){
            int top = curr[target].top(); curr[target].pop();
            ++curp[top];
            todos.push(top);
        }
    }

    for(int i = 1; i <= M; ++i){
        printf("%zu ", curr[i].size());
        while(!curr[i].empty())printf("%d ", curr[i].top()), curr[i].pop();
        printf("\n");
    }

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
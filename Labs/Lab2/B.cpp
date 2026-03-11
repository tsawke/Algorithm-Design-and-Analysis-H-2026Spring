#include <cstdio>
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
    auto Solve = [](vector < vector < int > > &A, int N)->void{
        vector < vector < int > > cands(N + 10, vector < int >(N + 10));
        for(int i = 1; i <= N; ++i)
            iota(next(cands[i].begin()), next(cands[i].begin(), N + 1), 1),
            sort(
                next(cands[i].begin()),
                next(cands[i].begin(), N + 1),
                [&, i](const int &a, const int &b)->bool{return A[i][a] > A[i][b];}
            );
        
        vector < int > curr(N + 10, 0);
        vector < int > curp(N + 10, 0);
        stack < int > todos;
        for(int i = 1; i <= N; ++i)todos.push(i);

        while(!todos.empty()){
            int p = todos.top(); todos.pop();
            if(++curp[p] > N)continue;
            int target = cands[p][curp[p]];
            if(!curr[target]){curr[target] = p; continue;}
            todos.push(max(p, curr[target]));
            curr[target] = min(p, curr[target]);
        }

        int p = read();
        
    };
    int T = read();
    while(T--){
        int N = read();
        vector < vector < int > > A(N + 10, vector < int >(N + 10, 0));
        for(int i = 1; i <= N; ++i)
            for(int j = 1; j <= N; ++j)
                A[i][j] = read();
        printf("B\n"); fflush(stdout);
        char c = getchar();
        while(c != 'I' && c != 'D')c = getchar();
        if(c == 'D')
            for(int i = 1; i <= N; ++i)
                for(int j = 1; j <= N; ++j)
                    A[i][j] = -A[i][j];
        Solve(A, N);
    }
    
    

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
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
    const ll MOD = 12345678;
    int N = read(), M = read(), K = read();
    
    auto F = [&](int L, int R)->int{
        if(L > R || L > 0 || R < 0)return 0;

        vector < vector < int > > dp(N + 1, vector < int >(M + 1, 0));
        dp[0][0] = 1;
        for(int i = 0; i <= N; ++i)
            for(int j = 0; j <= M; ++j){
                if(i == 0 && j == 0)continue;
                int S(i - j);
                if(S < L || S > R){dp[i][j] = 0; continue;}

                dp[i][j] = 0;
                if(i > 0)
                    dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
                if(j > 0)
                    dp[i][j] = (dp[i][j] + dp[i][j - 1]) % MOD;
            }

        return dp[N][M];
    };
    
    ll res(0);
    for(int L = -K; L <= 0; ++L)
        for(int R = 0; R <= K && R - L <= K; ++R)
            (((res += F(L, R) - F(L + 1, R) - F(L, R - 1) + F(L + 1, R - 1)) %= MOD) += MOD) %= MOD;
    printf("%lld\n", res);

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
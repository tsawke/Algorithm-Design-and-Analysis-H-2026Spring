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
    int N = read(), C = read();
    basic_string < int > dp(C + 1, 0), pre(C + 1, 0);
    for(int i = 1; i <= N; ++i){
        int c = read(), v = read(), q = min(read(), C / c);
        pre = dp;
        if(c > C)continue; // (C - r) / c < 0 -> = 0, WA
        for(int r = 0; r < c; ++r){
            deque < int > cur;
            for(int t = 0; t <= (C - r) / c; ++t){ // r + t * c <= C
                int p = r + t * c;
                while(!cur.empty() && cur.front() < t - q) // t - q <= x <= t
                    cur.pop_front();
                while(!cur.empty() && pre[r + cur.back() * c] - cur.back() * v <= pre[p] - t * v) // place dp[i - 1][r + t * c] - t * v (x = t)
                    cur.pop_back();
                cur.push_back(t);
                dp[p] = pre[r + cur.front() * c] - cur.front() * v + t * v;
            }
        }
    }printf("%d\n", dp[C]);

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
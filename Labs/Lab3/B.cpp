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
    read < ll >();
    int M = read();
    vector < pair < string, ll > > packs;
    for(int i = 1; i <= M; ++i){
        string S; cin >> S; reverse(S.begin(), S.end());
        packs.push_back({S, read < ll >()});
    }reverse(packs.begin(), packs.end());
    ll cur(0), res(-1);
    for(auto const& [s, times] : packs){
        ll cmx(0), ccur(0);
        for(auto c : s)ccur += c == 'B' ? 1 : -1, cmx = max(cmx, ccur);
        res = max({res, cur + cmx + ccur * (times - 1), cur + cmx});
        cur += ccur * times;
    }printf("%lld\n", cur > 0 ? -1ll : (res > 1 ? res - 1 : 0));

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
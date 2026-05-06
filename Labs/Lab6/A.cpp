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
using i128 = __int128_t;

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
    auto CalDis = [](const tuple < ll, ll, ll > &a, const tuple < ll, ll, ll > &b)->i128{
        auto [x1, y1, z1] = a;
        auto [x2, y2, z2] = b;
        return (i128)(x1 - x2) * (x1 - x2) + (i128)(y1 - y2) * (y1 - y2) + (i128)(z1 - z2) * (z1 - z2);
    };

    
    int T = read();
    while(T--){
        int N = read();
        vector < tuple < ll, ll, ll > > pts;
        for(int i = 1; i <= N; ++i){
            ll x = read < ll > (), y = read < ll > (), z = read < ll > ();
            pts.push_back({x, y, z});
        }

        if(N <= 1){printf("0.00\n"); continue;}

        i128 res = CalDis(pts[0], pts[1]);

        auto Update = [&](int i, int j)->void{
            if(i != j)res = min(res, CalDis(pts[i], pts[j]));
        };

        const int SIZE = 16; // 16 is necessary (approx)

        vector < int > ord(N);
        iota(ord.begin(), ord.end(), 0);

        auto Work = [&](auto cmp)->void{
            sort(ord.begin(), ord.end(), cmp);
            for(int i = 0; i < N; ++i)
                for(int j = i + 1; j < N && j <= i + SIZE; ++j)
                    Update(ord[i], ord[j]);
        };

        Work([&](int a, int b){
            auto [x1, y1, z1] = pts[a];
            auto [x2, y2, z2] = pts[b];
            return x1 != x2 ? x1 < x2 : (y1 != y2 ? y1 < y2 : z1 < z2);
        });

        Work([&](int a, int b){
            auto [x1, y1, z1] = pts[a];
            auto [x2, y2, z2] = pts[b];
            return y1 != y2 ? y1 < y2 : (x1 != x2 ? x1 < x2 : z1 < z2);
        });

        Work([&](int a, int b){
            auto [x1, y1, z1] = pts[a];
            auto [x2, y2, z2] = pts[b];
            return z1 != z2 ? z1 < z2 : (x1 != x2 ? x1 < x2 : y1 < y2);
        });


        // The following is unnecessary

        // Work([&](int a, int b){
        //     auto [x1, y1, z1] = pts[a];
        //     auto [x2, y2, z2] = pts[b];
        //     ll sa = x1 + y1 + z1, sb = x2 + y2 + z2;
        //     return sa != sb ? sa < sb : (x1 != x2 ? x1 < x2 : (y1 != y2 ? y1 < y2 : z1 < z2));
        // });

        // Work([&](int a, int b){
        //     auto [x1, y1, z1] = pts[a];
        //     auto [x2, y2, z2] = pts[b];
        //     ll sa = x1 + y1 - z1, sb = x2 + y2 - z2;
        //     return sa != sb ? sa < sb : (x1 != x2 ? x1 < x2 : (y1 != y2 ? y1 < y2 : z1 < z2));
        // });

        // Work([&](int a, int b){
        //     auto [x1, y1, z1] = pts[a];
        //     auto [x2, y2, z2] = pts[b];
        //     ll sa = x1 - y1 + z1, sb = x2 - y2 + z2;
        //     return sa != sb ? sa < sb : (x1 != x2 ? x1 < x2 : (y1 != y2 ? y1 < y2 : z1 < z2));
        // });

        // Work([&](int a, int b){
        //     auto [x1, y1, z1] = pts[a];
        //     auto [x2, y2, z2] = pts[b];
        //     ll sa = -x1 + y1 + z1, sb = -x2 + y2 + z2;
        //     return sa != sb ? sa < sb : (x1 != x2 ? x1 < x2 : (y1 != y2 ? y1 < y2 : z1 < z2));
        // });

        printf("%.2Lf\n", sqrtl((ld)(res)));
    }

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
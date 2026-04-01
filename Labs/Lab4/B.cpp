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
    vector < int > dx = {0, -2, -2, -1, -1, 1, 1, 2, 2};
    vector < int > dy = {0, -1, 1, -2, 2, -2, 2, -1, 1};
    vector < vector < char > > pattern = {
        {'1', '1', '1', '1', '1'},
        {'0', '1', '1', '1', '1'},
        {'0', '0', '*', '1', '1'},
        {'0', '0', '0', '0', '1'},
        {'0', '0', '0', '0', '0'}
    };
    vector < vector < char > > mp(5, vector < char >(5));

    auto Heuristic = [&](void)->int{
        int ret(0);
        for(int i = 0; i < 5; ++i)
            for(int j = 0; j < 5; ++j)
                ret += mp[i][j] != pattern[i][j];
        return (ret + 1) >> 1;
    };

    auto dfs = [&](auto&& self, int dep, int lim, int x, int y, int prex, int prey){
        auto h = Heuristic();
        if(!h)return true;
        if(dep + h > lim)return false;

        for(int t = 1; t <= 8; ++t){
            int tx = x + dx[t], ty = y + dy[t];
            if(tx < 0 || tx >= 5 || ty < 0 || ty >= 5 || (tx == prex && ty == prey))continue;
            swap(mp[x][y], mp[tx][ty]);
            if(self(self, dep + 1, lim, tx, ty, x, y))return true;
            swap(mp[x][y], mp[tx][ty]);
        }return false;
    };

    int T = read();
    while(T--){
        int sx(-1), sy(-1);
        for(int i = 0; i < 5; ++i)
            for(int j = 0; j < 5; ++j){
                mp[i][j] = getchar();
                while(mp[i][j] != '1' && mp[i][j] != '0' && mp[i][j] != '*')mp[i][j] = getchar();
                if(mp[i][j] == '*')sx = i, sy = j;
            }

        int res(-1);
        for(int lim = Heuristic(); lim <= 20; ++lim)
            if(dfs(dfs, 0, lim, sx, sy, -1, -1)){res = lim; break;}
        printf("%d\n", res);
    }

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
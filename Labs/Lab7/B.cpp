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

const ll MOD = 998244353ll;

auto qpow = [](ll a, ll b, ll mod = MOD)->ll{
    if(b < 0)return 0;
    ll ret(1), mul(a);
    while(b){
        if(b & 1)ret = ret * mul % mod;
        b >>= 1;
        mul = mul * mul % mod;
    }return ret;
};

const ll g = 3;
const ll invg = qpow(g, MOD - 2);
const ll inv2 = qpow(2, MOD - 2);
vector < int > pos;

enum Pattern{DFT, IDFT};

class Polynomial{
private:
public:
    vector < ll > poly;
    Polynomial(void){this->poly.resize(0);}
    Polynomial(int len){this->poly.assign(len, 0);}
    void Reverse(void){
        int len = poly.size();
        pos.resize(len);
        if(len > 0)pos[0] = 0;
        for(int i = 1; i < len; ++i)
            pos[i] = (pos[i >> 1] >> 1) | (i & 1 ? len >> 1 : 0);
        for(int i = 0; i < len; ++i)if(i < pos[i])swap(poly[i], poly[pos[i]]);
    }
    void NTT(Pattern pat){
        int len = poly.size();
        Reverse();
        for(int siz = 2; siz <= len; siz <<= 1){
            ll gn = qpow(pat == DFT ? g : invg, (MOD - 1) / siz);
            for(auto p = poly.begin(); p < next(poly.begin(), len); advance(p, siz)){
                int mid = siz >> 1; ll g(1);
                for(int i = 0; i < mid; ++i, (g *= gn) %= MOD){
                    auto tmp = g * p[i + mid] % MOD;
                    p[i + mid] = (p[i] - tmp + MOD) % MOD;
                    p[i] = (p[i] + tmp) % MOD;
                }
            }
        }
        if(pat == IDFT){
            ll inv_len = qpow(len, MOD - 2);
            for(int i = 0; i < len; ++i)(poly[i] *= inv_len) %= MOD;
        }
    }
    void Resize(int len){
        this->poly.resize(len, 0);
    }
    void Derivate(void){
        int len = poly.size();
        if(len == 0)return;
        poly[0] = 0;
        for(int i = 1; i < len; ++i)poly[i - 1] = i * poly[i] % MOD, poly[i] = 0;
        Resize(len - 1);
    }
    void Integrate(void){
        int len = poly.size();
        if(len == 0)return;
        Resize(len + 1);
        for(int i = len - 1; i >= 0; --i)poly[i + 1] = poly[i] * qpow(i + 1, MOD - 2) % MOD, poly[i] = 0;
    }
    auto Desc(void){
        int len = poly.size();
        // printf("Polynomial(len = %d): ", len);
        for(int i = 0; i < len; ++i)printf("%lld%c", poly[i], i == len - 1 ? '\n' : ' ');
        return this;
    }
};


auto Multiply = [](Polynomial* baseA, Polynomial* baseB)->Polynomial*{
    auto A = new Polynomial(*baseA), B = new Polynomial(*baseB);
    int len = A->poly.size() + B->poly.size() - 1;
    int base(1); while(base < len)base <<= 1;
    Polynomial* ret = new Polynomial(base);
    A->Resize(base), B->Resize(base);
    A->NTT(DFT), B->NTT(DFT);
    for(int i = 0; i < base; ++i)
        ret->poly[i] = (A->poly[i] * B->poly[i] % MOD);
    ret->NTT(IDFT);
    ret->Resize(len);
    delete A; delete B;
    return ret;
};

auto Add = [](Polynomial* baseA, Polynomial* baseB)->Polynomial*{
    int len = max(baseA->poly.size(), baseB->poly.size());
    auto ret = new Polynomial(len);
    for(int i = 0; i < len; ++i)
        ret->poly[i] =
            (i < (int)baseA->poly.size() ? baseA->poly[i] : 0) +
            (i < (int)baseB->poly.size() ? baseB->poly[i] : 0);
    return ret;
};

int main(){
    string S; cin >> S;
    auto R(S); reverse(R.begin(), R.end());
    int N = S.length();
    Polynomial *G = new Polynomial(N), *H = new Polynomial(N), *P = new Polynomial(N), *Q = new Polynomial(N);
    for(int i = 0; i < N; ++i)
        G->poly[i] = S.at(i) == '1',
        H->poly[i] = R.at(i) == '0',
        P->poly[i] = S.at(i) == '0',
        Q->poly[i] = R.at(i) == '1';
    
    auto F = Add(Multiply(G, H), Multiply(P, Q)); // There's memory leak, unique_ptr can fix it.
    vector < bool > D(N, false);
    for(int i = 0; i < N; ++i)if(F->poly[i] > 0)D[(N - 1) - i] = true;
    vector < bool > f(N + 1, true);
    // ll res(1ll * N * N); // edge-case: ell = N (p = 0)
    ll res(0);
    for(int p = 1; p <= N; ++p){
        for(int d = p; d < N; d += p)
            if(D[d]){f[p] = false; break;}
        ll ell(N - p);
        if(ell <= N >> 1)res ^= f[p] * ell * ell;
    }
    printf("%lld\n", res);

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
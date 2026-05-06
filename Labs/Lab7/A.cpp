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

auto ImplementMultiply = [](void)->void{
    int N = read() + 1, M = read() + 1;
    Polynomial *A = new Polynomial(N), *B = new Polynomial(M);
    for(int i = 0; i < N; ++i)A->poly[i] = read();
    for(int i = 0; i < M; ++i)B->poly[i] = read();
    delete Multiply(A, B)->Desc();
    delete A; delete B;
};

int main(){  
    auto GetInteger = [](void)->Polynomial*{
        char c = getchar();
        while(!isdigit(c))c = getchar();
        basic_string < int > digits;
        while(isdigit(c))
            digits += int(c - '0'), c = getchar();
        int N(digits.size());
        Polynomial *ret = new Polynomial(N);
        for(int i = 0; i < N; ++i)ret->poly.at(i) = digits.at(i);
        return ret;
    };
    auto A = GetInteger(), B = GetInteger();
    auto C = Multiply(A, B);
    ll carry(0);
    basic_string < int > res;
    for(auto it = C->poly.rbegin(); it != C->poly.rend(); advance(it, 1))
        res += (*it + carry) % 10, carry = (*it + carry) / 10;
    while(carry)res += carry % 10, carry /= 10;
    for(auto it = res.rbegin(); it != res.rend(); advance(it, 1))
        printf("%d", *it);
    printf("\n");
    delete A; delete B; delete C;

    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
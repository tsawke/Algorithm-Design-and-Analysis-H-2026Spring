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
    int N = read(), M = read(), T = read();
    list < list < int > > freqList;
    list < pair < int, int > > timeline;
    unordered_map < int, decltype(freqList.begin()) > mpList; // frequency -> list iterator
    unordered_map < int, decltype(freqList.begin()->begin()) > mpElement; // key -> key iterator
    unordered_map < int, decltype(timeline.begin()) > mpTime; // key -> last modified time
    unordered_map < int, int > freq; // key -> frequency
    unordered_map < int, int > mp; // key -> val

    auto AddFrequency = [&](int x)->void{
        if(mpList.find(freq[x] + 1) == mpList.end())
            mpList[freq[x] + 1] = freqList.insert(next(mpList[freq[x]]), list < int >());
        mpList[freq[x] + 1]->push_back(x),
        mpList[freq[x]]->erase(mpElement[x]),
        mpElement[x] = prev(mpList[freq[x] + 1]->end());
        if(mpList[freq[x]]->empty())
            freqList.erase(mpList[freq[x]]), mpList.erase(freq[x]);
        ++freq[x];
    };

    auto UpdateTime = [&](int x, int t)->void{
        if(mpTime.find(x) != mpTime.end())timeline.erase(mpTime[x]);
        timeline.push_back({x, t});
        mpTime[x] = prev(timeline.end());
    };

    for(int t = 1; t <= M; ++t){
        while(!timeline.empty() && t - timeline.begin()->second > T){
            int x = timeline.begin()->first; timeline.pop_front();
            mpList[freq[x]]->erase(mpElement[x]);
            if(mpList[freq[x]]->empty())freqList.erase(mpList[freq[x]]), mpList.erase(freq[x]);
            mpElement.erase(x), mpTime.erase(x), freq.erase(x), mp.erase(x);
        }
        if(read() == 1){
            int x = read();
            if(freq.find(x) == freq.end())printf("-1\n");
            else printf("%d\n", mp[x]), AddFrequency(x), UpdateTime(x, t);
        }else{
            int x = read(), v = read();
            if(mp.find(x) != mp.end())
                mp[x] = v, AddFrequency(x), UpdateTime(x, t);
            else{
                if((int)mp.size() >= N){
                    auto key = *freqList.begin()->begin();
                    timeline.erase(mpTime[key]);
                    freqList.begin()->pop_front();
                    if(freqList.begin()->empty())mpList.erase(freq[key]), freqList.pop_front();
                    mpElement.erase(key), mpTime.erase(key), freq.erase(key), mp.erase(key);
                }
                if(mpList.find(1) == mpList.end())freqList.push_front(list < int >());
                freqList.begin()->push_back(x);
                mpList[1] = freqList.begin();
                mpElement[x] = prev(mpList[1]->end());
                freq[x] = 1, mp[x] = v;
            }UpdateTime(x, t);
        }
    }
    if(timeline.empty())printf("empty\n");
    else
        for(auto it = timeline.begin(); it != timeline.end(); advance(it, 1))
            printf("%d%c", mp[it->first], it == prev(timeline.end()) ? '\n' : ' ');
    
    // fprintf(stderr, "Time: %.6lf\n", (double)clock() / CLOCKS_PER_SEC);
    return 0;
}
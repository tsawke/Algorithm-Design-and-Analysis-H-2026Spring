# ADA-H - Assignment-I

**Name:** ***

**Student ID:** ***

**Date: **2026.03.16

##  0. Extended GS algorithm

This algorithm is a many-to-one version of original GS algorithm.

A typical prob - **Stable Matching**.

Consider there's a list of candidates of colleges for each students, ranking by the student's $s_i$ (descending).

Then we'll try to make every students enter the colleges **as good as they can**, therefore we maintain a **pointer** for each students represent currently chosen best college.

For the colleges, due to their capacities, we maintain a **container** for each of them and when the number of students exceed the capacity, pop up the students with lowest $c$ and set it to unmatched, and move forward its pointer.

We firstly set all the students to be unmatched, then pick **any one** from the unmatched, and try to match the pointed college, until no unmatched student has any acceptable college left to apply to..

Also, don't forget to exclude values less than $0$.

---

My original solution (blog page):

http://blog.tsawke.com/?t=ADAH-Lab2-Prob-I_inline

## 1. Complexity

### 1.1 Time Complexity

Under the implementation attached, we'll do sorting in length of $M$ for $N$ times, which is $O(NM\log M)$.

In the heap (`priority_queue`), its total complexity is obviously $O(NM\log N)$.

Therefore, $O(NM\log (NM))$ in total.

### 1.2 Space Complexity

Obviously it's $O(NM)$.

---

## 2. Stable matching

### 2.1 Definition

In this college admission setting, a **matching** assigns each student to **at most one** college, or leaves the student unmatched, and assigns each college a set of students whose size does not exceed its capacity.

A student-college pair \((s,c)\) is called **acceptable** if student \(s\) is willing to attend college \(c\), and college \(c\) is also willing to accept student \(s\).

In implementation, this means the corresponding value is not less than \(0\).

A matching is called **stable** if the following two conditions hold:

1. **Individual rationality**: every matched pair is acceptable to both sides.
2. **No blocking pair**: there does not exist an acceptable pair \((s,c)\) such that
   - \(s\) is not matched to \(c\),
   - \(s\) prefers \(c\) to the current result,
   - and college \(c\) either still has an empty seat, or prefers \(s\) to at least one student currently assigned to it.

### 2.2 Does the extended GS algorithm output stable matching?

**Yes.**

### Proof

First, the output is **individually rational**. A student only applies to acceptable colleges, and colleges only keep acceptable students. So every matched pair in the final result is acceptable to both sides.

Now we show there is **no blocking pair**.

Suppose for contradiction that after the algorithm ends, there is a blocking pair \((s,c)\). Since \(s\) prefers \(c\) to the final result, \(s\) must have applied to \(c\) before getting the final result, because students always apply in the order of their own preference lists.

Since \(s\) is not finally matched to \(c\), college \(c\) must have rejected \(s\) at some time.

When a college rejects a student, it is already full, and all students it is currently holding are preferred by the college to that rejected student. After that, the college may still receive more applications, but it only replaces current students by students it likes even more. So from the college side, its held set can only become better, never worse.

Therefore, in the final matching, college \(c\) is still full, and every student assigned to \(c\) is preferred by \(c\) to \(s\). So \(c\) does not have an empty seat for \(s\), and also does not prefer \(s\) to any student it finally keeps.

This contradicts that \((s,c)\) is a blocking pair.

Hence no blocking pair exists, so the output of the extended GS algorithm is **stable**.

---

## 3. Student-optimal matching

### Definition

A stable matching is called **student-optimal** if every student gets the best college they can get among **all stable matchings**.

Formally, let \(\mu\) be a stable matching. We say that \(\mu\) is student-optimal if for every student \(s\) and every other stable matching \(\mu'\), student \(s\) weakly prefers \(\mu(s)\) to \(\mu'(s)\).

### Does the student-applying GS algorithm produce the student-optimal matching?

**Yes.**

### Proof

Let the matching produced by the algorithm be \(\mu^*\).

Suppose for contradiction that \(\mu^*\) is **not** student-optimal. Then there exists another stable matching \(\mu\) such that at least one student gets a strictly better college in \(\mu\) than in \(\mu^*\).

Among all such students, choose one student \(s\) such that \(s\) is rejected by college \(\mu(s)\) **as early as possible** during the algorithm. Let \(c=\mu(s)\).

Since \(s\) prefers \(c\) to \(\mu^*(s)\), student \(s\) must have applied to \(c\) during the algorithm, and at some point \(c\) rejected \(s\).

At the moment \(c\) rejects \(s\), college \(c\) is full, and it is holding exactly \(cap(c)\) students, all of whom are preferred by \(c\) to \(s\). Call this set \(T\).

Now look at the stable matching \(\mu\). In \(\mu\), college \(c\) is matched with student \(s\). Since \(c\) has only \(cap(c)\) seats, at least one student in \(T\) is **not** matched to \(c\) in \(\mu\).

Pick one such student and call it \(t\).

We claim that student \(t\) prefers \(c\) to \(\mu(t)\).

Because \(t\) had already applied to \(c\) before \(s\) was rejected, so \(t\) must have reached \(c\) on their preference list. If \(t\) preferred \(\mu(t)\) to \(c\), then \(t\) would have applied to \(\mu(t)\) before applying to \(c\). Since \(t\) had already reached \(c\), this means \(t\) must have been rejected by \(\mu(t)\) even earlier.

But \(\mu\) matches \(t\) with \(\mu(t)\), so then \(t\) would be a student who is rejected by their \(\mu\)-college earlier than \(s\), contradicting the choice of \(s\).

So \(t\) must prefer \(c\) to \(\mu(t)\).

On the other hand, college \(c\) prefers \(t\) to \(s\), because \(t \in T\), and every student in \(T\) is preferred by \(c\) to \(s\).

Therefore, in matching \(\mu\), the pair \((t,c)\) is a blocking pair:
- \(t\) prefers \(c\) to \(\mu(t)\),
- and \(c\) prefers \(t\) to student \(s\), who is assigned to \(c\) in \(\mu\).

This contradicts the assumption that \(\mu\) is stable.

Hence no stable matching can give any student a strictly better college than \(\mu^*\). Therefore, the student-applying GS algorithm produces the **student-optimal stable matching**.

---

## Appendix. Code

```cpp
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
```


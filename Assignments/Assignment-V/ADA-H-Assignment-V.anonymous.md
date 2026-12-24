# ADA-H - Assignment - V

**Name:** ***

**Student ID:** ***

**Date:** 2026.05.25

## 0. Problem Statement and Preliminaries

### 0.1 Problem Model

Let
$$
G=(X,Y,E)
$$
be a balanced bipartite graph, where
$$
X=\{x_1,x_2,\dots,x_n\},\qquad
Y=\{y_1,y_2,\dots,y_n\}.
$$

For the main Hungarian algorithm, assume first that the graph is complete. The cost of edge $(x_i,y_j)$ is denoted by
$$
c[i][j].
$$

A **perfect matching** is a set $M$ of $n$ edges such that every vertex in $X\cup Y$ is incident to exactly one edge in $M$.

The goal is to find a perfect matching $M$ minimizing
$$
c(M)=\sum_{(x_i,y_j)\in M}c[i][j].
$$

If the original graph is not complete, we may give every missing edge a sufficiently large artificial cost. Then a min-cost perfect matching of the completed graph will avoid those artificial edges whenever a valid original solution exists.

### 0.2 Prices and Reduced Costs

The Hungarian algorithm is a primal-dual algorithm. It maintains two kinds of objects:

1. a matching $M$, which is the primal object;
2. prices on vertices, which are the dual object.

In this write-up, the price of $x_i$ is denoted by
$$
p_X[i],
$$
and the price of $y_j$ is denoted by
$$
p_Y[j].
$$

For an edge $(x_i,y_j)$, define its **reduced cost** as
$$
r[i][j]=c[i][j]-p_X[i]-p_Y[j].
$$

The prices are called **feasible** if
$$
r[i][j]\ge 0
$$
for every pair $(i,j)$.

An edge is called **tight** if
$$
r[i][j]=0.
$$

The algorithm keeps the current matching using only tight edges.

### 0.3 Why Reduced Costs Are Useful

For any perfect matching $N$, we have
$$
\begin{aligned}
\sum_{(x_i,y_j)\in N}r[i][j]
&=\sum_{(x_i,y_j)\in N}(c[i][j]-p_X[i]-p_Y[j])\\
&=\sum_{(x_i,y_j)\in N}c[i][j]
  -\sum_{i=1}^{n}p_X[i]
  -\sum_{j=1}^{n}p_Y[j].
\end{aligned}
$$

The last two sums are independent of $N$, because every perfect matching uses every vertex exactly once.

Therefore, minimizing original cost is equivalent to minimizing total reduced cost.

If the prices are feasible and a perfect matching uses only tight edges, then this matching has total reduced cost $0$. Since every edge has non-negative reduced cost, no perfect matching can have smaller reduced cost. Hence this perfect matching is minimum-cost.

This is the main invariant behind the Hungarian algorithm.

---

## 1. Pseudocode for the Hungarian Algorithm

### 1.1 Maintained Arrays

The algorithm uses the following arrays.

| Array | Meaning |
| :--- | :--- |
| `pX[i]` | price of vertex $x_i$ |
| `pY[j]` | price of vertex $y_j$ |
| `matchX[i]` | the $Y$-vertex currently matched to $x_i$ |
| `matchY[j]` | the $X$-vertex currently matched to $y_j$ |
| `S[i]` | whether $x_i$ is in the current alternating tree |
| `T[j]` | whether $y_j$ is in the current alternating tree |
| `slack[j]` | minimum reduced cost from some $x_i\in S$ to $y_j$ |
| `slackX[j]` | the vertex $x_i\in S$ giving `slack[j]` |
| `parentY[j]` | previous $X$-vertex on the alternating path to $y_j$ |

The reduced cost is always calculated by
$$
\operatorname{ReducedCost}(i,j)=c[i][j]-p_X[i]-p_Y[j].
$$

### 1.2 Initialization

Set
$$
p_X[i]=\min_{1\le j\le n}c[i][j]
$$
for every $i$, and
$$
p_Y[j]=0
$$
for every $j$.

Then
$$
r[i][j]=c[i][j]-p_X[i]-p_Y[j]
=c[i][j]-\min_k c[i][k]\ge 0.
$$

So the initial prices are feasible. The initial matching is empty, so the condition that matched edges must be tight is vacuously true.

### 1.3 Main Pseudocode

```text
Hungarian-MinCost-Perfect-Matching(c, n):
    # c[i][j] is the cost of edge (x_i, y_j), 1 <= i, j <= n.
    # The graph is assumed to be complete after adding large costs for forbidden edges.

    for i = 1 to n:
        pX[i] = min over j of c[i][j]
        matchX[i] = NIL

    for j = 1 to n:
        pY[j] = 0
        matchY[j] = NIL

    for round = 1 to n:
        root = any i such that matchX[i] == NIL

        for i = 1 to n:
            S[i] = false

        for j = 1 to n:
            T[j] = false
            parentY[j] = NIL
            slack[j] = INF
            slackX[j] = NIL

        S[root] = true
        Add-X(root)

        while true:
            # --------------------------------------------------------
            # Step 1. Choose the smallest possible price movement.
            # --------------------------------------------------------
            delta = INF
            y0 = NIL

            for j = 1 to n:
                if T[j] == false and slack[j] < delta:
                    delta = slack[j]
                    y0 = j

            # --------------------------------------------------------
            # Step 2. Update prices.
            # --------------------------------------------------------
            for i = 1 to n:
                if S[i] == true:
                    pX[i] = pX[i] + delta

            for j = 1 to n:
                if T[j] == true:
                    pY[j] = pY[j] - delta
                else:
                    slack[j] = slack[j] - delta

            # Now y0 has zero slack, so there is a tight edge
            # from slackX[y0] to y0.
            T[y0] = true
            parentY[y0] = slackX[y0]

            # --------------------------------------------------------
            # Step 3. Either augment, or grow the alternating tree.
            # --------------------------------------------------------
            if matchY[y0] == NIL:
                Augment(y0)
                break
            else:
                x1 = matchY[y0]
                S[x1] = true
                Add-X(x1)

    return matchX
```

### 1.4 Subroutine `Add-X`

When a new $X$-vertex enters the alternating tree, we update the slack values of all $Y$-vertices not yet in the tree.

```text
Add-X(i):
    for j = 1 to n:
        if T[j] == false:
            reduced = c[i][j] - pX[i] - pY[j]

            if reduced < slack[j]:
                slack[j] = reduced
                slackX[j] = i
```

After this subroutine,
$$
slack[j]=\min_{x_i\in S}\{c[i][j]-p_X[i]-p_Y[j]\}
$$
for every $y_j\notin T$.

Thus `slack[j]` is exactly the amount by which we still need to move prices before some edge from the current tree to $y_j$ becomes tight.

### 1.5 Subroutine `Augment`

When an unmatched $Y$-vertex is reached by a tight edge, we have found an alternating path from a free $X$-vertex to a free $Y$-vertex. We flip the status of the edges along this path.

```text
Augment(y):
    while y != NIL:
        x = parentY[y]
        oldY = matchX[x]

        matchX[x] = y
        matchY[y] = x

        y = oldY
```

Here `parentY[y]` records which $X$-vertex is used to enter $y$. The variable `oldY` is the previous mate of $x$. Moving to `oldY` continues tracing the alternating path backward.

After the loop ends, the matching size has increased by exactly $1$.

### 1.6 Price Update in Formula Form

During one tree-growing phase, let $S\subseteq X$ and $T\subseteq Y$ be the current alternating tree sets.

The algorithm chooses
$$
\Delta=\min_{y_j\notin T} slack[j].
$$

Then it updates prices by
$$
p_X[i]\leftarrow p_X[i]+\Delta\qquad (x_i\in S),
$$
$$
p_Y[j]\leftarrow p_Y[j]-\Delta\qquad (y_j\in T),
$$
and leaves all other prices unchanged.

For every $y_j\notin T$, the stored slack is updated by
$$
slack[j]\leftarrow slack[j]-\Delta.
$$

This is not just an implementation trick. It is exactly the change in reduced cost for edges from $S$ to $Y\setminus T$.

---

## 2. Core Idea and Critical Procedures

### 2.1 Core Idea

The Hungarian algorithm repeatedly grows a matching while preserving a certificate of optimality.

The matching itself is the partial solution. The prices are the certificate. Feasible prices guarantee that every reduced cost is non-negative. If the final perfect matching consists only of tight edges, then its reduced cost is $0$, which is the smallest possible value.

So the algorithm works by maintaining two invariants:

1. all reduced costs are non-negative;
2. every matched edge has reduced cost $0$.

The only missing part is cardinality. Therefore, the algorithm repeatedly finds one more tight augmenting path. After $n$ augmentations, the matching is perfect, and the price certificate proves optimality.

### 2.2 Equality Graph and Alternating Tree

The **equality graph** is the graph formed only by tight edges:
$$
r[i][j]=0.
$$

Inside the equality graph, the algorithm tries to find an augmenting path.

The search starts from a free vertex $x_{root}$. It maintains an alternating tree:

- from $X$ to $Y$, it uses tight unmatched edges;
- from $Y$ to $X$, it uses matched edges backward.

If the tree reaches a free $Y$-vertex, then the path from the root to this free $Y$-vertex is an augmenting path.

Flipping the path increases the matching size by one.

### 2.3 Slack Values

Sometimes the current equality graph has no edge that can extend the alternating tree. Then we need to change prices to create new tight edges.

For every $y_j\notin T$, the slack value is
$$
slack[j]=\min_{x_i\in S}r[i][j].
$$

So `slack[j]` measures how far $y_j$ is from being reachable through a tight edge from the tree.

If
$$
slack[j]=0,
$$
then there exists some $x_i\in S$ such that $(x_i,y_j)$ is tight, and the tree can be extended to $y_j$.

If all slacks are positive, the algorithm decreases all slacks uniformly by updating the prices. The smallest slack becomes zero, which creates at least one new tight edge.

### 2.4 Why the Price Update Is Safe

Let
$$
\Delta=\min_{y_j\notin T}slack[j].
$$

After the price update, consider how the reduced cost
$$
r[i][j]=c[i][j]-p_X[i]-p_Y[j]
$$
changes.

There are four cases.

#### Case 1: $x_i\in S$ and $y_j\in T$

Both endpoint prices are changed:
$$
p_X[i]\leftarrow p_X[i]+\Delta,
$$
$$
p_Y[j]\leftarrow p_Y[j]-\Delta.
$$

Therefore
$$
\begin{aligned}
r'[i][j]
&=c[i][j]-(p_X[i]+\Delta)-(p_Y[j]-\Delta)\\
&=c[i][j]-p_X[i]-p_Y[j]\\
&=r[i][j].
\end{aligned}
$$

So reduced costs inside $S\times T$ do not change.

#### Case 2: $x_i\in S$ and $y_j\notin T$

Only the $X$-price is increased:
$$
r'[i][j]=r[i][j]-\Delta.
$$

Since
$$
r[i][j]\ge slack[j]\ge\Delta,
$$
we still have
$$
r'[i][j]\ge 0.
$$

At least one such edge becomes tight because $\Delta$ is chosen as the minimum slack.

#### Case 3: $x_i\notin S$ and $y_j\in T$

Only the $Y$-price is decreased:
$$
r'[i][j]=r[i][j]+\Delta.
$$

So the reduced cost remains non-negative.

#### Case 4: $x_i\notin S$ and $y_j\notin T$

No endpoint price changes, so
$$
r'[i][j]=r[i][j]\ge 0.
$$

Thus the price update never creates a negative reduced cost.

### 2.5 Why Matched Edges Stay Tight

Before the update, every matched edge is tight.

A matched edge can appear in the following ways.

If both endpoints are in the alternating tree, then the edge lies in $S\times T$, so its reduced cost does not change.

If both endpoints are outside the tree, neither price changes, so its reduced cost also does not change.

There cannot be a matched edge from $X\setminus S$ to $T$ inside the tree construction, because whenever a matched $Y$-vertex enters $T$, its matched $X$-vertex is immediately added to $S$.

Also, there cannot be a matched edge from $S$ to $Y\setminus T$, except for the free root which has no matched edge. Every non-root $X$-vertex enters $S$ through the matched edge of some $Y$-vertex already in $T$.

Therefore all old matched edges remain tight.

When an augmenting path is found, every new edge inserted into the matching is tight, because it was created by a zero-slack step. Hence the new matching also uses only tight edges.

### 2.6 Critical Procedures Summary

The important procedures are:

1. **Reduced-cost calculation**:
   $$
   r[i][j]=c[i][j]-p_X[i]-p_Y[j].
   $$

2. **Slack maintenance**:
   $$
   slack[j]=\min_{x_i\in S}r[i][j].
   $$

3. **Price update**:
   $$
   p_X[i]\leftarrow p_X[i]+\Delta\quad (x_i\in S),
   $$
   $$
   p_Y[j]\leftarrow p_Y[j]-\Delta\quad (y_j\in T).
   $$

4. **Tree growth**: when a zero-slack $Y$-vertex is found, add it to $T$; if it is matched, add its matched $X$-vertex to $S$.

5. **Augmentation**: when the tree reaches a free $Y$-vertex, flip the alternating path.

These steps are repeated until the matching has size $n$.

---

## 3. Correctness, Time Complexity, and Space Complexity

### 3.1 Lemma 1: Feasible Prices Give Non-negative Reduced Costs

The initialization sets
$$
p_X[i]=\min_j c[i][j],\qquad p_Y[j]=0.
$$

Therefore
$$
r[i][j]=c[i][j]-p_X[i]-p_Y[j]
=c[i][j]-\min_k c[i][k]\ge 0.
$$

So the algorithm starts with feasible prices.

By Section 2.4, every price update preserves
$$
r[i][j]\ge 0
$$
for all $i,j$.

Hence prices are feasible throughout the whole algorithm.

### 3.2 Lemma 2: The Matching Always Uses Only Tight Edges

Initially the matching is empty, so the statement is true.

Assume before one augmentation every matched edge is tight.

During the alternating-tree search, the price update preserves tightness of old matched edges, as explained in Section 2.5.

When a new $Y$-vertex is added to the tree, it is reached through a zero-slack edge, so that edge is tight.

If this $Y$-vertex is free, the algorithm augments along the path from the free root to it. This path consists only of tight edges:

- forward edges from $X$ to $Y$ are zero-slack tight edges;
- backward edges from $Y$ to $X$ are old matched tight edges.

After flipping the path, every edge in the new matching is still tight.

Therefore, by induction, the matching always uses only tight edges.

### 3.3 Lemma 3: Each Round Finds an Augmenting Path

In one round, the algorithm starts from a free $X$-vertex.

The alternating tree satisfies the following property:
$$
|S|=|T|+1
$$
as long as no free $Y$-vertex has been reached.

This is because the root is a free $X$-vertex, and every matched $Y$-vertex added to $T$ contributes exactly one matched $X$-vertex to $S$.

Each inner-loop iteration adds a new $Y$-vertex to $T$.

If the added $Y$-vertex is free, an augmenting path has been found.

Otherwise, its matched $X$-vertex is added to $S$, and the search continues.

Since there are only $n$ vertices in $Y$, the loop cannot continue forever. If every $Y$-vertex in $T$ were matched, then the relation $|S|=|T|+1$ would eventually force $|S|>n$, impossible. Therefore a free $Y$-vertex must be reached.

Thus every round finds an augmenting path.

### 3.4 Lemma 4: The Algorithm Produces a Perfect Matching

The algorithm starts with an empty matching.

By Lemma 3, each round finds an augmenting path. Flipping an augmenting path increases the matching size by exactly $1$.

There are $n$ rounds, so the final matching has size $n$.

In a bipartite graph with $n$ vertices on each side, a matching of size $n$ is a perfect matching.

### 3.5 Lemma 5: A Perfect Tight Matching Is Minimum-cost

Let $M$ be the final perfect matching.

By Lemma 1, all reduced costs are non-negative:
$$
r[i][j]\ge 0.
$$

By Lemma 2, every edge of $M$ is tight:
$$
r[i][j]=0\qquad ((x_i,y_j)\in M).
$$

Therefore
$$
\sum_{(x_i,y_j)\in M}r[i][j]=0.
$$

No perfect matching can have negative total reduced cost, since all individual reduced costs are non-negative. Thus $M$ has minimum total reduced cost.

For any perfect matching $N$,
$$
\sum_{(x_i,y_j)\in N}r[i][j]
=
\sum_{(x_i,y_j)\in N}c[i][j]
-\sum_i p_X[i]
-\sum_j p_Y[j].
$$

The last two terms are constants independent of $N$.

Therefore minimizing reduced cost is equivalent to minimizing original cost. Hence $M$ is a minimum-cost perfect matching.

### 3.6 Theorem: Correctness of the Hungarian Algorithm

From Lemma 1, the algorithm always keeps feasible prices.

From Lemma 2, the current matching always consists only of tight edges.

From Lemma 4, the algorithm terminates with a perfect matching.

From Lemma 5, a perfect matching consisting only of tight edges under feasible prices is minimum-cost.

Therefore the Hungarian algorithm returns a minimum-cost perfect matching.

### 3.7 Time Complexity

There are exactly $n$ augmentation rounds.

In one round:

1. initializing arrays takes $O(n)$ time;
2. choosing the minimum slack scans all $Y$-vertices, which costs $O(n)$;
3. updating prices and slacks costs $O(n)$;
4. adding a new $X$-vertex calls `Add-X`, which scans all $Y$-vertices and costs $O(n)$.

The inner loop adds at least one new $Y$-vertex each time, so it runs at most $n$ times in one round.

Therefore one augmentation round costs
$$
O(n^2).
$$

Since there are $n$ rounds, the total running time is
$$
O(n^3).
$$

This improves over the generic min-cost max-flow bound $O(mnk)$ for dense bipartite matching. When $m=\Theta(n^2)$ and $k=n$, that bound becomes
$$
O(n^4),
$$
while the Hungarian algorithm runs in
$$
O(n^3).
$$

### 3.8 Space Complexity

The input cost matrix uses
$$
O(n^2)
$$
space.

The algorithm additionally stores only one-dimensional arrays:
$$
p_X,p_Y,matchX,matchY,S,T,slack,slackX,parentY.
$$

Each of them has length $n$, so the extra space is
$$
O(n).
$$

Therefore the total space complexity is
$$
O(n^2)
$$
including the input matrix, and
$$
O(n)
$$
extra space beyond the input.

---

## 4. Max-cost Max-matching as Min-cost Perfect-matching

### 4.1 Original Problem

Let
$$
G=(A,B,E)
$$
be a bipartite graph, where
$$
|A|=a,\qquad |B|=b.
$$

Each edge $e\in E$ has a profit or weight
$$
w(e).
$$

The **max-cost max-matching** problem is interpreted lexicographically:

1. first maximize the cardinality of the matching;
2. among all maximum-cardinality matchings, maximize the total profit
   $$
   w(M)=\sum_{e\in M}w(e).
   $$

We will formulate this problem as a min-cost perfect-matching problem.

### 4.2 Balancing the Graph with Dummy Vertices

Create a new balanced bipartite graph
$$
G'=(A',B',E')
$$
as follows.

Add $b$ dummy vertices to the left side:
$$
A'=A\cup A_D,
\qquad |A_D|=b.
$$

Add $a$ dummy vertices to the right side:
$$
B'=B\cup B_D,
\qquad |B_D|=a.
$$

Then
$$
|A'|=a+b=|B'|.
$$

Let
$$
N=a+b.
$$

The dummy vertices allow unmatched original vertices to be matched to dummy vertices, so every original matching can be represented as a perfect matching in the new graph.

### 4.3 Choosing the Constants

Define
$$
W=\sum_{e\in E}|w(e)|.
$$

Choose
$$
K=W+1.
$$

The constant $K$ is used to make matching cardinality more important than total profit.

Also choose a very large forbidden-edge cost
$$
H=(N+1)(K+W).
$$

The constant $H$ is used for missing real-real edges.

### 4.4 Cost Construction

For every original edge $(u,v)\in E$, where $u\in A$ and $v\in B$, set
$$
c'(u,v)=-K-w(u,v).
$$

For every missing real-real pair $(u,v)\notin E$, where $u\in A$ and $v\in B$, set
$$
c'(u,v)=H.
$$

For every edge touching at least one dummy vertex, set
$$
c'(u,v)=0.
$$

Equivalently, the new cost matrix is:

```text
For u in A and v in B:
    if (u, v) is an original edge:
        c'(u, v) = -K - w(u, v)
    else:
        c'(u, v) = H

For every pair (u, v) where u or v is dummy:
    c'(u, v) = 0
```

Now solve the min-cost perfect-matching problem on $G'$.

After obtaining a perfect matching $P$ in $G'$, discard all dummy edges. The remaining original real-real edges form the matching returned for $G$.

### 4.5 Every Original Matching Can Be Extended

Take any matching $M$ in the original graph $G$.

Every unmatched vertex in $A$ can be matched to a distinct dummy vertex in $B_D$.

Every unmatched vertex in $B$ can be matched from a distinct dummy vertex in $A_D$.

After these matches are made, the remaining dummy vertices can be matched to each other.

Since we added enough dummy vertices on both sides, this always creates a perfect matching in $G'$.

Therefore every original matching has at least one corresponding perfect matching in $G'$.

### 4.6 Every Valid Perfect Matching Gives an Original Matching

Conversely, take any perfect matching $P$ in $G'$ that does not use missing real-real edges of cost $H$.

Keep only the edges of $P$ whose endpoints are both original vertices, one in $A$ and one in $B$.

Because $P$ is a matching, no original vertex is used more than once.

Because missing real-real edges are not used, every remaining real-real edge belongs to $E$.

Thus the remaining edges form a valid matching in the original graph $G$.

The dummy edges simply represent original vertices that are left unmatched.

### 4.7 Why the Cost Represents Max-cost Max-matching

Let $M$ be the original matching represented by a perfect matching $P$ in $G'$.

All dummy edges have cost $0$, and every selected original edge $e\in M$ has cost
$$
-K-w(e).
$$

Therefore
$$
\begin{aligned}
c'(P)
&=\sum_{e\in M}(-K-w(e))\\
&=-K|M|-w(M).
\end{aligned}
$$

So minimizing $c'(P)$ is equivalent to maximizing
$$
K|M|+w(M).
$$

Now compare two original matchings $M_1$ and $M_2$.

If
$$
|M_1|>|M_2|,
$$
then
$$
|M_1|-|M_2|\ge 1.
$$

Also,
$$
|w(M_1)-w(M_2)|\le W<K.
$$

Hence
$$
K|M_1|+w(M_1)>K|M_2|+w(M_2).
$$

So the transformed objective always prefers larger cardinality, regardless of profits.

If
$$
|M_1|=|M_2|,
$$
then the cardinality term is the same, and comparing
$$
K|M|+w(M)
$$
is exactly the same as comparing
$$
w(M).
$$

Thus, after maximum cardinality is enforced, the transformed objective chooses the matching with maximum total profit.

### 4.8 Why Missing Edges Are Not Chosen

There is always a perfect matching in $G'$ with cost $0$: match all original vertices to dummy vertices and match the remaining dummy vertices to each other.

For every real original edge $e\in E$,
$$
c'(e)=-K-w(e).
$$

Since
$$
|w(e)|\le W,
$$
we have
$$
c'(e)\ge -K-W.
$$

A perfect matching contains exactly $N$ edges. If it used one missing real-real edge of cost $H$, then even after adding the most negative possible contribution from all other edges, its total cost would be at least
$$
H-(N-1)(K+W)>0,
$$
because
$$
H=(N+1)(K+W).
$$

But a perfect matching of cost $0$ already exists. Therefore a min-cost perfect matching will never use a missing real-real edge.

### 4.9 Correctness of the Formulation

The construction has the following properties.

1. Every original matching can be extended to a perfect matching in $G'$.
2. Every minimum perfect matching in $G'$ avoids missing real-real edges of cost $H$.
3. Every valid perfect matching in $G'$ corresponds to an original matching in $G$.
4. The transformed cost is
   $$
   c'(P)=-K|M|-w(M).
   $$
5. Since $K>W$, minimizing $c'(P)$ first maximizes $|M|$.
6. Among matchings with maximum cardinality, minimizing $c'(P)$ maximizes $w(M)$.

Therefore, solving the min-cost perfect-matching problem on $G'$ gives exactly a max-cost max-matching in the original graph $G$.


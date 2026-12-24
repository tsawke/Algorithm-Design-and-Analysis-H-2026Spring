# ADA-H - Assignment - II

**Name:** ***

**Student ID:** ***

**Date:** 2026.04.06

## 0. Note on the lecture notes

Before the assignment, let me point out two small issues in the notes, since the assignment explicitly warns that typos may exist.

1. In Figure 5, the procedure `weight(u,v)` should clearly return the computed weight `w`, not `u`.
2. In Section 5.2, the branch test `if in[u] = null` is conceptually better read as a test on the current super-vertex containing \(u\). The notes themselves remark that it could be replaced by `in[b] = null`, where \(b = find(u)\).

### 0.1 Why Section 5.1 is a very good starting point

Section 5.1 is the most valuable part of the notes because it does **not** start with code. Instead, it first explains the right invariant.

The ordinary Chu--Liu/Edmonds view is:

- every non-root vertex chooses its cheapest incoming edge;
- if a cycle appears, contract it;
- recurse;
- then expand.

That description is correct, but operationally messy: many vertices are "unfinished" at the same time, and it is not immediately obvious how to detect cycles efficiently or how to organize contractions.

The key simplification in Section 5.1 is to force the chosen edges to always form **one directed path**
$$
v_0 \leftarrow v_1 \leftarrow \cdots \leftarrow v_k.
$$
Now every step has only three possibilities:

1. the cheapest edge entering the current front vertex is a self-loop in the contracted graph, so discard it;
2. it comes from a vertex not on the path, so extend the path;
3. it comes from a vertex already on the path, so a directed cycle is formed and must be contracted.

This path invariant is what makes the whole implementation manageable. It turns global cycle detection into a local event at the current path front.

---

## 1. Describe the algorithm's implementation in my own words

### 1.1 Problem statement and the algorithmic goal

We are given a weighted directed graph \(G=(V,E,w)\) and a root \(r\). We want a **minimum-cost arborescence** (or **minimum directed spanning tree**) rooted at \(r\). Such a solution contains exactly one incoming edge for every vertex except \(r\), and it is acyclic.

The classical Edmonds algorithm is based on the following idea:

- for every vertex \(v \neq r\), try to take the cheapest edge entering \(v\);
- if these chosen edges are acyclic, they already form the optimum;
- otherwise they contain a directed cycle \(C\);
- contract \(C\) into one super-vertex, modify costs of edges entering \(C\), solve the smaller instance, and then expand the contraction.

The challenge is therefore not the high-level correctness, but how to make the process fast.

### 1.2 My cleaned-up view of the \(O(m\log n)\) implementation

I will describe the implementation in two phases:

1. a **root-independent contraction phase**;
2. a **root-dependent expansion phase**.

This is exactly the conceptual split emphasized in the notes, and it is extremely useful. The contraction phase can be reused for many different roots, while expansion for one chosen root takes only linear time.

#### 1.2.1 Main invariant during contraction

At all times, the selected edges form a path
$$
v_0 \leftarrow v_1 \leftarrow \cdots \leftarrow v_k,
$$
where each \(v_i\) is either an original vertex or a super-vertex created by earlier contractions.

We keep a pointer \(a\) to the current path front \(v_k\). The algorithm repeatedly looks for the cheapest edge entering \(a\).

- If that edge comes from outside the path, we extend the path.
- If it comes from inside the path, we have just discovered a directed cycle.
- If it has become a self-loop because of previous contractions, we ignore it and extract the next candidate.

The contraction phase ends only when the entire graph has collapsed into one super-vertex.

#### 1.2.2 Why the root is ignored during contraction

This is a subtle but important design choice.

If we treated the root specially during contraction, the path invariant would break as soon as the path reached the root. By ignoring the root temporarily, the contraction phase becomes uniform and simpler. Only later, in expansion, do we decide which contractions should be opened so that the final tree has indegree \(0\) at the specified root \(r\).

### 1.3 The contraction phase in my own words

#### 1.3.1 Initialization

Create a vertex object for every original vertex. For every edge \((u,v)\in E\), insert it into the heap \(P[v]\).

Then choose an arbitrary start vertex \(a\).

#### 1.3.2 Repeatedly grow or contract the path

While \(P[a]\) is not empty:

1. Extract the minimum edge \((u,v)\) from \(P[a]\).
2. Let \(b = find(u)\), the current super-vertex containing the tail.
3. If \(b=a\), then \((u,v)\) is a self-loop in the current contracted graph. Discard it and continue.
4. Otherwise record that this is the chosen incoming edge of \(a\):
   - `in[a] = (u,v)`
   - `prev[a] = b`
5. Now there are two possibilities:
   - if \(b\) is not already on the current path, extend the path by setting \(a \leftarrow b\);
   - otherwise the new edge closes a directed cycle along the path.

#### 1.3.3 Contracting a newly found cycle

Suppose the new edge closes a cycle
$$
x_1 \leftarrow x_2 \leftarrow \cdots \leftarrow x_t \leftarrow x_1.
$$
Create a fresh super-vertex \(c\).

For each \(x_i\) on the cycle:

1. set `parent[x_i] = c`;
2. append \(x_i\) to `children[c]`;
3. lazily decrease all keys in \(P[x_i]\) by \(w(\mathrm{in}[x_i])\);
4. meld \(P[x_i]\) into \(P[c]\).

After this, replace the whole cycle by \(c\) and continue from \(a=c\).

Because a contraction reduces the number of current vertices by at least one, only \(O(n)\) contractions can happen.

### 1.4 The expansion phase in my own words

Once contraction ends, we have one big contraction tree recording all nested cycle contractions.

Now the specified root \(r\) matters.

#### 1.4.1 First dismantle the ancestors of the root

Follow parent pointers from \(r\) upward to the top super-vertex. For every super-vertex on that path, break it open so that the child containing \(r\) stays on the root side and every sibling becomes the root of its own remaining contraction subtree.

This is what the `dismantle(r)` procedure does.

Intuitively, every cycle containing \(r\) must lose its chosen incoming edge, because in the final arborescence the root must have indegree \(0\).

#### 1.4.2 Process the remaining contraction subtrees

Whenever a super-vertex \(c\) becomes exposed as a root of some remaining contraction subtree, the edge `in[c] = (u,v)` tells us which descendant \(v\) should keep the external incoming edge.

So we:

1. assign \((u,v)\) as the final incoming edge of \(v\);
2. dismantle the path from \(v\) upward inside the contraction tree.

This recursively decides which one edge must be dropped from each contracted cycle.

A very nice point, illustrated by Figure 9 in the notes, is that keeping one external edge may force us to delete **a whole chain** of cycle edges in nested contractions. The dismantle procedure handles this automatically.

### 1.5 Why the algorithm is correct

I will not reprove Edmonds' theorem from scratch, but I will explain why this implementation matches it.

#### 1.5.1 Correct local choice

Whenever the algorithm selects an edge entering the current path front, it is selecting the minimum reduced-cost incoming edge of the current super-vertex.

#### 1.5.2 Correct contraction rule

When a directed cycle of chosen cheapest incoming edges is formed, Edmonds' theorem says we may contract it, provided that every edge entering that cycle has its cost reduced by the cost of the chosen edge entering the same cycle vertex.

That is exactly what the lazy heap offsets implement.

#### 1.5.3 Correct expansion rule

After solving the contracted instance, the edge entering a super-vertex tells us which vertex inside the cycle should **not** keep its original chosen cycle edge. All other chosen cycle edges are restored. Repeating this in reverse contraction order reconstructs an optimum arborescence in the original graph.

So the data structures only make Edmonds' algorithm faster; they do not change the optimization logic.

---

## 2. Fill out the missing details about the underlying data structures

### 2.1 Vertex objects and the contraction tree

We keep an explicit object for every original vertex and every super-vertex ever created.

For each such object \(x\), we store:

- `in[x]`: the selected incoming edge of \(x\) during contraction;
- `prev[x]`: the previous vertex on the current path;
- `parent[x]`: the super-vertex that absorbed \(x\);
- `children[x]`: the list of vertices/super-vertices that were contracted to create \(x\).

These `parent` and `children` pointers form a **contraction tree** (more precisely, a forest that later becomes a tree rooted at the final super-vertex). This tree is essential in the expansion phase.

### 2.2 Disjoint set union for current super-vertices

The endpoints of original edges are **not** rewritten after each contraction. That would be too expensive.

Instead, when an original edge \((u,v)\) is extracted from a heap, we ask:

- which current super-vertex contains \(u\)?
- which current super-vertex contains \(v\)?

To answer this efficiently, we use a **disjoint set union** (DSU, union-find) with path compression.

For contraction only, we need the operation
$$
find(x) = \text{the current top-level super-vertex containing } x.
$$

This lets us test whether an extracted edge has become a self-loop:
$$
find(u)=find(v).
$$
If yes, the edge is useless in the current contracted graph and we discard it.

A standard implementation with path compression makes all finds almost constant amortized time:
$$
O(\alpha(n))
$$
per operation, where \(\alpha\) is the inverse Ackermann function.

### 2.3 Priority queues of incoming edges

For every current super-vertex \(x\), we keep a meldable priority queue \(P[x]\) containing all original edges whose head lies in \(x\).

The notes mention binomial heaps. That is a fine choice. For concreteness, I will explain the operations assuming a **binomial heap**:

- `meld(H1,H2)`: merge the root lists by degree and then repeatedly link equal-degree trees, exactly like carrying in binary addition;
- `extract-min(H)`: scan the root list to find the minimum root, remove that root, reverse its children into a second heap, and meld back;
- `insert(e,H)`: create a one-node heap for \(e\) and meld it with \(H\).

The important asymptotic facts are:

- `meld` takes \(O(\log n)\);
- `extract-min` takes \(O(\log n)\);
- `insert` takes \(O(1)\) amortized if implemented as meld with a singleton heap, or \(O(\log n)\) worst case.

Any comparison-based meldable heap with these bounds would work.

### 2.4 How to realize cost adjustment cleanly

This is the part I would explain differently from the notes.

The notes introduce a value `const[x]` and define a function `weight(u,v)` that walks upward through parents and adds all relevant constants. That is mathematically correct, but for implementation clarity there is a simpler view:

> whenever a cycle is contracted, every edge entering a member of that cycle should have the same constant subtracted from its key, namely the weight of the chosen incoming edge of that member.

So instead of recomputing `weight(u,v)` from scratch every time, we can maintain a **lazy additive tag** on each heap.

Suppose a cycle contains super-vertices \(x_1,x_2,\dots,x_t\), and `in[x_i]` is the chosen cheapest incoming edge of \(x_i\). Before melding \(P[x_i]\) into the new heap \(P[c]\), we add the heap-wide offset
$$
-w(\mathrm{in}[x_i])
$$
to \(P[x_i]\).

That exactly implements Edmonds' cost transformation: every edge that used to enter \(x_i\) now enters the cycle-super-vertex \(c\), and its reduced cost should be
$$
w'(e)=w(e)-w(\mathrm{in}[x_i]).
$$

After this lazy adjustment, all heaps can be melded into \(P[c]\).

This is equivalent to the notes' `const` mechanism, but much easier to reason about in an actual implementation.

### 2.5 Why meld is so important

If we contracted a cycle and then physically reinserted every incoming edge of every cycle vertex into a new heap, one contraction could already cost linear time in the number of incident edges. Over many contractions this would be too slow.

Meldable heaps solve this: the new heap of a super-vertex is obtained by
$$
P[c] = meld(P[x_1],P[x_2],\dots,P[x_t]).
$$
So edges are **not copied**. We only relink heap structure.

This is the main data-structural reason the algorithm can be near-linear up to the \(\log n\) factor.

### 2.6 What exactly was missing from the lecture notes?

Here is a concise summary of the details that had to be filled in.

1. **How to meld efficiently.**  
   We need a comparison-based meldable heap; a binomial heap works because it supports `meld` and `extract-min` in \(O(\log n)\).

2. **How to implement the reduced costs efficiently.**  
   The notes define `const` and `weight(u,v)` abstractly. A clean concrete implementation is to attach lazy additive offsets to heaps before melding them.

3. **How to find current endpoints.**  
   Because edge endpoints are never rewritten after contractions, we need DSU to recover the current super-vertex containing an original endpoint.

4. **Why cycle detection is cheap.**  
   The path invariant means we do not need general-purpose dynamic cycle detection. We only need to know whether the tail of the chosen incoming edge already lies on the current path.

5. **Why expansion is only linear.**  
   The contraction tree stores the full nesting structure of contractions, so expansion only traverses this tree and never touches all edges again.

---

## 3. Explain why the time complexity is \(O(m\log n)\)

### 3.1 Number of super-vertices

We start with \(n\) original vertices. Every contraction creates one new super-vertex and reduces the number of current vertices by at least one. Therefore the number of new super-vertices is at most \(n-1\).

Hence the total number of vertex objects ever created is
$$
O(n).
$$

### 3.2 Heap melds

Every contraction performs several melds, one for each member of the contracted cycle. But a super-vertex becomes a child of another super-vertex only once, so its heap is melded upward only once.

Hence the total number of meld operations is \(O(n)\).

With a binomial heap, each meld costs \(O(\log n)\), so the total meld cost is
$$
O(n\log n).
$$

### 3.3 Extract-min operations

This is the bottleneck.

Each time we call `extract-min`, one edge is removed from some heap forever. Extracted edges are never reinserted. Therefore the total number of extract-min operations over the entire contraction phase is at most \(m\).

Each extract-min costs \(O(\log n)\), so the total cost is
$$
O(m\log n).
$$

This already dominates the total running time.

### 3.4 Self-loop tests and DSU finds

After extracting an edge \((u,v)\), we use `find` to determine whether it has become a self-loop in the current contracted graph.

There are at most \(m\) such checks. With path compression (and union by rank/size, if used), the total cost is
$$
O(m\,\alpha(n)).
$$

Since \(\alpha(n) \ll \log n\), this is dominated by \(O(m\log n)\).

### 3.5 Bookkeeping inside contractions

Setting parent pointers, recording `in`, maintaining `prev`, and appending to `children` all happen only when a vertex/super-vertex is first absorbed into a larger super-vertex.

So the total bookkeeping cost over the whole contraction phase is
$$
O(n).
$$

If we include queue/list overheads for expansion, the bound remains linear.

### 3.6 Expansion phase

During expansion, each original vertex or super-vertex is dismantled at most once, and each parent-child relation in the contraction tree is traversed only a constant number of times.

Therefore expansion costs
$$
O(n).
$$

### 3.7 Total

Adding everything together,
$$
O(m\log n) + O(n\log n) + O(m\alpha(n)) + O(n).
$$
Because \(m \ge n-1\) in any strongly connected graph of interest, this simplifies to
$$
O(m\log n).
$$

That is the claimed running time.

---

## 4. What is the space complexity?

### 4.1 Edge storage

Each original edge is stored once as one heap item. Even though heaps are melded many times, edges are never duplicated.

So edge storage is
$$
O(m).
$$

### 4.2 Vertex/super-vertex storage

There are \(n\) original vertices and at most \(n-1\) super-vertices created by contractions. For each such object we store constant-size fields plus adjacency in the contraction tree.

Thus total vertex-object storage is
$$
O(n).
$$

### 4.3 Contraction tree and auxiliary arrays

The arrays or maps `in`, `prev`, `parent`, `children`, DSU parent/rank arrays, and the expansion work list \(R\) all use linear space in the number of vertex objects, hence
$$
O(n).
$$

### 4.4 Total space

Therefore the total space complexity is
$$
O(m+n).
$$

This is asymptotically optimal up to constants, since the input itself already has size \(\Theta(m+n)\).

---

## 5. Challenging extra part: what changes in the \(O(m+n\log n)\) algorithm?

### 5.1 Why the \(O(m\log n)\) algorithm still has an extra \(\log n\) on every extracted edge

The \(O(m\log n)\) implementation pays \(\Theta(\log n)\) for **every extracted edge**, even if that edge is later discovered to be a dead self-loop. Since as many as \(m\) edges may be extracted, this gives the \(m\log n\) term.

### 5.2 How to improve this to \(O(m+n\log n)\)

To improve this to
$$
O(m+n\log n),
$$
one must avoid charging \(\log n\) to every edge elimination.

At a high level, the improved algorithm does two things better:

1. it ensures that each edge is processed only \(O(1)\) times outside the heap bottleneck;
2. it reduces the number of genuinely expensive priority-queue events from \(\Theta(m)\) to \(O(n)\).

So the cost becomes:

- \(O(m)\) for scanning/filtering/discarding edges overall;
- \(O(n\log n)\) for the smaller number of expensive structural operations.

### 5.3 Interpretation of the improvement

In other words, the \(O(m+n\log n)\) algorithm is not based on a different optimization principle; it is based on a more sophisticated treatment of the same contraction process so that dead edges are not all forced through a full \(\log n\)-cost extract-min pipeline.

### 5.4 Final concise conclusion

The efficient implementation succeeds because it separates the **combinatorial idea** from the **data-structural work**.

- Combinatorially, it is still Edmonds' cycle contraction algorithm.
- Structurally, it uses a path invariant, a contraction tree, DSU for current representatives, and meldable heaps for incoming edges.
- The only truly expensive step is removing edges from heaps, and each edge can be removed at most once.

Therefore:
$$
\text{time complexity} = O(m\log n), \qquad \text{space complexity} = O(m+n).
$$

That is the clean reason the implementation is much faster than the \(O(mn)\) textbook version while remaining faithful to Edmonds' original contraction idea.

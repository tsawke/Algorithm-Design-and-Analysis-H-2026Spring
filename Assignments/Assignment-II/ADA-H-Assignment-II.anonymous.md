# ADA-H - Assignment - II

**Name:** ***

**Student ID:** ***

**Date: **2026.04.06

## 0. Note on the lecture notes

Before the assignment, let me point out two small issues in the notes, since the assignment explicitly warns that typos may exist.

1. In Figure 5, the procedure `weight(u,v)` should clearly return the computed weight `w`, not `u`.
2. In Section 5.2, the branch test `if in[u] = null` is conceptually better read as a test on the current super-vertex containing \(u\). The notes themselves remark that it could be replaced by `in[b] = null`, where \(b = find(u)\).

### 0.1 Why Section 5.1 is a very good starting point

Section 5.1 is the most valuable part of the notes because it does **not** start with code. Instead, it first explains the right invariant.

The ordinary Chu-Liu/Edmonds view is:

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

### 1.0 More informal description (additionally)

#### **Chu-Liu** DMST:

We can keep repeating this process:

- **Choose the minimum incoming edge for every vertex except the root.**
- If some non-root vertex has no incoming edge, then DMST does not exist.
- If the chosen edges contain cycle(s), we can contract every cycle into one component and rebuild the graph, relabel the weight, then recurse on the contracted graph.

#### **Tarjan** DMST:

Recall all the operations in Chu-Liu DMST, we need:

- Query minimum.
- Subtract a number from several vertices.
- Union some sets.

For the first and last operation, meldable heap can easily maintain, and the second operation can be achieved via lazytag.

For details, we maintain a incoming-edge heap for each node, and using DSU to maintain which concentration a node is belonged.

The rest are similar to Chu-Liu.

The following is a **formal** description.

### 1.1 Problem statement and the algorithmic goal

We are given a weighted directed graph \(G=(V,E,w)\) and a root \(r\). We want a **minimum-cost arborescence** (or **minimum directed spanning tree**) rooted at \(r\). Such a solution contains exactly one incoming edge for every vertex except \(r\), and it is acyclic.

The classical Chu-Liu algorithm is based on the following idea:

- for every vertex \(v \neq r\), try to take the cheapest edge entering \(v\);
- if these chosen edges are acyclic, they already form the optimum;
- otherwise they contain a directed cycle \(C\);
- contract \(C\) into one super-vertex, modify costs of edges entering \(C\), solve the smaller instance, and then expand the contraction.

The challenge is therefore not the high-level correctness, but how to make the process fast.

### 1.2 Cleaned-up view of the \(O(m\log n)\) implementation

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

### 1.3 The contraction phase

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

### 1.4 The expansion phase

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

I will not reprove Chu-Liu' theorem from scratch, but I will explain why this implementation matches it.

#### 1.5.1 Correct local choice

Whenever the algorithm selects an edge entering the current path front, it is selecting the minimum reduced-cost incoming edge of the current super-vertex.

#### 1.5.2 Correct contraction rule

When a directed cycle of chosen cheapest incoming edges is formed, Chu-Liu' theorem says we may contract it, provided that every edge entering that cycle has its cost reduced by the cost of the chosen edge entering the same cycle vertex.

That is exactly what the lazy heap offsets implement.

#### 1.5.3 Correct expansion rule

After solving the contracted instance, the edge entering a super-vertex tells us which vertex inside the cycle should **not** keep its original chosen cycle edge. All other chosen cycle edges are restored. Repeating this in reverse contraction order reconstructs an optimum arborescence in the original graph.

So the data structures only make Chu-Liu' algorithm faster; they do not change the optimization logic.

---

## 2. Fill out the missing details about the underlying data structures

### 2.1 Vertex objects and the contraction tree

We keep an explicit object for every original vertex and every super-vertex ever created. 

For each such object \(x\), we store `in[x]`, `prev[x]`, `parent[x]`, and `children[x]`, where `in[x]` records the currently selected incoming edge, `prev[x]` supports tracing the current path for cycle detection, and `parent[x]` together with `children[x]` records the contraction history.

These `parent` and `children` pointers form a **contraction tree** (more precisely, a forest that later becomes a tree rooted at the final super-vertex). This tree is essential in the expansion phase. After all contractions are finished, we do not need to reconsider all original edges; instead, we only traverse the contraction tree and, for each contracted cycle, decide which entering edge is kept and which internal chosen edge is removed. Therefore, the expansion phase is linear in the size of the contraction tree.

   ### 2.2 Disjoint set union for current super-vertices

   The endpoints of original edges are **not** rewritten after each contraction. That would be too expensive.

   Instead, when an original edge \((u,v)\) is extracted from a heap, we ask:

   - which current super-vertex contains \(u\)?
   - which current super-vertex contains \(v\)?

   To answer this efficiently, we use a **disjoint set union** (**DSU**, a.k.a. **Union-Find** / **UnionFind**) with path compression.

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

   It is useful to be very explicit about why DSU is needed here.

   When a cycle is contracted, we create a new super-vertex \(c\). However, the old edges in the heaps are still stored with their **original** endpoints. So an old edge that was originally \((u,v)\) may now really mean "an edge from the current super-vertex containing \(u\) to the current super-vertex containing \(v\)." DSU is exactly the structure that answers this question quickly.

   So, after several contractions, the algorithm never trusts the raw endpoints of an extracted edge directly. It always interprets them through
$$
   (\,find(u),\,find(v)\,).
$$

   This is also the reason why the lecture notes sometimes conceptually test conditions on the **current super-vertex** containing a vertex, not on the old original vertex object itself. DSU is what turns that conceptual statement into an efficient implementation.

   In practice, DSU supports two operations:

   - `find(x)`: return the representative of the current set containing \(x\);
   - `union(x,y)`: merge two sets when they are known to belong to the same newly created super-vertex.

   After a cycle is contracted into a new super-vertex \(c\), all vertices or super-vertices on that cycle should henceforth belong to the same DSU set represented by \(c\). With path compression (and optionally union by size/rank), this maintenance cost is negligible compared with heap operations.

   So DSU has one very specific job in this algorithm:

      1. map every original endpoint to its current super-vertex;
      2. detect stale self-loops quickly;
      3. avoid physically rewriting edges after every contraction.

   ### 2.3 Priority queues of incoming edges

For every current super-vertex \(x\), we keep a comparison-based meldable priority queue \(P[x]\) containing the original edges whose head currently lies in \(x\). This is exactly the viewpoint of the lecture notes: the key of an edge \((u,v)\) is not necessarily stored as a fixed explicit number, but is interpreted through the current reduced-cost function, denoted in the notes by `weight(u,v)`.

The lecture notes mention binomial heaps, and they are a natural fit here because the crucial extra operation is `meld`: when a cycle is contracted, the new super-vertex must inherit the incoming-edge queues of all vertices on that cycle, and these queues should be combined efficiently rather than rebuilt from scratch.

Concretely, for a binomial heap:
- `meld(H1,H2)`: merge the root lists by degree and repeatedly link equal-degree trees;
- `extract-min(H)`: find and remove the minimum root, reverse its children into a second heap, and meld back;
- `insert(e,H)`: insert a new edge, e.g. by melding \(H\) with a singleton heap.

A leftist tree is also a valid alternative implementation with the same asymptotic support for `meld` and `extract-min`; I mention it only as an additional implementation option, not as a change to the algorithmic idea in the notes.

   The important asymptotic facts are:

   - `meld` takes \(O(\log n)\);
   - `extract-min` takes \(O(\log n)\);
   - `insert` takes \(O(1)\) amortized if implemented as meld with a singleton heap, or \(O(\log n)\) worst case.

   The reason binomial heaps fit the lecture notes is that after a cycle is contracted, we must combine several heaps
$$
   P[x_1],P[x_2],\dots,P[x_t]
$$
   into a new heap \(P[c]\), and a binomial heap does exactly this efficiently.

   However, a **leftist tree** is also a perfectly valid implementation here, and in many algorithmic implementations it is easier to code than a binomial heap.

   A leftist tree is a binary tree heap with the following properties:

   - the heap-order property: the key of a node is no larger than the keys of its children;
   - the leftist property: the null-path-length (or rank) of the left child is at least that of the right child.

   If we denote the null-path-length by `dist`, then a node stores:

   - its key;
   - pointers `left` and `right`;
   - `dist`, usually defined by
     $$
     dist(x)=dist(\text{right child of }x)+1;
     $$
   - optionally a lazy tag, if we want fast heap-wide key adjustment.

   The key operation of a leftist tree is `meld(a,b)`:

   1. if one heap is empty, return the other;
   2. compare the two roots and keep the smaller root as the new root;
   3. recursively meld the other heap into the **right** subtree of that root;
   4. if the leftist property is violated, swap the left and right children;
   5. update `dist`.

   This is efficient because the right spine of a leftist tree is short; in fact, its length is \(O(\log n)\). Therefore:

   - `meld` takes \(O(\log n)\);
   - `extract-min` removes the root and melds its two children, so it also takes \(O(\log n)\);
   - `insert` is just `meld(singleton, H)`, so it takes \(O(\log n)\).

   Thus, from the algorithmic point of view, both binomial heaps and leftist trees satisfy the needed interface.

   The important point is that the algorithm does **not** depend on some special theorem about binomial heaps specifically. What it really needs is a **meldable heap** with fast `meld` and `extract-min`. The lecture notes instantiate this with binomial heaps; an implementation may instead use a leftist tree, a skew heap, or another suitable meldable heap.

   ### 2.4 How to realize cost adjustment cleanly

Here I should follow the lecture notes more closely.

In the notes, when a cycle is contracted, we do **not** explicitly rewrite the keys of all edges entering the cycle. Instead, for each contracted vertex or super-vertex \(x\) on that cycle, we store

\[
\text{const}[x] = -\,w(\text{in}[x]),
\]

exactly as in the contraction pseudocode. The adjusted key of an original edge \((u,v)\) is then interpreted through the function `weight(u,v)`, which starts from the original edge weight and adds the relevant `const` values while walking upward through the contraction structure.

So the conceptual picture in the notes is:

1. edges remain stored as original edges;
2. endpoint rewriting is avoided;
3. reduced costs are represented implicitly through `const` and `weight(u,v)`;
4. the naive `find` and `weight` procedures are later accelerated using compressed trees.

This is the lecture-notes viewpoint, and it is enough to explain why the implementation is correct.

As an additional implementation remark, one may realize the same reduced-cost effect using lazy offsets in a meldable heap such as a leftist tree. However, that should be viewed as an equivalent implementation perspective, not as a replacement for the `const` / `weight(u,v)` framework used in the notes.

   ### 2.5 Why meld is so important

   If we contracted a cycle and then physically reinserted every incoming edge of every cycle vertex into a new heap, one contraction could already cost linear time in the number of incident edges. Over many contractions this would be too slow.

   Meldable heaps solve this: the new heap of a super-vertex is obtained by
$$
   P[c] = meld(P[x_1],P[x_2],\dots,P[x_t]).
$$
   So edges are **not copied**. We only relink heap structure.

   This is the main data-structural reason the algorithm can be near-linear up to the \(\log n\) factor.

   This statement is worth stressing. The algorithm becomes fast not because each individual edge is processed in some magical way, but because after contraction we do **not rebuild** the incoming-edge data structure from scratch. Instead, we recycle the old heaps and combine them structurally.

   - In a binomial heap, this means merging root lists and linking equal-degree trees.
   - In a leftist tree, this means recursively merging two heap roots and maintaining the leftist property.

   Either way, `meld` replaces what would otherwise be a large amount of reinsertion work.

   So "how to meld heaps efficiently" is not a minor implementation detail; it is one of the main reasons the improved algorithm beats the naive \(O(mn)\) implementation.

   ### 2.6 What exactly was missing from the lecture notes?

   Here is a concise summary of the details that had to be filled in.

   1. **How to meld efficiently.** 
      We need a comparison-based meldable heap. The lecture notes mention a binomial heap, which supports `meld` and `extract-min` in \(O(\log n)\). A leftist tree is another valid implementation with the same asymptotic bounds and is often simpler to code.

   2. **What information each heap stores.** 
      For each current super-vertex \(x\), the heap \(P[x]\) stores all candidate original edges whose head currently lies in \(x\). When an edge is extracted, its endpoints must still be interpreted through DSU.

   3. **How to find current endpoints.** 
      Because edge endpoints are never rewritten after contractions, we need **DSU (Disjoint Set Union, a.k.a. Union-Find / UnionFind)** to recover the current super-vertex containing an original endpoint.

   4. **How reduced costs are represented efficiently.**

      The notes represent reduced costs through the fields `const[x]` and the derived function `weight(u,v)`. The naive versions of `find` and `weight` are too slow, so they are replaced by a more efficient implementation based on compressed trees. An equivalent heap-based lazy-offset interpretation may also be used as an implementation aid, but the notes themselves are organized around the `const` / `weight(u,v)` viewpoint.

   5. **Why cycle detection is cheap.** 
      The path invariant means we do not need general-purpose dynamic cycle detection. We only need to know whether the tail of the chosen incoming edge already lies on the current path.

   6. **Why expansion is only linear.** 
      The contraction tree stores the full nesting structure of contractions, so expansion only traverses this tree and never touches all edges again.

   So the lecture notes already contain the main algorithmic idea, but they leave several implementation-level data-structure details implicit. The most important missing points are: what exact heap interface is needed, how heaps are melded efficiently, how current super-vertices are found through DSU, and how the reduced costs are realized concretely in an actual data structure such as a binomial heap or a leftist tree.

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

### 3.7 Initial heap construction

During initialization, each original edge is inserted once into the priority queue of its head. Thus there are \(m\) insertions in total.

If insertion is implemented by melding with a singleton heap, this costs \(O(1)\) amortized per insertion for a binomial heap, hence \(O(m)\) total. Even under a more conservative worst-case accounting of \(O(\log n)\) per insertion, initialization contributes at most

$$
O(m \log n),
$$

which does not change the final asymptotic bound.

### 3.8 Total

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

### 5.1 Why the \(O(m\log n)\) algorithm still pays \(\log n\) too often

In the \(O(m\log n)\) implementation described in the lecture notes, each current super-vertex maintains a comparison-based meldable priority queue, for example a binomial heap, storing its incoming edges. Current endpoints are maintained implicitly using compressed trees / union-find rather than by explicitly rewriting all edge endpoints after every contraction.

The main bottleneck is that, when we want the cheapest incoming edge of a super-vertex, we repeatedly perform `extract-min` until the extracted edge is no longer a self-loop in the current contracted graph. Thus, even an edge that has already become useless may still have to go through a full heap extraction before being discarded. Since up to \(m\) edges may be extracted in total, and each extraction costs \(O(\log n)\), this leads to the \(O(m\log n)\) bound.

### 5.2 What must change to reach \(O(m+n\log n)\)

To improve the running time to \(O(m+n\log n)\), it is not enough to simply replace one heap by another. The real issue is that too many dead edges are still discovered through expensive priority-queue operations. The improved algorithm must therefore reduce the number of genuinely expensive heap events from \(O(m)\) to \(O(n)\), while ensuring that the total amount of edge filtering and invalid-edge elimination is only \(O(m)\) overall.

In other words, the goal is to make edge processing essentially linear, and reserve logarithmic-cost heap operations only for a much smaller set of structural events related to contractions and surviving candidate edges.

### 5.3 What data structures may be involved

A more advanced implementation may still use the same basic framework of cycle contraction, super-vertices, and expansion, but with more refined bookkeeping. One would still need a structure for current representatives of contracted vertices, and one would still need meldable priority queues for candidate incoming edges. However, to support the improved bound, the heap structure and the lazy filtering mechanism must be coordinated more carefully.

For example, one may think of using a stronger meldable heap such as a **Fibonacci heap** for the remaining essential priority-queue operations. However, this should be viewed only as part of the improvement, not the whole reason for the improved complexity. The \(O(m+n\log n)\) bound comes from both better heap support and, more importantly, from reorganizing the algorithm so that dead self-loops are not all forced through a full \(O(\log n)\)-cost extract-min pipeline.

## 6 Final concise conclusion

The efficient implementation succeeds because it separates the **combinatorial idea** from the **data-structural work**.

- Combinatorially, it is still Chu-Liu' cycle contraction algorithm.
- Structurally, it uses a path invariant, a contraction tree, DSU for current representatives, and meldable heaps for incoming edges.
- The only truly expensive step is removing edges from heaps, and each edge can be removed at most once.

Therefore:
$$
\text{time complexity} = O(m\log n), \qquad \text{space complexity} = O(m+n).
$$

That is the clean reason the implementation is much faster than the \(O(mn)\) textbook version while remaining faithful to Chu-Liu' original contraction idea.

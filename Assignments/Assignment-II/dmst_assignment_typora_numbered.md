# 0. Preliminary Remarks

## 0.1 Why Section 5.1 of the Lecture Notes is Especially Good

Section 5.1 is the most helpful part of the lecture notes because it first explains the **main invariant** instead of directly jumping into code. The ordinary **Chu--Liu/Edmonds algorithm** chooses the cheapest incoming edge for every non-root vertex, detects a directed cycle if one appears, contracts the cycle, and later expands the contractions. That description is correct, but it is not easy to implement efficiently.

The key simplification in Section 5.1 is to maintain that the currently selected edges always form a single directed path
\[
v_0 \leftarrow v_1 \leftarrow \cdots \leftarrow v_k .
\]
Under this invariant, every new selected edge causes exactly one of three events:

1. it is a self-loop in the current contracted graph, so we discard it;
2. it comes from outside the path, so we extend the path;
3. it comes from a vertex already on the path, so a directed cycle is formed and must be contracted.

This viewpoint is much better than a purely recursive description, because it turns global cycle detection into a local event at the current path front.

## 0.2 Small Issues in the Notes

The assignment warns that there may be typos in the lecture notes, and I found two places where being careful helps.

### 0.2.1 The Return Value of `weight(u,v)`

In Figure 5, the pseudo-code of `weight(u,v)` should obviously return the computed value \(w\), not \(u\).

### 0.2.2 The Branch Test `if in[u] = null`

In Section 5.2, after extracting an edge \((u,v)\), the algorithm computes
\[
b = find(u),
\]
where \(b\) is the current **super-vertex** containing \(u\). Conceptually, the correct question is whether this current super-vertex is already on the path. So the condition is more naturally understood as
\[
in[b] = null,
\]
not merely \(in[u] = null\). The notes themselves explicitly remark that this replacement is possible.

---

# 1. Description of the Algorithm in My Own Words

## 1.1 Problem Statement

We are given a weighted directed graph \(G=(V,E,w)\) and a specified root \(r\). We want to find a **minimum directed spanning tree** (**MDST**), also called a **minimum-cost arborescence**, rooted at \(r\).

A feasible solution must satisfy:

1. the root \(r\) has indegree \(0\);
2. every other vertex has indegree \(1\);
3. the chosen edges are acyclic.

The classical Edmonds algorithm solves this by repeatedly selecting cheapest incoming edges, contracting cycles, and then expanding them.

## 1.2 High-Level Structure of the Efficient Implementation

The efficient implementation in Section 5 separates the algorithm into two phases:

1. a **contraction phase** `contract(G)`, which does not depend on the chosen root \(r\);
2. an **expansion phase** `expand(r)`, which reconstructs the MDST rooted at the given root \(r\).

This separation is elegant and useful. Once the contraction phase is done, we can obtain the MDST for any specified root in linear time by running the corresponding expansion phase.

## 1.3 Main Invariant During the Contraction Phase

During contraction, the selected cheapest incoming edges are maintained so that they always form one directed path
\[
v_0 \leftarrow v_1 \leftarrow \cdots \leftarrow v_k,
\]
where each \(v_i\) is either an original vertex or a super-vertex created by contracting a directed cycle.

Let \(a=v_k\) be the current front of the path. The algorithm repeatedly finds the cheapest edge entering \(a\). There are three possibilities.

### 1.3.1 Case 1: The Extracted Edge Is a Self-Loop

The edge may have become a self-loop in the current contracted graph, even though it was not a self-loop in the original graph. In that case it cannot help and is discarded.

### 1.3.2 Case 2: The Path Is Extended

If the cheapest entering edge of \(a\) comes from a current super-vertex \(b\) that is not already on the path, then we record this edge as the chosen entering edge of \(a\), and extend the path by moving the front from \(a\) to \(b\).

### 1.3.3 Case 3: A Directed Cycle Is Formed

If the cheapest entering edge of \(a\) comes from a current super-vertex \(b\) already on the path, then together with the path edges it closes a directed cycle. That cycle is then contracted into a new super-vertex \(c\), and the algorithm continues from \(c\).

## 1.4 Why the Root Is Ignored During Contraction

A subtle but very important point is that the root \(r\) does **not** play a special role during contraction.

This is done for two reasons.

### 1.4.1 Reason 1: It Preserves the Path Invariant

If we stopped or treated the root differently once the path reached it, then the clean path-based implementation would break. By ignoring the identity of the root temporarily, the contraction phase remains uniform.

### 1.4.2 Reason 2: The Same Contraction Phase Can Serve Many Roots

Since contraction is root-independent, we may perform it once and then expand for different roots \(r_1,r_2,\dots,r_k\). This allows computing MDSTs for multiple roots efficiently.

## 1.5 Contraction Phase Step by Step

### 1.5.1 Initialization

For every original vertex \(u\in V\), create a vertex object and initialize its fields. For every edge \((x,y)\in E\), insert it into the priority queue \(P[y]\) of incoming edges of \(y\).

Then choose an arbitrary starting vertex \(a\).

### 1.5.2 Repeatedly Extract a Cheapest Incoming Edge

As long as the priority queue \(P[a]\) is not empty, repeatedly do the following:

1. extract the minimum edge \((u,v)\) from \(P[a]\);
2. compute \(b=find(u)\), the current super-vertex containing \(u\);
3. if \(a=b\), the edge is a self-loop in the current contracted graph, so discard it;
4. otherwise, record
   \[
   in[a] = (u,v), \qquad prev[a] = b.
   \]

Now either the path extends or a cycle is formed.

### 1.5.3 If No Cycle Is Formed

If \(b\) is not already on the current path, then the path is extended and we simply set
\[
a \leftarrow b.
\]

### 1.5.4 If a Cycle Is Formed

Suppose the new edge closes a directed cycle
\[
x_1 \leftarrow x_2 \leftarrow \cdots \leftarrow x_t \leftarrow x_1.
\]
Create a new super-vertex \(c\). Then for each \(x_i\) on the cycle:

1. set `parent[x_i] = c`;
2. add \(x_i\) to `children[c]`;
3. adjust the keys of all edges entering \(x_i\) by subtracting the weight of the chosen entering edge of \(x_i\);
4. meld the heap \(P[x_i]\) into \(P[c]\).

After this, the whole cycle behaves as one super-vertex \(c\), and the algorithm continues from \(a=c\).

## 1.6 Expansion Phase Step by Step

When all contractions are done, the algorithm has built a **contraction tree** that records how super-vertices were formed.

### 1.6.1 First Undo the Contractions That Involve the Root

To obtain a tree rooted at \(r\), we first follow parent pointers from \(r\) upward in the contraction tree and dismantle all super-vertices on that path.

Intuitively, if a contracted cycle contains the final root \(r\), then the chosen incoming edge of that cycle must be discarded, because the root must end up with indegree \(0\).

### 1.6.2 Then Undo the Remaining Contractions

Whenever a super-vertex \(c\) is exposed during expansion, its stored edge
\[
in[c] = (u,v)
\]
tells us that the external incoming edge should finally enter the descendant \(v\). So we set \(in[v]=(u,v)\), and then continue dismantling from \(v\).

By repeating this process, we correctly decide which edge to delete from each previously contracted cycle, and reconstruct the MDST in the original graph.

## 1.7 Why This Implementation Is Equivalent to Edmonds' Algorithm

This implementation does not change the mathematical logic of Edmonds' algorithm. It only organizes it more efficiently.

1. every selected edge is still the cheapest adjusted incoming edge of the current vertex or super-vertex;
2. every directed cycle of chosen edges is still contracted;
3. every contracted cycle is later expanded by removing exactly the correct edge.

So the algorithm is correct because it is Edmonds' contraction-expansion method implemented with better data structures and a cleaner invariant.

---

# 2. Missing Data-Structure Details

## 2.1 What Must Be Supported Efficiently

To make the algorithm fast, we must support the following operations efficiently:

1. find the current super-vertex containing a given original vertex;
2. find the cheapest edge entering a current super-vertex;
3. discard extracted edges that have become self-loops;
4. merge the incoming-edge sets of several vertices when a cycle is contracted;
5. later undo contractions efficiently during expansion.

This requires several coordinated data structures.

## 2.2 Explicit Vertex Objects and the Contraction Tree

For every original vertex and every newly created super-vertex, maintain an object with the following fields.

### 2.2.1 `in[u]`

This stores the selected entering edge of \(u\) during contraction. For a current super-vertex, it represents the cheapest chosen incoming edge at that stage.

### 2.2.2 `prev[u]`

This stores the previous super-vertex on the current path.

### 2.2.3 `parent[u]`

This stores the super-vertex into which \(u\) was contracted.

### 2.2.4 `children[u]`

This stores the list of vertices or super-vertices that were contracted to form \(u\).

Together, `parent` and `children` form the **contraction tree**. This tree is what makes the expansion phase linear.

## 2.3 Union-Find for Current Super-Vertices

The endpoints of original edges are never rewritten after contractions. If they were rewritten every time, the total cost would be too high.

Instead, when an edge \((u,v)\) is extracted, we use a **disjoint set union** (**DSU**, union-find) structure to determine which current super-vertex contains \(u\), and similarly for \(v\) if needed.

### 2.3.1 Operations Needed

We need the standard operation
\[
find(x),
\]
which returns the representative of the current super-vertex containing \(x\).

### 2.3.2 Why It Is Needed

This allows us to test whether an extracted edge has become a self-loop in the current graph:
\[
find(u)=find(v).
\]
If so, the edge is useless and is discarded.

### 2.3.3 Complexity of DSU Operations

With path compression, and optionally union by rank or size, the amortized time per operation is
\[
O(\alpha(n)),
\]
where \(\alpha(n)\) is the inverse Ackermann function.

## 2.4 Priority Queues of Incoming Edges

For each current super-vertex \(u\), maintain a meldable priority queue \(P[u]\) containing all edges that currently enter \(u\).

The lecture notes mention **binomial heaps**, and this is a suitable choice.

## 2.5 How Binomial Heap Meld Works

This is one of the most important missing details.

A **binomial heap** is a collection of binomial trees, with at most one tree of each degree. Its root list is ordered by degree.

### 2.5.1 Meld of Two Binomial Heaps

To meld two heaps:

1. merge the two root lists in increasing order of degree;
2. scan the merged list;
3. whenever two consecutive roots have the same degree, link them by making the larger-key root a child of the smaller-key root;
4. continue as in binary addition with carries.

Because the largest possible degree is \(O(\log n)\), this takes
\[
O(\log n).
\]

### 2.5.2 Extract-Min in a Binomial Heap

To extract the minimum:

1. scan the root list to find the root of minimum key;
2. remove that root;
3. reverse the list of its children;
4. treat the children as another binomial heap;
5. meld this heap back into the remaining heap.

This also takes
\[
O(\log n).
\]

### 2.5.3 Why Meldability Matters Here

When a cycle is contracted into a new super-vertex \(c\), its incoming edges are exactly the union of the incoming edges of its members, after cost adjustment. If we had to rebuild this heap from scratch, contractions would be too expensive.

Because the priority queue is meldable, we can form
\[
P[c] = meld(P[x_1],P[x_2],\dots,P[x_t])
\]
efficiently, without copying all edges.

## 2.6 How the Adjusted Weights Are Maintained

The lecture notes describe a `const[u]` mechanism and define `weight(u,v)` by walking up parent pointers and adding constants. That is mathematically correct.

A clearer implementation idea is to use **lazy heap offsets**.

### 2.6.1 What Must Happen When a Cycle Is Contracted

Suppose a cycle contains super-vertices \(x_1,\dots,x_t\), and the selected entering edge of \(x_i\) has weight \(w(in[x_i])\).

For every edge that enters \(x_i\), the reduced cost in the contracted graph should subtract exactly this value:
\[
w'(e)=w(e)-w(in[x_i]).
\]

### 2.6.2 Lazy Offset Technique

Instead of updating every edge explicitly, store one additive offset on the whole heap \(P[x_i]\). Before melding \(P[x_i]\) into the new heap \(P[c]\), decrease the heap's offset by
\[
w(in[x_i]).
\]

Thus all keys in that heap are adjusted at once.

### 2.6.3 Why This Is Correct

Every edge in \(P[x_i]\) enters the cycle through the component \(x_i\). Edmonds' contraction theorem requires subtracting the chosen incoming edge weight of that same component. So one lazy offset per heap is exactly the right operation.

## 2.7 Why Extracted Self-Loops Do Not Break the Complexity

An extracted edge may turn out to be a self-loop only after many contractions. That is fine. We simply discard it when it is extracted.

The important point is that once an edge is extracted and discarded, it never returns to any heap. Therefore each original edge can cause at most one expensive `extract-min` operation.

## 2.8 Why the Expansion Phase Needs Only the Contraction Tree

During expansion, we do not need to reexamine all edges. We only traverse the contraction tree and use the stored `in` values.

This is why the algorithm can afford a root-dependent reconstruction in linear time.

---

# 3. Why the Time Complexity Is \(O(m\log n)\)

## 3.1 Number of Vertex and Super-Vertex Objects

Initially there are \(n\) original vertices. Every contraction creates one new super-vertex and decreases the number of current vertices by at least one. Therefore at most \(n-1\) super-vertices are ever created.

Hence the total number of vertex objects is
\[
O(n).
\]

## 3.2 Cost of Heap Melds

Every time a cycle is contracted, the heaps of its members are melded into the heap of the new super-vertex.

Each original vertex or super-vertex is absorbed into a larger super-vertex at most once, so its heap is melded upward only once. Therefore the total number of meld operations is
\[
O(n).
\]

Since each meld costs
\[
O(\log n),
\]
the total cost of all melds is
\[
O(n\log n).
\]

## 3.3 Cost of Extract-Min Operations

This is the bottleneck.

Whenever the algorithm tries to find the cheapest incoming edge of a current super-vertex, it repeatedly performs `extract-min` until a non-self-loop is found or the heap becomes empty.

However, every extracted edge is removed forever and never reinserted. Since there are \(m\) original edges, the total number of `extract-min` operations is at most
\[
m.
\]

Each `extract-min` costs
\[
O(\log n),
\]
so the total cost is
\[
O(m\log n).
\]

## 3.4 Cost of DSU Operations

For each extracted edge, we perform `find` operations to determine whether the edge is now a self-loop in the current contracted graph.

The number of such checks is \(O(m)\). With path compression, the total cost is
\[
O(m\alpha(n)).
\]

Since \(\alpha(n)\) grows much more slowly than \(\log n\), this term is dominated by \(O(m\log n)\).

## 3.5 Cost of Bookkeeping During Contractions

Operations such as:

- setting `parent[u]`,
- recording `prev[u]`,
- recording `in[u]`,
- appending to `children[u]`,

all happen only a constant number of times per vertex or super-vertex. Therefore the total bookkeeping cost is
\[
O(n).
\]

## 3.6 Cost of the Expansion Phase

During expansion, each vertex or super-vertex in the contraction tree is dismantled at most once, and each parent-child relation is traversed only a constant number of times.

Therefore the total cost of expansion is
\[
O(n).
\]

## 3.7 Total Time Complexity

Summing everything up gives
\[
O(m\log n)+O(n\log n)+O(m\alpha(n))+O(n).
\]

Because in any relevant connected instance we have \(m \ge n-1\), the dominant term is
\[
O(m\log n).
\]

Therefore the running time of the whole algorithm is
\[
\boxed{O(m\log n)}.
\]

---

# 4. Space Complexity

## 4.1 Space for Edges

Each original edge is stored once as a heap item. Although heaps are melded, edges are never duplicated.

So the total space for edges is
\[
O(m).
\]

## 4.2 Space for Vertices and Super-Vertices

There are \(n\) original vertices and at most \(n-1\) super-vertices. Each stores only constant-size fields such as `in`, `prev`, `parent`, and references into `children`.

So the total space here is
\[
O(n).
\]

## 4.3 Space for DSU and Auxiliary Structures

The union-find structure, the arrays of pointers and records, the contraction tree, and the expansion work list all require linear space in the number of vertex objects.

So they use
\[
O(n)
\]
space.

## 4.4 Total Space Complexity

Therefore the total space complexity is
\[
\boxed{O(m+n)}.
\]

This is asymptotically optimal up to constant factors, because the input itself already has size \(\Theta(m+n)\).

---

# 5. Challenging Extra Part: The \(O(m+n\log n)\) Algorithm

## 5.1 What Causes the Extra \(\log n\) Factor in the Above Algorithm

In the \(O(m\log n)\) implementation, the expensive step is that each extracted edge may pay
\[
O(\log n)
\]
for `extract-min`, even if the edge later turns out to be a dead self-loop.

Since as many as \(m\) edges may be extracted, this gives the \(m\log n\) term.

## 5.2 High-Level Idea of the \(O(m+n\log n)\) Improvement

The more advanced algorithm of Gabow, Galil, Spencer, and Tarjan improves this by ensuring that:

1. edge eliminations are processed almost linearly overall;
2. only \(O(n)\) truly expensive priority-queue events remain.

So the total time becomes
\[
O(m+n\log n).
\]

## 5.3 Intuition Behind the Improvement

At a high level, the improvement does **not** use a different optimization principle. It is still based on Edmonds-style contraction of cycles. The gain comes from a more refined organization of the data structures so that dead edges do not all pass through a full \(O(\log n)\) priority-queue pipeline.

Thus the improved algorithm can be understood as reducing the number of expensive heap events from \(O(m)\) to about \(O(n)\), while the remaining per-edge processing is only linear overall.

## 5.4 Why I Did Not Present the Full \(O(m+n\log n)\) Algorithm as the Main Body

The lecture notes only mention the \(O(m+n\log n)\) result and cite \([GGST86]\), but they do not fully develop its implementation. Since the assignment asks us to read and explain the attached notes, the most responsible approach is:

1. give a full and precise explanation of the \(O(m\log n)\) algorithm that is actually described in the notes;
2. include the \(O(m+n\log n)\) result as a challenging extra discussion.

That is what I have done here.

---

# 6. Final Conclusion

## 6.1 Main Result

The algorithm is an efficient implementation of Edmonds' contraction-expansion method for MDST.

Its efficiency comes from combining four ideas:

1. maintain the chosen edges as a single path during contraction;
2. represent nested contractions explicitly by a contraction tree;
3. use DSU to recover current super-vertices without rewriting edge endpoints;
4. use meldable priority queues to maintain incoming edges of super-vertices efficiently.

## 6.2 Final Complexities

The final asymptotic bounds are:
\[
\boxed{\text{Time} = O(m\log n)}, \qquad
\boxed{\text{Space} = O(m+n)}.
\]

## 6.3 Final Comment

Compared with the naive \(O(mn)\) implementation of Chu--Liu/Edmonds, this version is much faster because each edge is extracted at most once, each contraction merges heaps rather than rebuilding them, and the expansion phase only traverses the contraction tree.

So the algorithm is not just theoretically elegant; it is also a very natural example of how the right invariant and the right data structures can transform a correct but slow algorithm into an efficient one.

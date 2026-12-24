# ADA-H - Assignment - IV

**Name:** ***

**Student ID:** ***

**Date:** 2026.05.14

## 0. Note on the algorithm

In class, we learned the Bellman-Ford-Moore algorithm and its push-based queue implementation, which is often called **SPFA**.

Ordinary SPFA keeps a queue of vertices whose outgoing edges may still improve other distance labels. It is simple and often fast in practice, but it has two important weaknesses:

1. Its worst-case time complexity is still
   $$
   O(nm),
   $$
   where \(n=|V|\) and \(m=|E|\).
2. If a negative cycle exists, the usual method of counting how many times a vertex is relaxed may detect the cycle only after many redundant relaxations.

Tarjan's subtree disassembly trick is a clever improvement. It detects negative cycles much earlier, and it can also reduce many useless scans even when the graph has no negative cycle.

The key idea is to maintain the current predecessor pointers as an explicit tree. Whenever a successful relaxation wants to change the predecessor of a vertex \(v\), the algorithm inspects the old subtree rooted at \(v\). If the new predecessor \(u\) is already inside this subtree, then setting
$$
p[v]=u
$$
would create a directed cycle in the predecessor graph. Since the relaxation is strict, that cycle must be a negative cycle. If \(u\) is not inside the subtree, then the proper descendants of \(v\) are disassembled: they are removed from the current predecessor tree and from the queue, because their labels are now stale and should not be scanned until they are labeled again.

This is the **subtree disassembly** trick.

---

## 1. Pseudocode of SPFA with Tarjan's subtree disassembly trick

### 1.1 Data structures

We are given a directed graph
$$
G=(V,E,w),
$$
where \(n=|V|\), \(m=|E|\), and \(s\) is the source vertex.

The graph is stored by adjacency lists. For a vertex \(u\), `Adj[u]` contains all outgoing edges \((u,v)\).

For every vertex \(v\), we maintain:

- \(d[v]\): current distance label;
- \(p[v]\): predecessor of \(v\) in the current predecessor tree;
- `firstChild[v]`: first child of \(v\) in the predecessor tree;
- `nextSibling[v]`, `prevSibling[v]`: sibling links for constant-time deletion from a child list;
- `inQueue[v]`: whether \(v\) is currently in the SPFA queue;
- `labeled[v]`: whether \(v\) currently belongs to the predecessor tree and is allowed to be scanned.

The predecessor tree uses directed tree edges
$$
p[v]\to v.
$$
Thus the subtree rooted at \(v\), denoted by \(T_v\), consists of all vertices reachable from \(v\) by following child links.

For every labeled vertex \(v\neq s\), the tree edge \(p[v]\to v\) satisfies the predecessor invariant
$$
d[v]=d[p[v]]+w(p[v],v).
$$
When a vertex is removed by subtree disassembly, its distance label is not reset to \(+\infty\). However, `labeled[v]` becomes false, so the vertex is no longer active and will not be scanned until a later strict relaxation labels it again.

The queue is implemented as a doubly linked list. This is necessary because subtree disassembly may need to remove vertices from the middle of the queue in \(O(1)\) time per removed vertex.

Some textbook descriptions implement Tarjan's trick with a doubly linked preorder list of the current tree, where each subtree is a consecutive block. The first-child/sibling representation used here is an equivalent \(O(n)\)-extra-space way to describe the same operations in pseudocode.

---

### 1.2 Auxiliary procedures

```text
procedure ADD-TO-QUEUE(v)
    if inQueue[v] = false then
        insert v at the tail of Q
        inQueue[v] <- true
    end if
end procedure
```

```text
procedure REMOVE-FROM-QUEUE(v)
    if inQueue[v] = true then
        delete v from Q by its queue links
        inQueue[v] <- false
    end if
end procedure
```

```text
procedure REMOVE-FROM-PARENT(v)
    if p[v] = NIL then
        return
    end if

    par <- p[v]

    if firstChild[par] = v then
        firstChild[par] <- nextSibling[v]
    end if

    if prevSibling[v] != NIL then
        nextSibling[prevSibling[v]] <- nextSibling[v]
    end if

    if nextSibling[v] != NIL then
        prevSibling[nextSibling[v]] <- prevSibling[v]
    end if

    p[v] <- NIL
    prevSibling[v] <- NIL
    nextSibling[v] <- NIL
end procedure
```

```text
procedure LINK-AS-CHILD(parent, child)
    p[child] <- parent
    prevSibling[child] <- NIL
    nextSibling[child] <- firstChild[parent]

    if firstChild[parent] != NIL then
        prevSibling[firstChild[parent]] <- child
    end if

    firstChild[parent] <- child
end procedure
```

---

### 1.3 Subtree disassembly

The procedure `DISASSEMBLE(v, u)` is called before changing the predecessor of \(v\) to \(u\).

Its goals are:

1. check whether \(u\in T_v\);
2. if yes, report a negative cycle immediately;
3. otherwise, delete all proper descendants of \(v\) from the current predecessor tree and from the queue.

```text
procedure DISASSEMBLE(v, u)
    // First traverse the current subtree T_v.
    // During this traversal, check whether u is inside T_v.

    S <- empty stack
    push v into S

    while S is not empty do
        x <- pop S

        if x = u then
            return NEGATIVE-CYCLE
        end if

        child <- firstChild[x]
        while child != NIL do
            nxt <- nextSibling[child]
            push child into S
            child <- nxt
        end while
    end while

    // No cycle is found.
    // Now delete all proper descendants of v from the tree and from the queue.
    // Vertex v itself is kept, because it will receive the new predecessor u.

    child <- firstChild[v]
    firstChild[v] <- NIL

    while child != NIL do
        nxtChild <- nextSibling[child]
        DELETE-SUBTREE(child)
        child <- nxtChild
    end while

    return NO-CYCLE
end procedure
```

```text
procedure DELETE-SUBTREE(x)
    // Delete the whole subtree rooted at x from the predecessor tree and queue.
    // The distance label d[y] is not reset; it remains an upper bound.
    // However, y is no longer active until some later relaxation labels it again.

    S <- empty stack
    push x into S

    while S is not empty do
        y <- pop S

        child <- firstChild[y]
        while child != NIL do
            nxt <- nextSibling[child]
            push child into S
            child <- nxt
        end while

        REMOVE-FROM-QUEUE(y)

        labeled[y] <- false
        p[y] <- NIL
        firstChild[y] <- NIL
        prevSibling[y] <- NIL
        nextSibling[y] <- NIL
    end while
end procedure
```

---

### 1.4 Main algorithm

```text
procedure TARJAN-SPFA(G, s)
    for each vertex v in V do
        d[v] <- +infinity
        p[v] <- NIL
        firstChild[v] <- NIL
        nextSibling[v] <- NIL
        prevSibling[v] <- NIL
        inQueue[v] <- false
        labeled[v] <- false
    end for

    d[s] <- 0
    labeled[s] <- true
    ADD-TO-QUEUE(s)

    while Q is not empty do
        u <- pop the head of Q
        inQueue[u] <- false

        // This check protects against stale queue entries.
        if labeled[u] = false then
            continue
        end if

        // Important: scan only outgoing edges of u, not all edges of E.
        for each edge (u, v) in Adj[u] do
            if d[u] + w(u, v) < d[v] then

                // If v is already in the predecessor tree,
                // changing p[v] may create a cycle or make v's old subtree stale.
                if labeled[v] = true then
                    result <- DISASSEMBLE(v, u)

                    if result = NEGATIVE-CYCLE then
                        OUTPUT-CYCLE(v, u)
                        terminate
                    end if

                    REMOVE-FROM-PARENT(v)
                end if

                d[v] <- d[u] + w(u, v)
                labeled[v] <- true
                LINK-AS-CHILD(u, v)
                ADD-TO-QUEUE(v)
            end if
        end for
    end while

    output all distance labels d[v]
end procedure
```

The important correction is that the scan loop uses `Adj[u]`, the outgoing edges of the vertex just popped from the queue. It does **not** scan all edges in \(E\) each time.

---

### 1.5 How to output the negative cycle

Suppose relaxation of edge
$$
(u,v)
$$
is being considered, and `DISASSEMBLE(v,u)` finds that \(u\in T_v\).

Then the predecessor tree already contains a tree path
$$
v \leadsto u.
$$
After setting
$$
p[v]=u,
$$
we would create the directed cycle
$$
v \leadsto u \to v.
$$

To output this cycle in natural traversal order, first collect the tree path from \(v\) to \(u\), then append the closing edge \((u,v)\):

```text
procedure OUTPUT-CYCLE(v, u)
    C <- empty list
    x <- u

    while x != v do
        append edge (p[x], x) into C
        x <- p[x]
    end while

    reverse C
    append edge (u, v) into C

    output C
end procedure
```

If \(u=v\), this procedure simply outputs the negative self-loop \((u,v)\). For example, if the tree path is
$$
v\to a\to u,
$$
then the procedure outputs
$$
(v,a),\ (a,u),\ (u,v),
$$
which is the correct directed order around the cycle.

The cycle is negative because the relaxation is strict:
$$
d[u] + w(u,v) < d[v].
$$
For every tree edge \(p[x]\to x\) on the path from \(v\) to \(u\), the predecessor invariant gives
$$
d[x] = d[p[x]] + w(p[x],x).
$$
Summing these equalities along the tree path gives
$$
d[u] = d[v] + w(P),
$$
where \(w(P)\) is the total weight of the tree path from \(v\) to \(u\).

Combining this equality with the strict relaxation gives
$$
d[v] + w(P) + w(u,v) < d[v],
$$
so
$$
w(P) + w(u,v) < 0.
$$
Hence the cycle
$$
v \leadsto u \to v
$$
has negative total weight.

---

## 2. Core idea and critical procedures

### 2.1 Ordinary SPFA viewpoint

Ordinary SPFA is a push-based implementation of Bellman-Ford-Moore.

Whenever scanning \(u\) improves \(v\), that is,
$$
d[u] + w(u,v) < d[v],
$$
we set
$$
d[v] \leftarrow d[u] + w(u,v),
$$
and push \(v\) into the queue if it is not already there.

A common negative-cycle detection method is to count how many times each vertex is relaxed. If some vertex is relaxed at least \(n\) times, then a negative cycle is reachable from the source. This method is correct, but it can be slow, because a negative cycle may already appear in the predecessor structure long before the count reaches \(n\).

---

### 2.2 Parent-pointer graph

Tarjan's trick observes that the predecessor pointers maintained by SPFA contain useful structural information.

For each labeled vertex \(v\neq s\), the edge
$$
p[v]\to v
$$
is the edge by which the current label \(d[v]\) was obtained.

As long as no cycle has been created, these predecessor edges form a rooted tree of labeled vertices. If setting a new predecessor would create a directed cycle in this structure, then the cycle must be negative.

Thus Tarjan's trick detects negative cycles directly from the predecessor tree instead of waiting for relaxation counts.

---

### 2.3 Why checking the subtree is enough

Suppose the relaxation of edge
$$
(u,v)
$$
is successful. SPFA wants to set
$$
p[v]=u.
$$
Before this update, \(v\) may already be inside the predecessor tree. There are only two cases.

#### Case 1: \(u\in T_v\)

Then \(u\) is a descendant of \(v\). If we set
$$
p[v]=u,
$$
we add the tree edge
$$
u\to v.
$$
But the predecessor tree already contains a directed tree path
$$
v\leadsto u.
$$
Therefore, a directed cycle is formed:
$$
v\leadsto u\to v.
$$
Because the relaxation is strict, this cycle is a negative cycle, as proved in Section 1.5.

#### Case 2: \(u\notin T_v\)

Then changing \(p[v]\) does not create a cycle. However, the proper descendants of \(v\) should not remain active.

Let the old value of \(d[v]\) be \(D\), and let the new value after the relaxation be \(D'\), where
$$
D' < D.
$$
For any proper descendant \(x\) of \(v\), let \(P_{v,x}\) be the old tree path from \(v\) to \(x\), with total weight \(w(P_{v,x})\). Because the old tree edges maintained exact predecessor equalities,
$$
d[x] = D + w(P_{v,x}).
$$
After \(v\)'s label becomes \(D'\), the same graph path from \(v\) to \(x\) gives the candidate label
$$
D' + w(P_{v,x}).
$$
Since \(D'<D\), we have
$$
D' + w(P_{v,x}) < D + w(P_{v,x}) = d[x].
$$

So every proper descendant of \(v\) has a strictly better candidate label through the newly improved \(v\). Its current label is stale, not merely suspicious. Keeping such vertices in the queue may cause useless scans with obsolete labels.

Tarjan's trick therefore removes the proper descendants of \(v\) from the active tree and queue. They are not lost. Since \(v\) is inserted into the queue after its label changes, scanning \(v\) and then the relabeled descendants can rediscover them through ordinary relaxations.

---

### 2.4 Subtree disassembly

The critical procedure is subtree disassembly.

When \(d[v]\) is improved through edge \((u,v)\), we traverse \(T_v\).

- If \(u\) is found during this traversal, we immediately output a negative cycle.
- Otherwise, all proper descendants of \(v\) are removed from the current predecessor tree and from the queue.

The word "disassembly" is accurate: we do not simply change one parent pointer. We dismantle the old subtree below \(v\), because that subtree was built on top of an old value of \(d[v]\).

---

### 2.5 Tree representation

A naive tree representation would make subtree deletion and parent-child updates inconvenient.

The pseudocode stores the predecessor tree using:

- `firstChild[v]`;
- `nextSibling[v]`;
- `prevSibling[v]`;
- `p[v]`.

This representation has two advantages.

First, we can traverse an entire subtree in time linear in the size of that subtree.

Second, we can remove a vertex from its parent's child list in \(O(1)\) time using sibling pointers.

Some presentations of Tarjan's trick use a linked preorder list instead. In that version, the descendants of a vertex form a consecutive interval in the list. The implementation details are different, but the logical operation is the same: test whether the proposed predecessor lies inside the old subtree, and if not, disassemble the proper descendants.

---

### 2.6 Queue deletion

Ordinary SPFA only needs to pop from the head of the queue and push to the tail.

Tarjan's trick also needs to delete vertices from the middle of the queue when their subtree is disassembled.

Therefore, the queue should be implemented as a doubly linked list. Then `REMOVE-FROM-QUEUE(v)` takes \(O(1)\) time once the vertex \(v\) is known.

This keeps the extra memory usage linear in \(n\). We only store a constant number of arrays indexed by vertices.

---

## 3. Complexity analysis

### 3.1 Space complexity

The graph itself takes
$$
O(n+m)
$$
space if stored by adjacency lists.

The extra data structures are:

- \(d[v]\);
- \(p[v]\);
- `firstChild[v]`;
- `nextSibling[v]`;
- `prevSibling[v]`;
- `inQueue[v]`;
- `labeled[v]`;
- queue links, such as `qNext[v]` and `qPrev[v]`;
- a temporary stack for subtree traversal.

Each of these structures has size \(O(n)\). The temporary stack also contains at most \(n\) vertices.

Therefore, the extra space complexity is
$$
O(n).
$$
If the input graph storage is included, the total space complexity is
$$
O(n+m).
$$

---

### 3.2 Time complexity

Tarjan's subtree disassembly trick improves practical performance, but it does not improve the worst-case asymptotic bound of Bellman-Ford-Moore/SPFA.

The worst-case time complexity remains
$$
O(nm).
$$

The edge-scanning part has the same worst-case bound as the standard Bellman-Ford-Moore label-correcting process: in the worst case, there can be \(O(n)\) effective rounds of improvement, and each round may scan \(O(m)\) outgoing edges. Thus edge scanning costs
$$
O(nm).
$$

Now consider the extra cost caused by subtree disassembly.

For one successful relaxation of \((u,v)\), the subtree traversal does two kinds of work:

1. it visits the root \(v\), which can be charged to the current successful relaxation of \(v\);
2. it visits proper descendants of \(v\), which are deleted from the tree and can be charged to the previous successful relaxations that linked those vertices into the current predecessor tree.

A vertex must be linked into the predecessor tree before it can be deleted from the tree. If it appears again later, it must first be relabeled and linked again by an ordinary successful relaxation. Therefore, over the whole execution, the total disassembly work is bounded by a constant factor times the total number of linking/deletion events plus the root checks. This does not increase the asymptotic worst-case bound beyond the Bellman-Ford-Moore bound.

If a negative cycle is found, the algorithm terminates immediately. Otherwise, all disassembly work is amortized within the same \(O(nm)\) bound.

Therefore, the total time complexity is
$$
O(nm).
$$
The final complexity result is
$$
\boxed{\text{Worst-case time complexity } = O(nm)}
$$
and
$$
\boxed{\text{Extra space complexity } = O(n).}
$$

The main benefit of Tarjan's trick is not a better worst-case asymptotic bound, but a significant reduction in unnecessary scans in many practical cases.

---

## 4. Why Tarjan's trick can gain considerable speedup

### 4.1 The main reason

Ordinary SPFA may scan vertices whose labels are already obsolete.

This often happens when a vertex \(v\) receives a better distance label after a large subtree below \(v\) has already been inserted into the queue.

In ordinary SPFA, the descendants of \(v\) may still be scanned using old, too-large labels. Later, after \(v\)'s new smaller label is propagated, those descendants will be improved and scanned again.

So ordinary SPFA may do work in this order:

1. scan descendants using old labels;
2. later improve the ancestor;
3. scan the same descendants again using better labels.

Tarjan's trick cuts off the first kind of work.

When \(v\)'s label is improved, its proper descendants are removed from the active tree and queue. They will come back only if a future relaxation really improves them.

Thus Tarjan's trick tends to scan vertices only after their labels are more current.

---

### 4.2 Example 1: a chain with an improved ancestor

Consider the directed acyclic graph
$$
s\to a(100),\qquad s\to x(0),\qquad x\to a(1),
$$
$$
a\to b(0),\qquad b\to c(0),\qquad c\to d(0).
$$

All edge weights are nonnegative, and the graph has no cycle at all. Therefore, it certainly has no negative cycle.

Assume the adjacency list of \(s\) scans \((s,a)\) before \((s,x)\). A possible FIFO SPFA execution starts as follows.

After scanning \(s\), the queue is
$$
[a,x],
$$
and the labels are
$$
d[a]=100,\qquad d[x]=0.
$$

Then \(a\) is scanned before \(x\). This gives
$$
d[b]=100
$$
and inserts \(b\) into the queue. The queue becomes
$$
[x,b].
$$

Now \(x\) is scanned. The edge \(x\to a\) improves \(a\):
$$
d[a] : 100 \longrightarrow 1.
$$

Ordinary SPFA may now have the queue
$$
[b,a].
$$
It can scan \(b\) using the stale label \(d[b]=100\), then later scan \(a\) again and improve \(b\) to \(1\). Similar stale scans can continue along the chain.

With Tarjan's trick, when \(a\)'s predecessor changes from \(s\) to \(x\), the old subtree below \(a\) is disassembled. Vertex \(b\), and any current descendants of \(b\), are removed from the queue. The queue essentially becomes
$$
[a]
$$
instead of
$$
[b,a].
$$

Then \(a\) is scanned with its new label \(1\), and the chain is relabeled in the correct direction:
$$
d[b]=1,\qquad d[c]=1,\qquad d[d]=1.
$$

So even in an acyclic graph with no negative edges and no negative cycles, the trick avoids scans caused by obsolete labels.

---

### 4.3 Example 2: a large branch below one improved vertex

Now consider a larger acyclic graph:
$$
s\to a(100),\qquad s\to x(0),\qquad x\to a(1),
$$
and
$$
a\to b_i(0)\qquad \text{for } i=1,2,\dots,k.
$$

Each \(b_i\) may also have many outgoing edges. Again, all edge weights are nonnegative and the graph is acyclic, so there is no negative cycle.

Suppose \(a\) is scanned before \(x\). Then ordinary SPFA inserts
$$
b_1,b_2,\dots,b_k
$$
into the queue with label \(100\). Later, \(x\) improves \(a\) from \(100\) to \(1\).

Ordinary SPFA may still scan many vertices \(b_i\) with stale label \(100\) before the new label of \(a\) is propagated to them. If the vertices \(b_i\) have many outgoing edges, this can waste a large amount of edge scanning.

With Tarjan's trick, when \(a\)'s label is improved, all proper descendants of \(a\) are removed from the queue at once. Then \(a\) is scanned with label \(1\), and the vertices \(b_i\) are relabeled as
$$
d[b_i]=1.
$$

In this one event, the algorithm can avoid scanning \(k\) stale vertices, and possibly many more outgoing edges from those vertices. If this pattern appears repeatedly, the practical speedup can be very large.

---

### 4.4 Example 3: negative edges but no negative cycle

Tarjan's trick is also useful in graphs that contain negative edges but no negative cycles.

Consider the acyclic graph
$$
s\to a(100),\qquad s\to x(0),\qquad x\to a(-50),
$$
and suppose \(a\) is the root of a large tree-like region. Since the graph is acyclic, it has no negative cycle, even though one edge is negative.

SPFA may first build a large predecessor subtree below \(a\) using the old label
$$
d[a]=100.
$$
Later, scanning \(x\) improves \(a\) to
$$
d[a]=-50.
$$
Every old descendant of \(a\) now has a strictly better candidate label through the improved \(a\). Ordinary SPFA may still scan those descendants with old labels. Tarjan's trick removes them immediately and lets them return only after they are relabeled from the improved ancestor.

This example shows that the speedup does not depend on the existence of a negative cycle. It comes from avoiding stale queue entries.

---

### 4.5 Why the trick detects negative cycles earlier

The common SPFA negative-cycle detection method waits until some vertex has been relaxed at least \(n\) times.

Tarjan's trick is more direct. A negative cycle is detected as soon as a successful relaxation would create a cycle in the predecessor tree.

Suppose we relax edge
$$
(u,v)
$$
and find that
$$
u\in T_v.
$$
Then the predecessor tree already contains
$$
v\leadsto u.
$$
Adding the new predecessor edge
$$
u\to v
$$
creates a directed cycle immediately. Because the relaxation is strict, the cycle has negative total weight.

Thus there is no need to wait for relaxation counts to grow to \(n\).

---

## 5. Correctness discussion

### 5.1 Relaxation correctness

The algorithm still uses the same relaxation rule as Bellman-Ford-Moore:
$$
\text{if } d[u]+w(u,v)<d[v],\quad \text{then update } d[v].
$$
Therefore, every distance label that is assigned is the length of some \(s\)-to-\(v\) walk actually found by the algorithm.

Tarjan's trick does not invent new labels. It only changes which vertices are currently labeled, which vertices are in the queue, and how the predecessor tree is maintained.

---

### 5.2 Negative-cycle detection correctness

If the algorithm reports a negative cycle, it is because a successful relaxation of edge
$$
(u,v)
$$
finds \(u\in T_v\).

The current tree path from \(v\) to \(u\), together with the edge \(u\to v\), forms a directed cycle. As shown in Section 1.5, the strict relaxation implies
$$
w(v\leadsto u)+w(u,v)<0.
$$
So the reported cycle is truly negative.

---

### 5.3 Why deleting descendants is safe

When subtree disassembly removes proper descendants of \(v\), it does not delete them from the graph and it does not forbid future relaxations into them. It only marks them as unlabeled and removes them from the active queue and predecessor tree.

Let \(x\) be a proper descendant of \(v\) before disassembly. Since \(x\) lies below \(v\), its old label was obtained through the old tree path from \(v\) to \(x\):
$$
d_{old}[x]=d_{old}[v]+w(P(v,x)).
$$
After \(v\)'s label strictly decreases,
$$
d_{new}[v]+w(P(v,x))<d_{old}[x].
$$
Thus the old label of \(x\) is stale. When the improved label of \(v\) is scanned along the same old suffix edges, \(x\) will be relabeled with a strictly smaller value unless an even better path relabels it first.

Therefore, deleting descendants from the active structure does not lose any shortest path. It only prevents vertices with stale labels from being scanned too early.

---

## 6. Final concise conclusion

Tarjan's subtree disassembly trick improves SPFA by maintaining the predecessor pointers as an explicit tree.

When a successful relaxation of edge \((u,v)\) wants to change \(p[v]\), the algorithm traverses the old subtree \(T_v\):

- if \(u\in T_v\), a negative cycle is detected immediately;
- if \(u\notin T_v\), the proper descendants of \(v\) are removed from the current tree and queue because their labels are stale.

The critical implementation details are:

1. scan only outgoing edges in `Adj[u]`;
2. maintain the predecessor tree using parent, first-child, and sibling links;
3. maintain the queue as a doubly linked list so subtree vertices can be removed efficiently;
4. output a detected negative cycle in the correct directed order;
5. keep only \(O(n)\) extra arrays and an \(O(n)\)-size temporary traversal stack.

The final complexity is
$$
\boxed{\text{Time complexity}=O(nm)}
$$
and
$$
\boxed{\text{Extra space complexity}=O(n).}
$$

The worst-case asymptotic time bound is the same as Bellman-Ford-Moore/SPFA, but the practical behavior is often much better. The trick avoids many scans of vertices whose distance labels are already obsolete, and it detects negative cycles as soon as they appear in the predecessor tree.

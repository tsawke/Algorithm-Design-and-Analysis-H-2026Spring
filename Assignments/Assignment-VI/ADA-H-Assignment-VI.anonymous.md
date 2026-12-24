# ADA-H - Assignment - VI

**Name:** ***

**Student ID:** ***

**Date:** 2026.06.02

## 0. Preliminaries

### 0.1 Source problem: 3-SAT

A **3-SAT** instance is a Boolean formula
$$
\Phi=C_1\land C_2\land\cdots\land C_m,
$$
where each clause has exactly three literal positions:
$$
C_j=(\ell_{j,1}\lor \ell_{j,2}\lor \ell_{j,3}).
$$
Each literal is either a variable \(x_i\) or its negation \(\neg x_i\). The question is whether there is a truth assignment to the variables that makes every clause true.

Throughout this assignment, let
$$
R=3m
$$
be the total number of literal positions. Repeated literals can be handled as different literal positions, and variables that do not appear in the formula can be ignored. These small preprocessing choices do not change the polynomial size of the reduction.

---

### 0.2 Meaning of a polynomial-time reduction

For two decision problems \(A\) and \(B\), the notation
$$
A\le_p B
$$
means that every input instance \(I\) of \(A\) can be transformed in polynomial time into an input instance \(f(I)\) of \(B\), such that
$$
I\in A
\quad\Longleftrightarrow\quad
f(I)\in B.
$$

So, for every reduction below, the proof has three parts:

1. construct the new instance in polynomial time;
2. prove that a satisfying assignment gives a feasible solution to the new instance;
3. prove that any feasible solution to the new instance gives a satisfying assignment.

---

### 0.3 Decision versions used in this assignment

The reductions below use the following decision versions.

**Traveling-Salesman.** Given a complete weighted graph on a set of cities and a bound \(D\), decide whether there is a tour that visits every city exactly once, returns to the start, and has total length at most \(D\).

**3D-Matching.** Given three disjoint sets \(X,Y,Z\), all of the same size, and a collection of triples
$$
T\subseteq X\times Y\times Z,
$$
decide whether there is a perfect 3D-matching: a set of triples that covers every element of
$$
X\cup Y\cup Z
$$
exactly once.

**3-Color.** Given an undirected graph, decide whether its vertices can be colored with three colors so that adjacent vertices always receive different colors.

**Knapsack.** Given items with integer weights and integer profits, a capacity \(W\), and a profit requirement \(P\), decide whether some subset of items has total weight at most \(W\) and total profit at least \(P\).

---

### 0.4 Road map

Although the original instruction says that writing one reduction is sufficient, this submission gives all four requested reductions:
$$
3\text{-SAT}\le_p \text{Traveling-Salesman},
$$
$$
3\text{-SAT}\le_p \text{3D-Matching},
$$
$$
3\text{-SAT}\le_p \text{3-Color},
$$
$$
3\text{-SAT}\le_p \text{Knapsack}.
$$

The numbering is matched to the problem list: Problem 1 is Section 1, Problem 2 is Section 2, Problem 3 is Section 3, and Problem 4 is Section 4.

---

## 1. \(3\text{-SAT}\le_p\) Traveling-Salesman

### 1.1 Strategy

It is convenient to prove the reduction through Hamiltonian cycle:
$$
3\text{-SAT}
\le_p
\text{Directed-Hamiltonian-Cycle}
\le_p
\text{Hamiltonian-Cycle}
\le_p
\text{Traveling-Salesman}.
$$

Because the composition of polynomial-time reductions is still a polynomial-time reduction, this proves
$$
3\text{-SAT}\le_p \text{Traveling-Salesman}.
$$

The main idea is this. A Hamiltonian cycle is forced to choose one of two directions through each variable gadget. One direction means the variable is true; the other direction means the variable is false. Clause vertices can be inserted into the Hamiltonian cycle exactly when the corresponding clause has at least one true literal.

---

### 1.2 Building a directed Hamiltonian-cycle instance

Given
$$
\Phi=C_1\land C_2\land\cdots\land C_m
$$
with variables
$$
x_1,x_2,\ldots,x_n,
$$
construct a directed graph \(H_\Phi\).

For each variable \(x_i\), create a horizontal row of vertices
$$
v_{i,0},v_{i,1},\ldots,v_{i,3m+2}.
$$
For every consecutive pair in the row, add both directed edges:
$$
v_{i,q}\to v_{i,q+1}
\quad\text{and}\quad
v_{i,q+1}\to v_{i,q}
$$
for
$$
q=0,1,\ldots,3m+1.
$$

Thus the row can be traversed from left to right or from right to left.

Add two special vertices \(s\) and \(t\). Add edges from \(s\) to both endpoints of the first row:
$$
s\to v_{1,0},
\qquad
s\to v_{1,3m+2}.
$$
For each pair of consecutive rows \(i\) and \(i+1\), add directed edges from each endpoint of row \(i\) to each endpoint of row \(i+1\). This lets the Hamiltonian cycle choose the direction of each next row independently.

Finally, add edges from both endpoints of the last row to \(t\), and add the closing edge
$$
t\to s.
$$

If we ignore clauses for a moment, the graph has one natural Hamiltonian cycle for each truth assignment: row \(i\) is traversed left-to-right if \(x_i\) is set to true, and right-to-left if \(x_i\) is set to false.

---

### 1.3 Adding clause vertices

For every clause \(C_j\), add one clause vertex \(c_j\).

In each row \(i\), reserve the adjacent pair
$$
a_{i,j}=v_{i,3j},
\qquad
b_{i,j}=v_{i,3j+1}.
$$
The direct edges between these two vertices already exist in both directions. The clause vertex can be spliced into one of these two directed edges.

If the literal \(x_i\) appears in clause \(C_j\), add the two edges
$$
a_{i,j}\to c_j,
\qquad
c_j\to b_{i,j}.
$$
So \(c_j\) can be visited while row \(i\) is traversed left-to-right.

If the literal \(\neg x_i\) appears in clause \(C_j\), add the two edges
$$
b_{i,j}\to c_j,
\qquad
c_j\to a_{i,j}.
$$
So \(c_j\) can be visited while row \(i\) is traversed right-to-left.

Since every clause has three literal positions, every clause vertex receives exactly three possible detours, one for each literal position.

The number of row vertices is
$$
n(3m+3),
$$
and the number of clause vertices is \(m\). The number of edges is also polynomial in \(n+m\), so the construction is polynomial-time.

---

### 1.4 If \(\Phi\) is satisfiable, then \(H_\Phi\) has a directed Hamiltonian cycle

Assume \(\Phi\) has a satisfying assignment.

Traverse row \(i\) as follows:

- if \(x_i=\text{true}\), traverse row \(i\) from left to right;
- if \(x_i=\text{false}\), traverse row \(i\) from right to left.

This already visits all row vertices exactly once. The edges between consecutive rows connect the rows into one long directed path from \(s\) to \(t\), and the edge \(t\to s\) closes the cycle.

Now consider a clause
$$
C_j=(\ell_{j,1}\lor \ell_{j,2}\lor \ell_{j,3}).
$$
Because the assignment satisfies \(\Phi\), at least one literal in \(C_j\) is true. Choose one true literal in \(C_j\).

If the chosen literal is \(x_i\), then \(x_i=\text{true}\), so row \(i\) is being traversed left-to-right. Replace the direct edge
$$
a_{i,j}\to b_{i,j}
$$
by the detour
$$
a_{i,j}\to c_j\to b_{i,j}.
$$

If the chosen literal is \(\neg x_i\), then \(x_i=\text{false}\), so row \(i\) is being traversed right-to-left. Replace the direct edge
$$
b_{i,j}\to a_{i,j}
$$
by the detour
$$
b_{i,j}\to c_j\to a_{i,j}.
$$

Doing this once for every clause inserts every clause vertex exactly once. Therefore the directed graph \(H_\Phi\) has a directed Hamiltonian cycle.

---

### 1.5 If \(H_\Phi\) has a directed Hamiltonian cycle, then \(\Phi\) is satisfiable

Assume \(H_\Phi\) has a directed Hamiltonian cycle \(\Gamma\).

First remove all clause vertices from \(\Gamma\). Whenever \(\Gamma\) enters a clause vertex \(c_j\), it must leave along the matching outgoing edge of the same detour. In other words, if \(\Gamma\) uses
$$
a_{i,j}\to c_j,
$$
then it must continue with
$$
c_j\to b_{i,j},
$$
and if it uses
$$
b_{i,j}\to c_j,
$$
then it must continue with
$$
c_j\to a_{i,j}.
$$

This is the mate-edge property of the construction. The clause detour is only a replacement for one reserved adjacent row edge. If a Hamiltonian cycle entered a clause vertex through one row pair but exited through a different row pair, then one of the adjacent row segments would be broken, and some row vertex could not be visited exactly once.

Therefore, after deleting \(c_j\), we can replace the two detour edges by the original row edge between the mate pair. Repeating this for all clause vertices leaves a Hamiltonian cycle in the row-only graph.

In the row-only graph, each row must be traversed completely in one of two directions. Define an assignment by
$$
x_i=\text{true}
\quad\Longleftrightarrow\quad
\text{row }i\text{ is traversed left-to-right}.
$$

Now take any clause \(C_j\). Since \(\Gamma\) visits the clause vertex \(c_j\), it used one of the three detours corresponding to the three literals in \(C_j\).

If the detour was
$$
a_{i,j}\to c_j\to b_{i,j},
$$
then row \(i\) is traversed left-to-right, so \(x_i=\text{true}\). This detour exists only for the literal \(x_i\), so the clause has a true literal.

If the detour was
$$
b_{i,j}\to c_j\to a_{i,j},
$$
then row \(i\) is traversed right-to-left, so \(x_i=\text{false}\). This detour exists only for the literal \(\neg x_i\), so the clause again has a true literal.

Thus every clause is satisfied. Hence \(\Phi\) is satisfiable.

---

### 1.6 From directed Hamiltonian cycle to undirected Hamiltonian cycle

To connect this to the usual undirected Hamiltonian-cycle problem, transform every directed vertex \(v\) into three undirected vertices
$$
v^{in},\quad v^{mid},\quad v^{out},
$$
with edges
$$
\{v^{in},v^{mid}\},
\qquad
\{v^{mid},v^{out}\}.
$$

For every directed edge
$$
u\to v
$$
in \(H_\Phi\), add the undirected edge
$$
\{u^{out},v^{in}\}.
$$

The middle vertex \(v^{mid}\) has degree two inside its small path, so every Hamiltonian cycle must pass through the three vertices of the gadget consecutively. The external edges then force the order of the original vertices to follow directed edges of \(H_\Phi\). Therefore the directed graph has a directed Hamiltonian cycle if and only if the constructed undirected graph has a Hamiltonian cycle.

This transformation triples the number of vertices and increases the number of edges only polynomially.

---

### 1.7 From Hamiltonian cycle to Traveling-Salesman

Let
$$
G=(V,E)
$$
be the undirected graph obtained above, and let
$$
N=|V|.
$$
Create a TSP instance with one city for each vertex of \(G\). For every pair of distinct cities \(u,v\), define
$$
d(u,v)=
\begin{cases}
1, & \text{if }\{u,v\}\in E,\\
2, & \text{if }\{u,v\}\notin E.
\end{cases}
$$
Set the TSP bound to
$$
D=N.
$$

If \(G\) has a Hamiltonian cycle, then following that cycle gives a TSP tour using \(N\) edges of cost \(1\). Its total cost is exactly \(N\), so the TSP instance is a yes-instance.

Conversely, suppose the TSP instance has a tour of cost at most \(N\). A tour on \(N\) cities uses exactly \(N\) edges, and every edge has cost at least \(1\). Therefore a tour of total cost at most \(N\) must use only edges of cost \(1\). These cost-\(1\) edges are exactly the edges of \(G\), so the tour is a Hamiltonian cycle of \(G\).

Thus
$$
G\text{ has a Hamiltonian cycle}
\quad\Longleftrightarrow\quad
\text{the TSP instance has a tour of length at most }N.
$$

Combining the steps gives
$$
\boxed{3\text{-SAT}\le_p \text{Traveling-Salesman}.}
$$

---

## 2. \(3\text{-SAT}\le_p\) 3D-Matching

### 2.1 Problem description

A 3D-Matching instance consists of three disjoint sets
$$
X,Y,Z
$$
of equal size, together with a collection of triples
$$
T\subseteq X\times Y\times Z.
$$
A perfect 3D-matching is a set of triples such that every element of
$$
X\cup Y\cup Z
$$
appears in exactly one chosen triple.

The reduction below builds a perfect 3D-matching instance from a 3-SAT formula.

---

### 2.2 Variable cycles and literal tokens

For each variable \(x_i\), let \(r_i\) be the number of times \(x_i\) or \(\neg x_i\) appears in the formula. Since there are three literal positions per clause,
$$
\sum_i r_i=3m.
$$

For variable \(x_i\), create \(2r_i\) core elements
$$
a_{i,1},a_{i,2},\ldots,a_{i,2r_i}.
$$
Put the odd-indexed core elements in \(X\) and the even-indexed core elements in \(Y\):
$$
a_{i,1},a_{i,3},\ldots,a_{i,2r_i-1}\in X,
$$
$$
a_{i,2},a_{i,4},\ldots,a_{i,2r_i}\in Y.
$$

Also create \(2r_i\) token elements in \(Z\):
$$
z_{i,1},z_{i,2},\ldots,z_{i,2r_i}.
$$

The odd tokens are used for negative occurrences of \(x_i\), together with dummy tokens if necessary. The even tokens are used for positive occurrences of \(x_i\), together with dummy tokens if necessary.

More explicitly:

- each occurrence of \(\neg x_i\) is assigned to one odd token \(z_{i,2q-1}\);
- each occurrence of \(x_i\) is assigned to one even token \(z_{i,2q}\);
- unused token positions are filled with private dummy tokens.

For each
$$
q=1,2,\ldots,2r_i,
$$
add the variable triple
$$
(a_{i,q},a_{i,q+1},z_{i,q}),
$$
where indices wrap around, so
$$
a_{i,2r_i+1}=a_{i,1}.
$$
Each such triple contains exactly one element from \(X\), one from \(Y\), and one from \(Z\), because the two adjacent core elements have opposite parity.

---

### 2.3 The truth choice inside one variable gadget

The core elements of variable \(x_i\) form an even cycle. To cover all \(2r_i\) core elements using disjoint variable triples, there are exactly two possible choices:

1. choose all odd triples
   $$
   (a_{i,1},a_{i,2},z_{i,1}),
   (a_{i,3},a_{i,4},z_{i,3}),
   \ldots,
   (a_{i,2r_i-1},a_{i,2r_i},z_{i,2r_i-1});
   $$
2. choose all even triples
   $$
   (a_{i,2},a_{i,3},z_{i,2}),
   (a_{i,4},a_{i,5},z_{i,4}),
   \ldots,
   (a_{i,2r_i},a_{i,1},z_{i,2r_i}).
   $$

Interpret these two choices as follows:
$$
\text{odd triples chosen}\quad\Longleftrightarrow\quad x_i=\text{true},
$$
$$
\text{even triples chosen}\quad\Longleftrightarrow\quad x_i=\text{false}.
$$

If \(x_i\) is true, the odd tokens are covered. These include the tokens for \(\neg x_i\), which are exactly the false literal occurrences under this assignment. The positive occurrence tokens remain available.

If \(x_i\) is false, the even tokens are covered. These include the tokens for \(x_i\), which are exactly the false literal occurrences under this assignment. The negative occurrence tokens remain available.

Thus an available actual occurrence token represents a literal that is true.

---

### 2.4 Clause triples

For each clause
$$
C_j=(\ell_{j,1}\lor \ell_{j,2}\lor \ell_{j,3}),
$$
create one clause element
$$
c_j\in X
$$
and three helper elements
$$
h_{j,1},h_{j,2},h_{j,3}\in Y.
$$

Let \(z(\ell_{j,q})\) be the token assigned to the literal occurrence \(\ell_{j,q}\). Add the three clause triples
$$
(c_j,h_{j,1},z(\ell_{j,1})),
$$
$$
(c_j,h_{j,2},z(\ell_{j,2})),
$$
$$
(c_j,h_{j,3},z(\ell_{j,3})).
$$

Since all three triples contain \(c_j\), a perfect matching can choose at most one of them. Since \(c_j\) must be covered, a perfect matching must choose exactly one of them.

Choosing one of these triples means choosing one literal to satisfy the clause.

---

### 2.5 Cleanup triples

After variable triples and clause triples are chosen, there will be unused helper elements and unused token elements. The cleanup triples cover these remaining elements without changing the truth logic.

Create
$$
2m
$$
cleanup elements
$$
g_1,g_2,\ldots,g_{2m}\in X.
$$

For every cleanup element \(g_p\), every clause helper \(h_{j,q}\), and every token \(z\), add the cleanup triple
$$
(g_p,h_{j,q},z).
$$

This is a complete cleanup pool: any remaining helper can be matched with any remaining token using one unused cleanup element.

Now count the three parts:

- \(X\) contains \(3m\) odd core elements, \(m\) clause elements, and \(2m\) cleanup elements, so
  $$
  |X|=3m+m+2m=6m.
  $$
- \(Y\) contains \(3m\) even core elements and \(3m\) helpers, so
  $$
  |Y|=3m+3m=6m.
  $$
- \(Z\) contains \(2\cdot 3m=6m\) tokens, so
  $$
  |Z|=6m.
  $$

Therefore the constructed instance is a valid perfect 3D-matching instance.

---

### 2.6 If \(\Phi\) is satisfiable, then the 3D-matching instance has a perfect matching

Assume \(\Phi\) has a satisfying assignment.

For every variable \(x_i\):

- if \(x_i=\text{true}\), choose all odd triples in its variable cycle;
- if \(x_i=\text{false}\), choose all even triples in its variable cycle.

This covers every core element exactly once. It also covers exactly the literal tokens corresponding to false literal occurrences, plus some dummy tokens.

For every clause \(C_j\), choose one literal that is true under the assignment. The token of that true literal is not covered by the variable gadget, so choose the corresponding clause triple.

After this step:

- every clause element \(c_j\) is covered;
- exactly one helper in each clause is covered, so \(2m\) helpers remain;
- the number of remaining tokens is
  $$
  6m-3m-m=2m.
  $$

There are exactly \(2m\) cleanup elements. Since every cleanup element can be matched with any remaining helper and any remaining token, pair the remaining helpers and tokens arbitrarily and cover them with cleanup triples.

Now every element of \(X\cup Y\cup Z\) is covered exactly once. Hence the constructed 3D-matching instance has a perfect matching.

---

### 2.7 If the 3D-matching instance has a perfect matching, then \(\Phi\) is satisfiable

Assume the constructed 3D-matching instance has a perfect matching \(M\).

Only variable triples contain core elements. Therefore, for each variable \(x_i\), all its core elements must be covered by variable triples. As shown in Section 2.3, this forces exactly one of two choices:

- all odd triples are chosen;
- all even triples are chosen.

Define the truth assignment by
$$
x_i=\text{true}
\quad\Longleftrightarrow\quad
M\text{ chooses the odd triples of }x_i.
$$

Now consider any clause \(C_j\). Its clause element \(c_j\) appears only in the three clause triples for \(C_j\). Since \(c_j\) must be covered, \(M\) chooses exactly one of those three clause triples.

Suppose the chosen clause triple uses the token for a positive occurrence \(x_i\). That token is an even token. It is available only if the even variable triples were not chosen, which means the odd triples were chosen. Therefore \(x_i=\text{true}\), so the literal \(x_i\) is true.

Suppose the chosen clause triple uses the token for a negative occurrence \(\neg x_i\). That token is an odd token. It is available only if the odd variable triples were not chosen, which means the even triples were chosen. Therefore \(x_i=\text{false}\), so the literal \(\neg x_i\) is true.

Thus the chosen clause triple always corresponds to a true literal. Since every clause element must be covered, every clause has at least one true literal. Hence \(\Phi\) is satisfiable.

---

### 2.8 Polynomial size

The construction uses:

- \(O(m)\) core elements;
- \(O(m)\) token elements;
- \(O(m)\) clause and helper elements;
- \(O(m)\) cleanup elements.

The variable triples and clause triples are \(O(m)\). The cleanup triples are at most
$$
(2m)(3m)(6m)=O(m^3),
$$
which is still polynomial.

Therefore the transformation is polynomial-time, and
$$
\boxed{3\text{-SAT}\le_p \text{3D-Matching}.}
$$

---

## 3. \(3\text{-SAT}\le_p\) 3-Color

### 3.1 Problem description

A 3-Color instance is an undirected graph \(G\). The question is whether each vertex can be assigned one of three colors so that adjacent vertices always have different colors.

The reduction uses three special color names:
$$
T,\quad F,\quad B.
$$
They stand for true, false, and base.

---

### 3.2 The palette and variable gadgets

Create three special vertices, also called
$$
T,F,B,
$$
and connect them in a triangle. Therefore, in every proper 3-coloring, these three vertices receive three different colors.

For every variable \(x_i\), create two vertices:
$$
x_i
\quad\text{and}\quad
\neg x_i.
$$
Connect both of them to \(B\), and also connect them to each other:
$$
\{x_i,B\},
\qquad
\{\neg x_i,B\},
\qquad
\{x_i,\neg x_i\}.
$$

Because both literal vertices are adjacent to \(B\), neither can use the base color. Because they are adjacent to each other, they must use the two remaining colors in opposite ways.

So each variable gadget has exactly two truth choices:
$$
x_i\text{ has color }T,
\ \neg x_i\text{ has color }F,
$$
or
$$
x_i\text{ has color }F,
\ \neg x_i\text{ has color }T.
$$

Interpret
$$
x_i=\text{true}
\quad\Longleftrightarrow\quad
x_i\text{ has color }T.
$$

---

### 3.3 A two-input OR gadget

The clause construction uses a small OR gadget.

Given two input vertices \(a,b\) and one output vertex \(o\), add two auxiliary vertices \(p,q\) and the five edges
$$
\{a,p\},
\quad
\{b,q\},
\quad
\{p,q\},
\quad
\{p,o\},
\quad
\{q,o\}.
$$

Assume the inputs \(a,b\) are already colored either \(T\) or \(F\).

If both inputs are colored \(F\), then \(p\) and \(q\) cannot be \(F\), and since they are adjacent, they must use \(T\) and \(B\) in some order. The output \(o\), adjacent to both \(p\) and \(q\), is then forced to have color \(F\).

If at least one input is colored \(T\), then the gadget can be colored with output \(o\) colored \(T\). For example, if \(a=T\) and \(b=F\), choose
$$
p=F,
\qquad
q=B,
\qquad
o=T.
$$
The other cases are symmetric or easier.

Thus the gadget has the property needed for OR:

- if \(a=b=F\), the output is forced to be \(F\);
- if \(a\lor b\) is true, the output can be colored \(T\).

---

### 3.4 Clause gadget

For a clause
$$
C_j=(\ell_{j,1}\lor \ell_{j,2}\lor \ell_{j,3}),
$$
construct two OR gadgets.

First, combine \(\ell_{j,1}\) and \(\ell_{j,2}\) with output \(y_j\):
$$
y_j=\ell_{j,1}\lor \ell_{j,2}.
$$

Second, combine \(y_j\) and \(\ell_{j,3}\) with output \(o_j\):
$$
o_j=y_j\lor \ell_{j,3}.
$$

Finally, connect \(o_j\) to both \(F\) and \(B\):
$$
\{o_j,F\},
\qquad
\{o_j,B\}.
$$
Since \(o_j\) is adjacent to \(F\) and \(B\), it is forced to have color \(T\).

Now observe the behavior.

If all three literals are false, then the first OR gadget forces \(y_j=F\), and then the second OR gadget forces \(o_j=F\). But \(o_j\) is adjacent to \(F\), which is impossible.

If at least one of the three literals is true, then the two OR gadgets can be colored so that \(o_j=T\). Since \(o_j\) is adjacent only to \(F\) and \(B\) among the special color vertices, this is valid.

Therefore the clause gadget is colorable exactly when the clause has at least one true literal.

---

### 3.5 If \(\Phi\) is satisfiable, then the graph is 3-colorable

Assume \(\Phi\) has a satisfying assignment.

Color the special triangle with the three different colors \(T,F,B\).

For every variable \(x_i\):

- if \(x_i=\text{true}\), color the vertex \(x_i\) with \(T\) and \(\neg x_i\) with \(F\);
- if \(x_i=\text{false}\), color the vertex \(x_i\) with \(F\) and \(\neg x_i\) with \(T\).

This properly colors all variable gadgets.

Now take any clause \(C_j\). Since the assignment satisfies \(\Phi\), the clause has at least one true literal. By the property of the clause gadget, the gadget can be extended to a proper coloring with output \(o_j=T\). This is compatible with the edges from \(o_j\) to \(F\) and \(B\).

Doing this for every clause gives a proper 3-coloring of the whole graph.

---

### 3.6 If the graph is 3-colorable, then \(\Phi\) is satisfiable

Assume the constructed graph has a proper 3-coloring.

The triangle \(T,F,B\) uses three different colors. Since every literal vertex is adjacent to \(B\), each literal vertex has color \(T\) or \(F\). Since \(x_i\) and \(\neg x_i\) are adjacent, they have opposite colors.

Define a truth assignment by
$$
x_i=\text{true}
\quad\Longleftrightarrow\quad
x_i\text{ has color }T.
$$

Now consider any clause \(C_j\). Its output vertex \(o_j\) is adjacent to both \(F\) and \(B\), so \(o_j\) must be colored \(T\).

If all three literals in \(C_j\) were colored \(F\), then the first OR gadget would force \(y_j=F\), and the second OR gadget would force \(o_j=F\), contradicting \(o_j=T\).

Therefore at least one literal in \(C_j\) has color \(T\), so at least one literal in \(C_j\) is true under the assignment. This holds for every clause, so \(\Phi\) is satisfiable.

---

### 3.7 Polynomial size

The graph contains:

- three special vertices;
- two literal vertices for each variable;
- six auxiliary vertices for each clause gadget.

The number of vertices and edges is therefore
$$
O(n+m).
$$
The construction is polynomial-time, and
$$
\boxed{3\text{-SAT}\le_p \text{3-Color}.}
$$

---

## 4. \(3\text{-SAT}\le_p\) Knapsack

### 4.1 Strategy

First reduce 3-SAT to Subset Sum using digit columns. Then convert the Subset Sum instance to Knapsack by making every item have profit equal to weight.

The main trick is to create one digit column for every variable and one digit column for every clause. Variable columns force the solution to choose exactly one truth value for every variable. Clause columns force every clause to receive at least one true literal.

---

### 4.2 Number construction

Use base \(10\). Each number has
$$
n+m
$$
digits:

- the first \(n\) digit columns correspond to variables \(x_1,x_2,\ldots,x_n\);
- the last \(m\) digit columns correspond to clauses \(C_1,C_2,\ldots,C_m\).

For every variable \(x_i\), create two numbers:
$$
A_i
\quad\text{and}\quad
B_i.
$$
The number \(A_i\) represents setting \(x_i\) to true. The number \(B_i\) represents setting \(x_i\) to false.

Both \(A_i\) and \(B_i\) have digit \(1\) in the variable column for \(x_i\), and digit \(0\) in all other variable columns.

In the clause columns:

- \(A_i\) has digit \(1\) in column \(C_j\) if the literal \(x_i\) appears in \(C_j\);
- \(B_i\) has digit \(1\) in column \(C_j\) if the literal \(\neg x_i\) appears in \(C_j\);
- otherwise the digit is \(0\).

For every clause \(C_j\), create two slack numbers:
$$
S_{j,1}
\quad\text{and}\quad
S_{j,2}.
$$
The number \(S_{j,1}\) has digit \(1\) in clause column \(C_j\) and zeros elsewhere. The number \(S_{j,2}\) has digit \(2\) in clause column \(C_j\) and zeros elsewhere.

The target number \(W\) has:

- digit \(1\) in every variable column;
- digit \(4\) in every clause column.

So
$$
W=(\underbrace{1,1,\ldots,1}_{n\text{ variable columns}},
\underbrace{4,4,\ldots,4}_{m\text{ clause columns}})_{10}.
$$

No carries can occur, because every column sum is at most \(6\), which is less than the base \(10\).

---

### 4.3 If \(\Phi\) is satisfiable, then the Subset Sum instance has a solution

Assume \(\Phi\) has a satisfying assignment.

For every variable \(x_i\):

- if \(x_i=\text{true}\), choose \(A_i\);
- if \(x_i=\text{false}\), choose \(B_i\).

Then every variable column sums to exactly \(1\), matching the target.

Now consider a clause \(C_j\). Let \(q_j\) be the number of true literal positions in \(C_j\) under the assignment. Since the assignment satisfies \(\Phi\),
$$
q_j\in\{1,2,3\}.
$$
The chosen variable numbers contribute exactly \(q_j\) to clause column \(C_j\).

Use the slack numbers to bring this column total to \(4\):

- if \(q_j=1\), choose both \(S_{j,1}\) and \(S_{j,2}\), adding \(1+2=3\);
- if \(q_j=2\), choose \(S_{j,2}\), adding \(2\);
- if \(q_j=3\), choose \(S_{j,1}\), adding \(1\).

Thus every clause column also sums to \(4\). Therefore the selected numbers sum exactly to \(W\).

---

### 4.4 If the Subset Sum instance has a solution, then \(\Phi\) is satisfiable

Assume some subset of the constructed numbers sums to \(W\).

Because no carries are possible, every digit column must match the target independently.

In the variable column for \(x_i\), the only numbers with digit \(1\) are \(A_i\) and \(B_i\). The target digit is \(1\). Therefore the subset must choose exactly one of \(A_i\) and \(B_i\).

Define the assignment by
$$
x_i=\text{true}
\quad\Longleftrightarrow\quad
A_i\text{ is chosen}.
$$

Now consider a clause column \(C_j\). Let \(q_j\) be the contribution from the chosen variable numbers. This is the number of true literal positions in \(C_j\) under the assignment.

The two slack numbers for the clause can contribute at most
$$
1+2=3.
$$
The target clause digit is \(4\). Therefore \(q_j\) cannot be \(0\), because then the maximum possible column total would be only \(3\).

Hence
$$
q_j\ge 1
$$
for every clause \(C_j\). Every clause has at least one true literal, so \(\Phi\) is satisfiable.

---

### 4.5 Converting Subset Sum to Knapsack

Now create a Knapsack instance from the Subset Sum instance.

For every constructed number \(N_r\), create one item with
$$
\text{weight}(r)=N_r
$$
and
$$
\text{profit}(r)=N_r.
$$
Set the knapsack capacity to
$$
W
$$
and the required profit to
$$
P=W.
$$

If a subset of numbers sums exactly to \(W\), then the corresponding items have total weight \(W\) and total profit \(W\). So the Knapsack instance is feasible.

Conversely, suppose the Knapsack instance has a feasible subset. Since every item has profit equal to weight, the total profit equals the total weight. Feasibility gives
$$
\text{total weight}\le W
$$
and
$$
\text{total profit}\ge W.
$$
Therefore
$$
\text{total weight}=\text{total profit}=W.
$$
So the corresponding numbers form a Subset Sum solution.

Thus the Subset Sum instance is a yes-instance if and only if the Knapsack instance is a yes-instance.

---

### 4.6 Polynomial size

There are
$$
2n+2m
$$
constructed numbers. Each number has
$$
n+m
$$
decimal digits, so its binary encoding length is also polynomial in \(n+m\).

The transformation is therefore polynomial-time.

Combining the digit construction with the Subset Sum to Knapsack conversion gives
$$
\boxed{3\text{-SAT}\le_p \text{Knapsack}.}
$$

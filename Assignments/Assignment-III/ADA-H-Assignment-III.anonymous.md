# ADA-H - Assignment - III

**Name:** ***

**Student ID:** ***

**Date: **2026.04.21

## 0. Preface

For a completed poly tutorial in Chinese, which was written couple of years ago by myself, visit: [浅析多项式](http://blog.tsawke.com?t=Polynomial).

## 1. Convolution

Firstly, we need to clarify when FFT(Fast Fourier Transform) is needed.

That is, we calculating the convolution of two polynomials.

Define $A, B, C$ as the polys, $a_i, b_i, c_i$ as the coefficients, which is:
$$
A = \sum_{i} a_i \cdot x^i
$$
So do $B$ and $C$.

Then the convolution is:
$$
C = A \ast B.
$$
Which is:
$$
c_i = \sum_{j = 0}^i a_j \times b_{i - j}
$$
Or:
$$
c_k = \sum_{i, j}^{i + j = k}a_i \times b_j
$$
The trivial time complexity of calculation is obviously $O(n^2)$, our aim is to optimize it to $O(n \log n)$.

## 2. Preliminaries

It's recommended that you learn the algorithm directly, and then loop up the unknown knowledge in Preliminaries part.

### 2.1 Root of Unity

#### 2.1.1 Definition

For $\omega^n = 1$ with $\omega \neq 1$, we call $\omega$ an $n$-th root of unity. It may be defined either modulo some integer or over the complex numbers.

#### 2.1.2 In Complex Plane

Consider dividing the unit circle into $n$ equal parts, and taking the complex numbers corresponding to these $n$ points.

Starting from the positive $x$-axis, i.e. $(1, 0)$, we number them counterclockwise from $0$. Denote the $k$-th complex number by $\omega_n^k$.

Then, for the complex number with the smallest positive argument, namely $\omega_n^1$, by the multiplication rule of complex numbers, we have
$$
(\omega_n^1)^k = \omega_n^k.
$$
Therefore
$$
(\omega_n^1)^n = \omega_n^n = \omega_n^0 = 1.
$$
So $\omega_n^1$ is indeed an $n$-th root of unity in the complex sense.

---

In polar form, every complex number on the unit circle has modulus $1$, and is completely determined by its argument. Hence the $k$-th $n$-th root of unity can be written as:
$$
\omega_n^k = \operatorname{cis}\left(\frac{2\pi k}{n}\right),
$$
where
$$
\operatorname{cis}\theta = \cos\theta + i\sin\theta.
$$

---

Equivalently, in Euler form:
$$
\omega_n^k = e^{\frac{2\pi i k}{n}}.
$$
This form makes the power rule especially clear:
$$
\left(e^{\frac{2\pi i}{n}}\right)^k = e^{\frac{2\pi i k}{n}},
$$

> **Euler's Formula** states that
> $$
> e^{i\theta} = \cos\theta + i\sin\theta.
> $$
>
> It connects the exponential form and the trigonometric form of a complex number on the unit circle.
>
> Geometrically, $e^{i\theta}$ represents the point on the unit circle with argument $\theta$, whose coordinates are
> $$
> (\cos\theta, \sin\theta).
> $$
>
> This is especially useful because multiplication corresponds to adding arguments:
> $$
> e^{i\alpha} e^{i\beta} = e^{i(\alpha+\beta)}.
> $$
>
> For roots of unity, we can therefore write
> $$
> \omega_n^k = e^{\frac{2\pi i k}{n}}.
> $$

---

Plus, we have two key but obvious characteristic of the root of unity:
$$
\omega_n^k = \omega_{an}^{ak}
$$

$$
\omega_n^{k + \tfrac{n}{2}} = -\omega_n^k
$$

---

Which is what we'll use in FFT.

#### 2.1.3 In Modular Arithmetic

Under modular arithmetic, we want a root of unity s.t. the same requirements.

This is where **primitive roots** come in.

For a modulus $P$, if there exists an integer $g$ such that
$$
g^1, g^2, g^3, \dots, g^{P-1}
$$
generate all non-zero residue classes modulo $P$, then $g$ is called a **primitive root modulo $P$**.

So the powers of $g$ will reach all nonzero values modulo $P$, and the order of $g$ is exactly $P-1$.

> The order of an element in modular arithmetic, is the minimum $k$ s.t. $a^k \equiv 1 \pmod{P}$, where $k$ is the order of $a$ in the multiplicative group of modulo $P$.

> Notice that usually we need to make sure $P$ is a prime, otherwise the primitive root might not exist, which we'll talk about later.

---

Then the next procedure is to find out the root of unity from primitive root:

Assume $P$ is a prime, $g$ is a primitive root modulo $P$, and
$$
n \mid (P-1).
$$
Then define
$$
g_n = g^{\frac{P-1}{n}}.
$$
Its $k$-th power is
$$
g_n^k = \left(g^{\frac{P-1}{n}}\right)^k.
$$

---

Now let us verify that $g_n$ behaves like an $n$-th root of unity.
$$
g_n^n = \left(g^{\frac{P-1}{n}}\right)^n = g^{P-1} \equiv 1 \pmod P,
$$
which is for the **Fermat's little theorem**.

> **Fermat's Little Theorem** states that if \(P\) is a prime and \(a \not\equiv 0 \pmod P\), then
> $$
> a^{P-1} \equiv 1 \pmod P.
> $$
>
> Equivalently, for any integer \(a\),
> $$
> a^P \equiv a \pmod P.
> $$
>
> Intuitively, it tells us that under a prime modulus, powers of a nonzero number eventually cycle back to \(1\) after length \(P-1\).
>
> > Proof: To Be Patched.

---

Also, for any positive integer $a$,
$$
g_{an}^{ak}
= \left(g^{\frac{P-1}{an}}\right)^{ak}
= \left(g^{\frac{P-1}{n}}\right)^k
= g_n^k.
$$

And of course,
$$
g_n^0 = 1.
$$

---

Plus, $g_n$ has order exactly $n$.  

Since $g$ has order $P-1$, the order of $g^{\frac{P-1}{n}}$ is
$$
\frac{P-1}{\gcd\left(P-1,\frac{P-1}{n}\right)} = n.
$$
So $g_n$ is the modular analogue of a **primitive $n$-th root of unity**.

> Thinking we switch our step from length of $1$ to length of $\dfrac{P - 1}{n}$.
>
> That is a prob of the relation between length of the whole cycle and the length of a step.

---

When $n$ is even, we also have the counterpart of the complex identity
$$
\omega_n^{k+\frac n2} = -\omega_n^k.
$$
Since
$$
g_n^{\frac n2}
= \left(g^{\frac{P-1}{n}}\right)^{\frac n2}
= g^{\frac{P-1}{2}},
$$
and $g$ is a primitive root modulo an odd prime $P$, $g^{\frac{P-1}{2}}$ is the unique element of order $2$, namely
$$
g^{\frac{P-1}{2}} \equiv -1 \pmod P.
$$
Hence
$$
g_n^{k+\frac n2}
= g_n^k \cdot g_n^{\frac n2}
\equiv -g_n^k \pmod P.
$$

---

Therefore, under modular arithmetic, we may use
$$
g_n^k = \left(g^{\frac{P-1}{n}}\right)^k
$$
as a direct replacement for $\omega_n^k$.

---

This is exactly the foundation of **NTT (Number Theoretic Transform)**: 


> In practice, we usually choose a prime of the form
> $$
> P = c \cdot 2^t + 1,
> $$
> so that large power-of-two lengths divide $P-1$. 
>
> Then FFT-style divide-and-conquer works naturally under modulo $P$, which is why such primes are especially suitable for NTT.
>
> For instance, we usually choose $998244353 = 119 \cdot 2^{23} + 1$.

### 2.2 Geometric Series Summation Formula

There is not much to say here. If the common ratio is $q$, then we have the following formula.
$$
S_n = a_1 \dfrac{1-q^n}{1-q}
$$

## 3. Fast Fourier Transform

### 3.1 Outline

The workflow of FFT is simple:

1. Transform the coefficient representation of \(A\) and \(B\) into point-value representation.
2. Multiply the values pointwise.
3. Apply the inverse transform to recover the coefficients of \(C\).


That is, instead of directly computing
$$
C = A \ast B
$$
in coefficient form, we compute
$$
C(\omega_n^k) = A(\omega_n^k) \cdot B(\omega_n^k)
$$
for suitable roots of unity, and then transform back.

So the core problem is not the pointwise multiplication itself, then the key is to implement the transform in $O(n \log n)$ instead of \(O(n^2)\).

### 3.2 DFT and IDFT

Recall that for a polynomial
$$
A(x) = \sum_{i=0}^{n-1} a_i x^i,
$$
its values on
$$
\omega_n^0, \omega_n^1, \omega_n^2, \dots, \omega_n^{n-1}
$$
form its **Discrete Fourier Transform (DFT)**.

Suppose the transformed values are
$$
(y_0, y_1, y_2, \dots, y_{n-1}),
$$
where
$$
y_i = A(\omega_n^i).
$$

---

Now define another polynomial
$$
B(x) = \sum_{i=0}^{n-1} y_i x^i.
$$
If we evaluate it at the reciprocals of the roots of unity, namely
$$
\omega_n^0, \omega_n^{-1}, \omega_n^{-2}, \dots, \omega_n^{-(n-1)},
$$
and denote the result by
$$
(z_0, z_1, z_2, \dots, z_{n-1}),
$$
then
$$
\begin{aligned}
z_k
&= \sum_{i=0}^{n-1} y_i (\omega_n^{-k})^i \\
&= \sum_{i=0}^{n-1} \left( \sum_{j=0}^{n-1} a_j (\omega_n^i)^j \right) (\omega_n^{-k})^i \\
&= \sum_{j=0}^{n-1} a_j \left( \sum_{i=0}^{n-1} (\omega_n^{j-k})^i \right).
\end{aligned}
$$

---

Now consider
$$
\sum_{i=0}^{n-1} (\omega_n^{j-k})^i.
$$
If \(j=k\), then every term equals \(1\), so the sum is
$$
n.
$$
Otherwise, it is a geometric series with ratio \(\omega_n^{j-k} \neq 1\), hence its sum is
$$
0.
$$
Therefore,
$$
z_k = n a_k,
$$
which means
$$
a_k = \frac{z_k}{n}.
$$

This is exactly the inverse transform. In other words, after applying DFT, we may treat the transformed values as coefficients of a new polynomial, evaluate it again at the reciprocal roots of unity, and finally divide each result by \(n\). That recovers the original coefficients.

So the remaining question is simple: how do we make this transform faster than the naive \(O(n^2)\)?

### 3.3 Fast Fourier Transform

Consider again
$$
A(x) = \sum_{i=0}^{n-1} a_i x^i.
$$
Split it by parity of the index:
$$
\begin{aligned}
A_0(x) &= a_0 + a_2 x + a_4 x^2 + \cdots + a_{n-2} x^{\frac{n}{2}-1}, \\
A_1(x) &= a_1 + a_3 x + a_5 x^2 + \cdots + a_{n-1} x^{\frac{n}{2}-1}.
\end{aligned}
$$
Then we may rewrite \(A(x)\) as
$$
A(x) = A_0(x^2) + x A_1(x^2).
$$

Now evaluate it at \(\omega_n^k\) for \(0 \le k < \frac{n}{2}\):
$$
\begin{aligned}
A(\omega_n^k)
&= A_0(\omega_n^{2k}) + \omega_n^k A_1(\omega_n^{2k}) \\
&= A_0(\omega_{n/2}^k) + \omega_n^k A_1(\omega_{n/2}^k).
\end{aligned}
$$

For the other half, evaluate at \(\omega_n^{k+\frac{n}{2}}\):
$$
\begin{aligned}
A\left(\omega_n^{k+\frac{n}{2}}\right)
&= A_0\left(\omega_n^{2k+n}\right) + \omega_n^{k+\frac{n}{2}} A_1\left(\omega_n^{2k+n}\right) \\
&= A_0(\omega_{n/2}^k) - \omega_n^k A_1(\omega_{n/2}^k).
\end{aligned}
$$

So once we know the values of \(A_0\) and \(A_1\) on the \(\frac{n}{2}\)-th roots of unity, we can combine them in linear time to obtain all \(n\) values of \(A\).

This gives the recurrence
$$
T(n) = 2T\left(\frac{n}{2}\right) + O(n),
$$
and therefore
$$
T(n) = O(n \log n).
$$

This is the core idea of FFT: divide by parity, recurse on two half-sized problems, and merge in linear time.

> In practical, we usually require the transform length \(n\) to be a power of two:
> $$
> n = 2^t.
> $$
> If the current length does not satisfy this, we simply pad trailing zeros until it does.

> Note: This is the so called **butterfly operation**.
>
> ```
> a --------\      /-------- u
>         \    /
>          \  /
>          /  \
>         /    \
> b --×ω----/      \-------- v
> ```
>
> In which $u = a + \omega b, v = a - \omega b$, looks like a butterfly, right?

### 3.4 Iterative Optimization

The recursive version is already asymptotically optimal, but it is not the most implementation-friendly form.

In practice, FFT is usually written iteratively.

The standard iterative implementation is based on the **Cooley-Tukey** structure.

If you draw the recursion tree carefully, you will find that the visiting order of indices is exactly the order obtained by reversing their binary representations.

For example, under length \(8\):

```mermaid
graph TD
    A["000 001 010 011 100 101 110 111<br/>0 1 2 3 4 5 6 7"]

    B["000 010 100 110<br/>0 2 4 6"]
    C["001 011 101 111<br/>1 3 5 7"]

    D["000 100<br/>0 4"]
    E["010 110<br/>2 6"]
    F["001 101<br/>1 5"]
    G["011 111<br/>3 7"]

    H["000<br/>0"]
    I["100<br/>4"]
    J["010<br/>2"]
    K["110<br/>6"]
    L["001<br/>1"]
    M["101<br/>5"]
    N["011<br/>3"]
    O["111<br/>7"]

    A --> B
    A --> C

    B --> D
    B --> E
    C --> F
    C --> G

    D --> H
    D --> I
    E --> J
    E --> K
    F --> L
    F --> M
    G --> N
    G --> O
```

| Original Index | Binary | Reversed | New Index |
| :------------: | :----: | :------: | :-------: |
|       0        |  000   |   000    |     0     |
|       1        |  001   |   100    |     4     |
|       2        |  010   |   010    |     2     |
|       3        |  011   |   110    |     6     |
|       4        |  100   |   001    |     1     |
|       5        |  101   |   101    |     5     |
|       6        |  110   |   011    |     3     |
|       7        |  111   |   111    |     7     |

This is called **bit-reversal permutation**.

So before doing the iterative butterfly merges, we first reorder the coefficients according to bit-reversed indices.

A naive simulation of bit-reversal takes \(O(n \log n)\), which is still not ideal. Fortunately, we can compute the permutation array in linear time:

```cpp
void Reverse(void){
    int len = poly.size();
    pos.resize(len);
    if(len > 0)pos[0] = 0;
    for(int i = 1; i < len; ++i)
        pos[i] = (pos[i >> 1] >> 1) | (i & 1 ? len >> 1 : 0);
    for(int i = 0; i < len; ++i)
        if(i < pos[i])swap(poly[i], poly[pos[i]]);
}
```

> The key observation is that the bit-reversed value of \(i\) can be derived from that of \(i \gg 1\).
>
> Suppose the \(t\)-bit binary representation of \(i\) is
> $$
> i = (b_{t-1} b_{t-2} \cdots b_1 b_0)_2.
> $$
> Then its bit-reversal is
> $$
> \operatorname{rev}(i) = (b_0 b_1 \cdots b_{t-2} b_{t-1})_2.
> $$
>
> Now consider
> $$
> i \gg 1 = (0\, b_{t-1} b_{t-2} \cdots b_1)_2.
> $$
> Its bit-reversal is therefore
> $$
> \operatorname{rev}(i \gg 1) = (b_1 b_2 \cdots b_{t-1} 0)_2.
> $$
>
> Hence, to obtain \(\operatorname{rev}(i)\) from \(\operatorname{rev}(i \gg 1)\), we:
>
> 1. shift \(\operatorname{rev}(i \gg 1)\) right by one bit, and
> 2. place the lowest bit \(b_0\) of \(i\) at the highest position.

## 4. Number Theoretic Transform

Base on our primitive root, it's almost the same.

Replace $\omega_n^k$ by $g_n^k$ directly, and for the reciprocal of root of unity, we can use multiplicative inverses to replace complex conjugates.

> **Multiplicative Inverse** means the following:
>
> For an integer $a$ modulo $P$, if there exists an integer $b$ such that
> $$
> ab \equiv 1 \pmod P,
> $$
> then $b$ is called the **multiplicative inverse** of $a$ modulo $P$, usually denoted by
> $$
> a^{-1} \pmod P.
> $$

> **Existence Theorem.**
>
> A multiplicative inverse of $a$ modulo $P$ exists **if and only if**
> $$
> \gcd(a,P)=1.
> $$

> **Proof.**
>
> This follows from **Bézout's Identity**, which states that if
> $$
> \gcd(a,P)=1,
> $$
> then there exist integers $x,y$ such that
> $$
> ax + Py = 1.
> $$
> Taking both sides modulo $P$, we get
> $$
> ax \equiv 1 \pmod P.
> $$
> Hence $x$ is exactly the multiplicative inverse of $a$ modulo $P$.
>
> Conversely, if there exists some $b$ such that
> $$
> ab \equiv 1 \pmod P,
> $$
> then
> $$
> ab - 1 = kP
> $$
> for some integer $k$, so
> $$
> ab + P(-k) = 1.
> $$
> Therefore any common divisor of $a$ and $P$ must divide $1$, which implies
> $$
> \gcd(a,P)=1.
> $$
> So the condition is both necessary and sufficient.

> **Special Case: Prime Modulus.**
>
> If $P$ is a prime and $a \not\equiv 0 \pmod P$, then automatically
> $$
> \gcd(a,P)=1,
> $$
> so the inverse always exists.
>
> Moreover, by **Fermat's Little Theorem**,
> $$
> a^{P-1} \equiv 1 \pmod P.
> $$
> Multiplying both sides by $a^{-1}$, or equivalently rewriting it, we obtain
> $$
> a \cdot a^{P-2} \equiv 1 \pmod P.
> $$
> Hence
> $$
> a^{-1} \equiv a^{P-2} \pmod P.
> $$

> **In NTT**, this is why division under modulo $P$ can be replaced by multiplication with an inverse:
> $$
> \frac{x}{a} \pmod P
> \quad \text{means} \quad
> x \cdot a^{-1} \pmod P.
> $$
> In particular, since inverse roots of unity are needed in the inverse transform, we use multiplicative inverses under modulo arithmetic just as FFT uses complex conjugates in the complex field.

---

Additional

---

## 5. Representative Applications Beyond Plain Polynomial Multiplication

After the basic FFT/NTT framework is established, the more interesting part is not the transform itself, but how many apparently unrelated problems can be reduced to convolution. In practice, this is exactly why FFT is considered so powerful: once a problem can be rewritten into a convolution, the original quadratic process often collapses to $O(n \log n)$.

In this section, I summarize several representative applications beyond the textbook examples of integer, matrix, and polynomial multiplication.

### 5.1 Long-Range Weighted Summation

A very typical application is to accelerate weighted summations of the form
$$
E_i = \sum_{j < i} q_j w_{i-j} - \sum_{j > i} q_j w_{j-i},
$$
where the kernel $w_t$ depends only on the distance $t$.

A concrete example is the inverse-square interaction
$$
E_i = \sum_{j=1}^{i-1}\frac{q_j}{(i-j)^2} - \sum_{j=i+1}^{n}\frac{q_j}{(i-j)^2}.
$$

At first sight, this is an $O(n^2)$ formula, since each position interacts with all others. However, if we define
$$
x_t = \frac{1}{t^2},
$$
then the first summation becomes
$$
\sum_{j=1}^{i-1} q_j x_{i-j},
$$
which is already a convolution.

The second summation is not in direct convolution form, but after reversing one sequence, it becomes another convolution as well. More precisely, define
$$
r_j = q_{n-j+1}.
$$
Then the second term can be rewritten as a convolution involving $r$ and $x$.

Therefore, the whole array $(E_i)$ can be computed by:

1. constructing the kernel sequence $(x_t)$,
2. performing two convolutions,
3. subtracting the corresponding terms after reversing indices properly.

Hence the total complexity is reduced from $O(n^2)$ to $O(n \log n)$.

The key insight here is that FFT is not restricted to multiplying “polynomials from nowhere”. It is often used to accelerate pairwise interactions whose weight depends only on relative displacement. This idea appears in physics-like summations, potential computations, signal filtering, and many offline algorithmic tasks.

### 5.2 Cyclic Alignment and Rotation Matching

Another elegant application is cyclic sequence alignment.

Suppose we have two weighted rings, and we want to rotate one of them to minimize an objective such as
$$
\sum_{i=1}^{n}(x_i - y_{i+s})^2,
$$
where $s$ is the rotation amount. Sometimes the model also allows adding a global constant shift $c$, leading to
$$
\sum_{i=1}^{n}(x_i + c - y_{i+s})^2.
$$

Expanding the square gives
$$
\sum_{i=1}^{n}x_i^2 + \sum_{i=1}^{n}y_{i+s}^2 + nc^2 + 2c\sum_{i=1}^{n}x_i - 2c\sum_{i=1}^{n}y_{i+s} - 2\sum_{i=1}^{n}x_i y_{i+s}.
$$

Most terms are independent of the rotation, so the core task becomes maximizing
$$
\sum_{i=1}^{n}x_i y_{i+s},
$$
which is exactly a cyclic cross-correlation problem.

This can be reduced to convolution by:

1. duplicating one sequence, so that all cyclic shifts become contiguous windows,
2. reversing the other sequence,
3. performing one FFT/NTT convolution.

Then the coefficient at each relevant position gives the correlation value for one rotation.

This is a beautiful example because it shows that FFT is not only about algebra. It is also a highly effective tool for pattern alignment, circular matching, shape comparison, and signal synchronization.

### 5.3 Wildcard String Matching via Polynomial Encoding

String matching with wildcards is one of the most famous “unexpected” applications of FFT.

Suppose we want to match a pattern $P$ of length $m$ against a text $T$ of length $n$, where some positions may be wildcards such as `*`, meaning “match anything”.

A direct comparison of every alignment costs $O(nm)$. The trick is to encode the characters as numbers and build a polynomial identity that evaluates to zero if and only if the alignment is valid.

Let the encoded pattern and text values be denoted by $A(i)$ and $B(j)$. Set wildcard positions to $0$. After reversing the pattern, define the mismatch polynomial
$$
M(x) = \sum_{i=0}^{m-1}\bigl(A(i)-B(x-i)\bigr)^2 A(i)B(x-i).
$$

Why does this work?

- If either side is a wildcard, then one of $A(i), B(x-i)$ is $0$, so the whole term becomes $0$ automatically.
- If both positions are non-wildcards and equal, then $(A(i)-B(x-i))^2=0$, so the term is again $0$.
- If both are non-wildcards but different, then the term is strictly positive.

Therefore,
$$
M(x)=0
\quad \Longleftrightarrow \quad
\text{the pattern matches the text at alignment }x.
$$

Now expand:
$$
\begin{aligned}
M(x)
&= \sum_{i=0}^{m-1} \left(A(i)^3B(x-i) + A(i)B(x-i)^3 - 2A(i)^2B(x-i)^2\right).
\end{aligned}
$$

So the problem reduces to three convolutions:

1. $A^3 \ast B$,
2. $A \ast B^3$,
3. $A^2 \ast B^2$.

After computing these by FFT or NTT, we combine them as
$$
M = A^3 \ast B + A \ast B^3 - 2(A^2 \ast B^2).
$$

This is one of the clearest examples of how a combinatorial condition can be converted into an algebraic identity. It is also a technically satisfying application because the reduction is exact: no approximation is involved.

### 5.4 Fuzzy Search on Small Alphabets

A related but slightly more advanced application is fuzzy matching.

Here the requirement is weaker than exact matching: a pattern position may be considered matched as long as the corresponding character appears within distance $k$ in the text. This appears, for example, in DNA-style matching problems over a very small alphabet.

Assume the alphabet is $\Sigma = \{A,C,G,T\}$. For each character $\sigma \in \Sigma$, we construct two binary arrays:

- $P_\sigma[i] = 1$ if the pattern has character $\sigma$ at position $i$,
- $T_\sigma[j] = 1$ if the text position $j$ can serve as character $\sigma$ after allowing distance-$k$ expansion.

The second array is built by marking a text position as valid for $\sigma$ if there exists some occurrence of $\sigma$ within distance $k$.

Then for each $\sigma$, after reversing the pattern array, we compute the convolution
$$
C_\sigma = P_\sigma^{\mathrm{rev}} \ast T_\sigma.
$$

At a given alignment, $C_\sigma$ counts how many positions labeled $\sigma$ in the pattern can be matched by an acceptable occurrence of $\sigma$ in the text.

Summing over all four characters,
$$
C = \sum_{\sigma \in \Sigma} C_\sigma.
$$
An alignment is valid exactly when the total count equals the pattern length $m$.

The total complexity is
$$
O(|\Sigma| \cdot n \log n),
$$
which is essentially linear up to the logarithmic factor because the alphabet is constant-sized.

This example highlights another strength of FFT: once the alphabet is small, many matching problems can be decomposed into a constant number of indicator convolutions.

### 5.5 Formal Power Series Computation

Perhaps the most beautiful extension of NTT is that it enables not only fast matching and correlation, but also fast symbolic computation on formal power series.

Instead of asking for a single convolution, we may ask for more sophisticated operations such as:

- polynomial inverse,
- polynomial square root,
- polynomial logarithm,
- polynomial exponential,
- polynomial power.

At first glance, these tasks seem much more complicated than multiplication. However, each of them can be reduced to a small number of convolutions, combined with divide-and-conquer or Newton-style iteration. Since every multiplication step is accelerated by NTT, the whole process becomes nearly linear.

This area is especially important in combinatorics, generating functions, recurrence solving, and advanced algorithm design. In many cases, it is the point where FFT stops looking like a “numerical trick” and starts looking like a deep algebraic engine.

---

## 6. Advanced Polynomial Operations via NTT

In this section, I briefly summarize several classical formal-power-series operations that can be accelerated by NTT. Throughout this section, all equalities are understood modulo $x^n$ unless otherwise stated.

### 6.1 Truncation Modulo $x^n$

Before discussing the actual algorithms, one notation is fundamental:
$$
A(x) \bmod x^n.
$$

This simply means that we keep only the coefficients of
$$
x^0, x^1, \dots, x^{n-1},
$$
and discard all higher-order terms.

In other words, if
$$
A(x)=\sum_{i\ge 0} a_i x^i,
$$
then
$$
A(x)\bmod x^n = \sum_{i=0}^{n-1} a_i x^i.
$$

This truncation is crucial because fast formal-power-series algorithms usually improve the answer only up to a certain degree, then recursively double the precision.

### 6.2 Polynomial Inverse

The inverse problem asks:

Given $F(x)$, find $G(x)$ such that
$$
F(x)G(x)\equiv 1 \pmod{x^n}.
$$

A necessary and sufficient condition is that the constant term $F(0)$ is invertible in the coefficient field. Over a prime modulus, this simply means
$$
F(0)\not\equiv 0 \pmod P.
$$

Assume we already know an approximation $H(x)$ satisfying
$$
F(x)H(x)\equiv 1 \pmod{x^m},
\quad m=\left\lceil \frac{n}{2}\right\rceil.
$$
Write
$$
F(x)H(x)=1-E(x),
$$
where
$$
E(x)\equiv 0 \pmod{x^m}.
$$
Then
$$
F(x)^{-1}=H(x)\cdot (1-E(x))^{-1}.
$$

Since $E(x)$ starts from degree at least $m$, we have
$$
E(x)^2 \equiv 0 \pmod{x^n}.
$$
Hence
$$
(1-E)^{-1}\equiv 1+E \pmod{x^n}.
$$
So
$$
F(x)^{-1}\equiv H(x)(1+E)
= H(x)\bigl(2-F(x)H(x)\bigr) \pmod{x^n}.
$$

Therefore the Newton iteration formula is
$$
G(x)=H(x)\bigl(2-F(x)H(x)\bigr)\pmod{x^n}.
$$

This doubles the valid degree in each step. Since each iteration uses only a constant number of NTT multiplications, the total complexity is
$$
O(n\log n).
$$

This is a very important building block, because many later operations reduce to polynomial inversion.

### 6.3 Polynomial Square Root

The square-root problem asks for $G(x)$ such that
$$
G(x)^2 \equiv F(x) \pmod{x^n}.
$$

Suppose we already know an approximation $H(x)$ satisfying
$$
H(x)^2 \equiv F(x) \pmod{x^m},
\quad m=\left\lceil \frac{n}{2}\right\rceil.
$$

Then the classical Newton-style update is
$$
G(x)=\frac{1}{2}\left(H(x)+\frac{F(x)}{H(x)}\right)\pmod{x^n}.
$$

Equivalently,
$$
G(x)=\frac{F(x)+H(x)^2}{2H(x)}\pmod{x^n}.
$$

So the square-root problem reduces to:

1. recursive half-precision square root,
2. polynomial inverse,
3. one or two NTT multiplications.

Again, the precision doubles each round, hence the overall complexity remains
$$
O(n\log n).
$$

The main subtlety is existence: a square root does not always exist. In formal-power-series terms, this depends on the first nonzero term and whether its coefficient admits a square root in the underlying field.

### 6.4 Polynomial Logarithm

For a formal power series
$$
F(x)=\sum_{i\ge 0} f_i x^i,
$$
the logarithm is defined only when
$$
F(0)=1.
$$

The standard identity is
$$
\ln F(x)=\int \frac{F'(x)}{F(x)}\,dx.
$$

So if we can compute:

1. the derivative $F'(x)$,
2. the inverse $F(x)^{-1}$,
3. their product,
4. the integral of the result,

then we obtain $\ln F(x)$.

More explicitly, if
$$
F(x)=\sum_{i\ge 0} f_i x^i,
$$
then
$$
F'(x)=\sum_{i\ge 1} i f_i x^{i-1}.
$$

If
$$
G(x)=\sum_{i\ge 0} g_i x^i,
$$
then a formal integral is
$$
\int G(x)\,dx
=
\sum_{i\ge 0} \frac{g_i}{i+1}x^{i+1}.
$$

Thus the algorithm for $\ln F$ is
$$
\ln F
=
\int \left(F' \cdot F^{-1}\right)\,dx.
$$

Since the dominant step is the multiplication with the inverse, the complexity is again
$$
O(n\log n).
$$

This is one of the cleanest examples of how calculus identities survive perfectly in the formal-power-series world.

### 6.5 Polynomial Exponential

The exponential problem asks:

Given $F(x)$, find $G(x)$ such that
$$
G(x)\equiv e^{F(x)} \pmod{x^n}.
$$

For this to make sense in formal power series, we need
$$
F(0)=0,
$$
since then the result will satisfy
$$
G(0)=1.
$$

A convenient Newton-style viewpoint is to solve
$$
\ln G(x)-F(x)\equiv 0 \pmod{x^n}.
$$

Suppose we already know $H(x)$ satisfying
$$
\ln H(x)-F(x)\equiv 0 \pmod{x^m},
\quad m=\left\lceil \frac{n}{2}\right\rceil.
$$

Consider the function
$$
\Phi(G)=\ln G - F.
$$
Its formal derivative with respect to $G$ is
$$
\Phi'(G)=\frac{1}{G}.
$$

Thus Newton iteration gives
$$
G
=
H - \frac{\ln H - F}{1/H}
=
H - H(\ln H - F).
$$
So we obtain the update
$$
G(x)=H(x)\bigl(1-\ln H(x)+F(x)\bigr)\pmod{x^n}.
$$

Therefore polynomial exponential reduces to:

1. recursively computing a lower-precision exponential,
2. computing a logarithm,
3. multiplying by a correction factor.

Since each stage is based on NTT-accelerated multiplication, the total complexity is still
$$
O(n\log n).
$$

This operation is extremely useful in generating-function problems, because many counting formulas naturally appear in the form
$$
G(x)=e^{F(x)}.
$$

### 6.6 Polynomial Power

Now consider
$$
G(x)\equiv F(x)^k \pmod{x^n}.
$$

A naive solution is to use repeated squaring and perform polynomial multiplication each time. This works, but the complexity is usually
$$
O(n\log^2 n).
$$

A faster method uses the identity
$$
F(x)^k = e^{k\ln F(x)}.
$$

So when
$$
F(0)=1,
$$
we may compute
$$
G(x)=\exp\bigl(k\ln F(x)\bigr)\pmod{x^n}.
$$

This immediately reduces polynomial power to polynomial logarithm and exponential, giving complexity
$$
O(n\log n).
$$

However, there are important corner cases.

#### Case 1: Non-unit constant term

If
$$
F(0)=\xi \ne 0,
$$
then write
$$
F(x)=\xi \widetilde{F}(x),
\quad \widetilde{F}(0)=1.
$$
Hence
$$
F(x)^k=\xi^k \widetilde{F}(x)^k
= \xi^k \exp\bigl(k\ln \widetilde{F}(x)\bigr).
$$

So we normalize the constant term to $1$, compute the logarithm/exponential part, and multiply the whole result by $\xi^k$.

#### Case 2: Leading zeros

If
$$
F(x)=x^s U(x),
\quad U(0)\ne 0,
$$
then
$$
F(x)^k = x^{sk} U(x)^k.
$$

So we may first shift the polynomial left by $s$, solve the power problem for $U(x)$, then shift the result right by $sk$.

This is not only an implementation trick; it is also mathematically necessary. In particular, if
$$
sk \ge n,
$$
then
$$
F(x)^k \equiv 0 \pmod{x^n}.
$$

This section shows a striking phenomenon: once inverse, logarithm, and exponential are available, many seemingly difficult polynomial operations become routine.

---

## 7. Why These Applications Matter

The examples above illustrate a general philosophy:

1. FFT is fundamentally a mechanism for accelerating convolution.
2. Convolution appears in far more places than multiplication alone.
3. Once we learn how to encode a problem algebraically, FFT/NTT often transforms a quadratic algorithm into an almost-linear one.

The applications in this report span several different domains:

- weighted interaction summation,
- cyclic alignment and correlation,
- wildcard string matching,
- fuzzy matching on small alphabets,
- symbolic computation on formal power series.

In short, the true beauty of FFT lies not only in the transform formula itself, but in the fact that it provides a universal language for turning structure into speed.






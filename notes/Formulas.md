# Formulas

## Sums
- $\sum_{i=1}^n i = \frac{n(n+1)}{2}$, $\sum i^2 = \frac{n(n+1)(2n+1)}{6}$, $\sum i^3 = \left(\frac{n(n+1)}{2}\right)^2$
- $\sum_{i=0}^{n} r^i = \frac{r^{n+1}-1}{r-1}$; $\sum_{i\ge0} i\,r^i = \frac{r}{(1-r)^2}$ for $|r|<1$
- $\sum_{i=1}^n i\cdot i! = (n+1)! - 1$; $\sum_{k=0}^{n} k\binom{n}{k} = n2^{n-1}$
- Harmonic: $H_n \approx \ln n + 0.5772$; $\sum_{i=1}^n \lfloor n/i \rfloor$ has $O(\sqrt n)$ distinct values
- Arithmetic series: $(\text{first} + \text{last}) \cdot \text{count} / 2$

## Binomials
- $\binom{n}{k} = \binom{n-1}{k-1} + \binom{n-1}{k}$, $\binom{n}{k} = \frac{n}{k}\binom{n-1}{k-1}$, $\sum_k \binom{n}{k} = 2^n$
- Hockey stick: $\sum_{i=r}^{n} \binom{i}{r} = \binom{n+1}{r+1}$
- Vandermonde: $\sum_k \binom{m}{k}\binom{n}{r-k} = \binom{m+n}{r}$; $\sum_k \binom{n}{k}^2 = \binom{2n}{n}$
- Stars and bars: $x_1+\dots+x_k=n$, $x_i\ge0$: $\binom{n+k-1}{k-1}$; $x_i \ge 1$: $\binom{n-1}{k-1}$
- Catalan $C_n = \frac{1}{n+1}\binom{2n}{n} = \binom{2n}{n} - \binom{2n}{n+1}$: 1 1 2 5 14 42 132
- Lattice paths $(0,0)\to(a,b)$: $\binom{a+b}{a}$; not crossing the diagonal (reflection): subtract $\binom{a+b}{a+1}$
- Lucas: $\binom{n}{k} \equiv \prod \binom{n_i}{k_i} \pmod p$ (base-$p$ digits)
- Derangements $D_n = (n-1)(D_{n-1}+D_{n-2})$: 1 0 1 2 9 44 265
- Stirling 2nd $S(n,k) = kS(n-1,k) + S(n-1,k-1)$; Bell = row sums: 1 1 2 5 15 52 203
- Connected from all (labelled graphs, trees, ...): $c_n = a_n - \sum_{k=1}^{n-1} \binom{n-1}{k-1} c_k a_{n-k}$ (fix the component of vertex 1)

## Bitwise
- $x + y = (x \oplus y) + 2(x \,\&\, y) = (x \mid y) + (x \,\&\, y)$
- $x \oplus y = (x \mid y) - (x \,\&\, y)$; $x \mid y = x \oplus y \oplus (x \,\&\, y)$
- `x & -x` lowest set bit; `x & (x-1)` clears it; `x` is a power of two iff `x && !(x & (x-1))`
- $0 \oplus 1 \oplus \dots \oplus n = n, 1, n+1, 0$ for $n \bmod 4 = 0,1,2,3$
- Submasks of all masks: $\sum 2^{\text{popcount}} = 3^n$
- `a ^ b` minimum over a set: sort, adjacent pairs only. Max: binary trie / XOR basis
- See also `notes/Bits.md` and `10_Misc/Bit_Tricks.cpp` (range AND / OR, popcount sums)

## Fibonacci ($F_0=0, F_1=1$)
- $F_{n+m} = F_m F_{n+1} + F_{m-1} F_n$; $F_{2n} = F_n(2F_{n+1} - F_n)$, $F_{2n+1} = F_n^2 + F_{n+1}^2$
- $\gcd(F_m, F_n) = F_{\gcd(m,n)}$; Cassini $F_{n-1}F_{n+1} - F_n^2 = (-1)^n$
- $\sum_{i=1}^n F_i = F_{n+2} - 1$, $\sum F_i^2 = F_n F_{n+1}$
- Pisano period mod $10^k$ is $15\cdot10^{k-1}$ ($k\ge3$); mod $p$ divides $p-1$ or $2(p+1)$
- Zeckendorf: every $n$ is a unique sum of non-adjacent Fibonacci numbers (greedy)

## Number theory
- Divisor count up to $10^9$: max 1344; up to $10^{18}$: max 103680
- $\sum_{d\mid n}\varphi(d) = n$; $\sum_{i\le n,\ \gcd(i,n)=1} i = n\varphi(n)/2$
- $a^b \bmod m$ with huge $b$: $a^{(b \bmod \varphi(m)) + \varphi(m)}$ when $b \ge \log_2 m$
- $\gcd(a,b) \cdot \operatorname{lcm}(a,b) = ab$; $\gcd(2^a-1, 2^b-1) = 2^{\gcd(a,b)}-1$

## Geometry
- Pick: $A = I + B/2 - 1$; $B$ on segment $= \gcd(|dx|,|dy|) + 1$ points (`09_Geometry/Pick_And_Lattice.cpp`)
- Shoelace: $2A = \left|\sum (x_i y_{i+1} - x_{i+1} y_i)\right|$
- Triangle: Heron $A=\sqrt{s(s-a)(s-b)(s-c)}$; $R = \frac{abc}{4A}$; $r = \frac{A}{s}$
- Euler for planar graphs: $V - E + F = 2$ (connected, $F$ counts the outer face); $E \le 3V - 6$
- Manhattan to Chebyshev: $(x, y) \to (x+y, x-y)$, then $|dx|+|dy| = \max(|du|,|dv|)$
- Circle through 3 points: perpendicular bisectors; area of a regular $n$-gon side $s$: $\frac{ns^2}{4\tan(\pi/n)}$
- Sphere: $V = \frac43\pi r^3$, $S = 4\pi r^2$; cap of height $h$: $V = \frac{\pi h^2(3r-h)}{3}$

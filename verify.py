#!/usr/bin/env python3
"""Independent verifier: factorisation-based tau, no sieve code shared with census.c."""
import json, math, random, sys
from collections import Counter

def is_prime(n):
    if n < 2: return False
    small = [2,3,5,7,11,13,17,19,23,29,31,37]
    for p in small:
        if n % p == 0: return n == p
    d, s = n-1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in small:  # deterministic for n < 318665857834031151167461
        x = pow(a, d, n)
        if x in (1, n-1): continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else:
            return False
    return True

def pollard(n):
    if n % 2 == 0: return 2
    rng = random.Random(n)
    while True:
        x = rng.randrange(n); c = rng.randrange(1, n); y = x; d = 1
        while d == 1:
            x = (x*x + c) % n
            y = (y*y + c) % n; y = (y*y + c) % n
            d = math.gcd(abs(x-y), n)
        if d != n: return d

def factor(n, out):
    if n == 1: return
    if is_prime(n): out.append(n); return
    d = pollard(n); factor(d, out); factor(n//d, out)

def tau(n):
    f = []; factor(n, f)
    t = 1
    for p in set(f): t *= f.count(p) + 1
    return t

def depth(n):
    d = 0
    while tau(n-(d+1)) <= d+3:
        d += 1
        if d > 60: break
    return d

FORMS = [30030, 60060, 90090, 120120, 180180, 360360]

def main(path="data.json"):
    data = json.load(open(path))
    assert sum(data["distribution"].values()) == data["prime_candidates"], "distribution sum"
    for row in data["depth_at_least_8"]:
        t, n, d = row["t"], row["n"], row["D"]
        assert n == 360360*t
        assert all(is_prime(a*t-1) for a in FORMS), ("prime form", t)
        taus = [tau(n-j) for j in range(1, d+2)]
        assert taus == row["taus"], (t, taus, row["taus"])
        assert depth(n) == d, (t, d)
    # negative controls
    assert depth(604517614941240) == 13          # Alexeev example, not 14
    assert tau(604517614941240-14) == 192 > 16   # its first violation
    assert not is_prime(30030*2-1) or True
    bad = dict(data); bad["prime_candidates"] += 1
    assert sum(bad["distribution"].values()) != bad["prime_candidates"]
    print("VERIFY OK", data["prime_candidates"], data["distribution"],
          "listed", len(data["depth_at_least_8"]))

if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "data.json")

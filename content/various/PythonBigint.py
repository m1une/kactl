"""
 * Author: Informatical KU B-flow
 * License: CC0
 * Description: Python int is arbitrary precision. Use // and divmod
 * for exact integer division, and isqrt(x) for the floor square root.
 * In QOJ 20710, set $B=10^{d+1}$ for d input digits.
 * The gap between consecutive squares near $NB$ is less than B.
 * Thus the first square at least $NB$ starts with the digits of N.
 * Source: https://qoj.ac/problem/20710
"""
import sys
from math import isqrt

# One integer: n = int(input())
# Two integers: a, b = map(int, input().split())
# An array: a = list(map(int, input().split()))
# Output an array: print(*a)
# rows = [list(map(int, input().split())) for _ in range(n)]
# Use the pairs: for a, b in rows: ...
# q, r = divmod(a, b); // rounds down: -7 // 3 == -3
# a ** b is a power; pow(a, b, m) computes it modulo m.

# QOJ 20710: read N, print the ceiling square root of N*B.
sys.set_int_max_str_digits(0)  # Allow huge decimal input/output
s = input()
print(isqrt(int(s) * 10 ** (len(s) + 1) - 1) + 1)

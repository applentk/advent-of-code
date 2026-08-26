from collections import deque
from functools import cache

words = []
a = []

is_word = True

for line in open("Day19/input.in", "r").read().split("\n"):
    if len(line) <= 1:
        is_word = False
        continue

    if is_word:
        words = line.split(", ")
    else:
        a.append(line)

n = len(a)
m = len(words)

cnt = 0

for s in a:
    n = len(s)
    dp = [0 for _ in range(n + 1)]
    dp[n] = 1

    for i in range(n-1, -1, -1):
        for j in range(i+1, n+1):
            if s[i:j] in words:
                dp[i] += dp[j]

    cnt += dp[0]

print(cnt)
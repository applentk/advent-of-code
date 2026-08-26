import heapq

f = open("Example.in", 'r')

a = []
for line in f:
    a.append(list(line[:-1]))

n = len(a)
m = len(a[0])

def is_valid(r, c):
    return 0 <= r <= n-1 and 0 <= c <= m-1

dir = {
    '>': (0, 1),
    '<': (0, -1),
    '^': (-1, 0),
    'v': (1, 0)
}

bellman = [[1e9 for _ in range(m)] for _ in range(n)]

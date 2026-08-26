from collections import deque

a = []

for line in open("Day18/input.in", "r").read().split("\n"):
    a.append(tuple(map(int, line.split(","))))

# a.sort()

n = 71
m = 71

# print(a)

grid = [['.' for _ in range(71)] for _ in range(71)]

for i in range(1024):
    c, r = a[i]
    grid[c][r] = '#'

def is_valid(r, c):
    return 0 <= r <= n-1 and 0 <= c <= m-1 and grid[r][c] != '#'

def bfs(r, c, vst):
    qu = deque()
    qu.append((r, c, 0))

    vst[r][c] = True

    dx = [1, -1, 0, 0]
    dy = [0, 0, -1, 1]

    while qu:
        r, c, cnt = qu.popleft()

        if r == n-1 and c == m-1:
            return True

        for rr, cc in zip(dx, dy):
            nr, nc = r + rr, c + cc
            if is_valid(nr, nc) and not vst[nr][nc]:
                vst[nr][nc] = True
                qu.append((nr, nc, cnt + 1))

vst = [[False for _ in range(71)] for _ in range(71)]
bfs(0, 0, vst)

for i in range(len(a)):
    c, r = a[i]
    grid[c][r] = '#'

    vst = [[False for _ in range(71)] for _ in range(71)]

    if not bfs(0, 0, vst):
        a[c][r] = '@'
        for x in grid:
            print(*x)

        print(r, c)
        break
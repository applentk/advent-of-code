import heapq

f = open("Input.in", 'r')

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

dr = [1, -1, 0, 0]
dc = [0, 0, 1, -1]

dp = [[int(1e9) for _ in range(m)] for _ in range(n)]

def dijkstra(sr, sc):
    dr = [1, -1, 0, 0]
    dc = [0, 0, 1, -1]

    qu = []
    heapq.heappush(qu, (0, sr, sc, sr, sc))
    dp[sr][sc] = 0

    while len(qu) > 0:
        cnt, r, c, pr, pc = qu.pop()
        
        if a[r][c] == '.':        
            for rr, cc in zip(dr, dc):
                nr, nc = r + rr, c + cc
                if is_valid(nr, nc) and (pr != nr or pc != nc) and cnt - 1 < dp[nc][nr]:
                    dp[nc][nr] = cnt - 1
                    heapq.heappush(qu, (dp[nc][nr], nr, nc, r, c))
                    
        elif a[r][c] != '#':
            nr, nc = tuple(map(sum, zip((r, c), dir[a[r][c]])))
            if is_valid(nr, nc) and (pr != nr or pc != nc) and cnt - 1 < dp[nc][nr]:
                dp[nc][nr] = cnt - 1
                heapq.heappush(qu, (dp[nc][nr], nr, nc, r, c))
    
dijkstra(0, 1)
print(-dp[n-1][m-2])
from queue import PriorityQueue

f = open("Day17/Example.in")

a = []
for line in f:
    b = []
    for i in range(len(line)-1):
        b.append(ord(line[i]) - ord('0'))

    a.append(b)
    
n = len(a)
m = len(a[0]) - 1

print(n, m)

def valid(r, c):
    return 0 <= r <= n-1 and 0 <= c <= m-1

def move(r, c, dir):
    if dir == '>': return r, c+1 
    if dir == '<': return r, c-1
    if dir == '^': return r-1, c
    if dir == 'v': return r+1, c
    return -1, -1

def dirs(r, c):
    if r < 0: return '^'
    if r > 0: return 'v'
    if c < 0: return '<'
    if c > 0: return '>'

dp = [[int(1e9) for _ in range(m)] for _ in range(n)]

dr = [1, -1, 0, 0]
dc = [0, 0, 1, -1]

pq = PriorityQueue()
pq.put((0, 0, 0, '>', 0))
pq.put((0, 0, 0, 'v', 0))

dp[0][0] = 0

while not pq.empty():
    print

    point, r, c, dir, step = pq.get()

    # if step == 11: break

    if step < 4:
        nr, nc = move(r, c, dir)
        if valid(nr, nc) and point + a[r][c] < dp[nr][nc]:
            dp[nr][nc] = point + a[r][c]
            pq.put((dp[nr][nc], nr, nc, dir, step + 1))
    else:    
        for fr, fc in zip(dr, dc):
            nr, nc = r + fr, c + fc
            if valid(nr, nc) and point + a[r][c] < dp[nr][nc]:
                dp[nr][nc] = point + a[r][c]
                pq.put((dp[nr][nc], nr, nc, dirs(fc, fr), step + 1 if dirs(fc, fr) == dir else 0))

for x in dp:
    for k in x:
        if k == int(1e9):
            print(-1, end=' ')
        else:
            print(k, end=' ')
    print()

# print(ans)

from collections import deque
import heapq

in_f = open("input.in", "r")
ex_f = open("example2.in", "r")

def get_input(file):
    a = []
    for line in file:
        line = line.replace("\n", "")
        line = line.replace("\r", "")

        a.append(list(line))

    return a

def part_1(a):
    n = len(a)
    m = len(a[0])

    start = -1, -1

    for i in range(n):
        for j in range(m):
            if a[i][j] == 'S': start = (i, j)

    def is_valid(r, c):
        return 1 <= r <= n-2 and 1 <= c <= m-2 and a[r][c] != '#'

    dir = {'>': (0, 1), '<': (0, -1), 'v': (1, 0), '^': (-1, 0), '-': (-5, -5)}
    dirc = {(0, 1) : '>', (0, -1) : '<', (1, 0) : 'v', (-1, 0) : '^'}

    vst = [[False for _ in range(m)] for _ in range(n)]

    def bfs(sr, sc):
        qu = []
        heapq.heappush(qu, (sr, sc, '-', 0))
        vst[sr][sc] = True

        score = [[1e9 for _ in range(m)] for _ in range(n)]

        dx = [1, -1, 0, 0]
        dy = [0, 0, -1, 1]
        
        ans = 1e9
        cnt = 0

        while len(qu) > 0:
            r, c, d, cnt = heapq.heappop(qu)

            pr, pc = dir[d]

            pr = abs(pr)
            pc = abs(pc)

            if a[r][c] == 'E':
                ans = min(ans, cnt)
            
            for rr, cc in zip(dx, dy):
                nr, nc = r + rr, c + cc
                next_cnt = cnt
                if pr != abs(rr) and pc != abs(cc):
                    next_cnt += 1000

                if is_valid(nr, nc) and next_cnt < score[nr][nc]:
                    score[nr][nc] = next_cnt
                    vst[nr][nc] = True
                    heapq.heappush(qu, (nr, nc, dirc[(rr, cc)], next_cnt + 1))

        return ans

    print(bfs(*start))
        

def part_2(a):
    n = len(a)
    m = len(a[0])

    start = -1, -1
    for i in range(n):
        for j in range(m):
            if a[i][j] == 'S':
                start = (i, j)
    
    dr = [1, -1, 0, 0]
    dc = [0, 0, 1, -1]

    def is_valid(r, c):
        return 0 <= r <= n-1 and 0 <= c <= m-1 and a[r][c] != '#'

    score = {}

    class Info:
        def __init__(self, cur, r, c, prr, pcc, parent):
            self.cur = cur
            self.r = r
            self.c = c
            self.prr = prr
            self.pcc = pcc
            self.parent = parent

        def __iter__(self):
            return iter((self.cur, self.r, self.c, self.prr, self.pcc, self.parent))

    def dfs(sr, sc):
        st = [Info(1000, sr, sc, 0, 0, None)]
        best = int(1e9)

        best_list = []

        while st:
            top = st.pop()
            cnt, r, c, prr, pcc, _ = top

            if cnt > best:
                continue

            if a[r][c] == 'E':
                if cnt < best:
                    best_list = [top]
                    best = cnt
                elif cnt == best:
                    best_list.append(top)

            for rr, cc in zip(dr, dc):
                nr, nc = r + rr, c + cc

                next_cnt = cnt + 1
                if abs(prr) != abs(rr) and abs(pcc) != abs(cc):
                    next_cnt += 1000
                
                key = (nr, nc, rr, cc)
                if is_valid(nr, nc) and next_cnt <= (score[key] if key in score else 1e9):
                    score[key] = next_cnt
                    st.append(Info(next_cnt, nr, nc, rr, cc, top))
        
        return best, best_list

    _, best_list = dfs(*start)

    path = set()
    for x in best_list:
        while x.parent is not None:
            path.add((x.r, x.c))
            x = x.parent

    print(len(path) + 1)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print("")

part_2(ex_a)
part_2(in_a)
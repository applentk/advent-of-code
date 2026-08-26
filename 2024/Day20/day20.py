from collections import Counter, deque, defaultdict

in_f = open("input.in", "r")
ex_f = open("example.in", "r")

def get_input(file):
    a = []

    for line in file.read().replace('\r', '').split('\n'):
        a.append(line)

    return a

def part_1(a):
    n = len(a)
    m = len(a[0])

    dr = [1, -1, 0, 0]
    dc = [0, 0, 1, -1]
    
    def is_valid(r, c):
        return 0 <= r <= n-1 and 0 <= c <= m-1
    
    vst = [[False for _ in range(m)] for _ in range(n)]
    score = [[1e9 for _ in range(m)] for _ in range(n)]
    
    def floodfill(r, c):
        st = [(r, c, 0)]
        vst[r][c] = True
    
        while st:
            r, c, cnt = st.pop()

            score[r][c] = cnt
    
            for rr, cc in zip(dr, dc):
                nr, nc = r + rr, c + cc

                if is_valid(nr, nc) and not vst[nr][nc] and a[nr][nc] != '#':
                    vst[nr][nc] = True
                    st.append((nr, nc, cnt + 1))

    start = (-1, -1)

    for i in range(n):
        for j in range(m):
            if a[i][j] == 'S':
                start = (i, j)

    floodfill(*start)

    mp = Counter()

    for r in range(1, n-1):
        for c in range(1, m-1):
            if a[r][c] == '#' and a[r][c-1] in ['.', 'E', 'S'] and a[r][c+1] in ['.', 'E', 'S']:
                mp[abs(score[r][c+1] - score[r][c-1]) - 2] += 1

    for c in range(1, m-1):
        for r in range(1, n-1):
            if a[r][c] == '#' and a[r+1][c]  in ['.', 'E', 'S'] and a[r-1][c]  in ['.', 'E', 'S']:
                mp[abs(score[r+1][c] - score[r-1][c]) - 2] += 1


    b = []
    ans = 0
    for x in mp:
        b.append(x)

    for x in b:
        if x >= 100:
            ans += mp[x]

    print(ans)

def part_2(a):
    n = len(a)
    m = len(a[0])

    dr = [1, -1, 0, 0]
    dc = [0, 0, 1, -1]
    
    def is_valid(r, c):
        return 0 <= r <= n-1 and 0 <= c <= m-1
    
    vst = [[False for _ in range(m)] for _ in range(n)]
    score = [[1e9 for _ in range(m)] for _ in range(n)]
    
    def floodfill(r, c):
        st = [(r, c, 0)]
        vst[r][c] = True
    
        while st:
            r, c, cnt = st.pop()

            score[r][c] = cnt
    
            for rr, cc in zip(dr, dc):
                nr, nc = r + rr, c + cc

                if is_valid(nr, nc) and not vst[nr][nc] and a[nr][nc] != '#':
                    vst[nr][nc] = True
                    st.append((nr, nc, cnt + 1))

    start = (-1, -1)

    for i in range(n):
        for j in range(m):
            if a[i][j] == 'S':
                start = (i, j)

    floodfill(*start)
    mp = Counter()

    def manhattan(x1, y1, x2, y2):
        return abs(x1 - x2) + abs(y1 - y2)

    mini_mp = defaultdict()
    done = set()

    dir = [(1, 1), (-1, -1), (1, -1), (-1, 1)]

    for i in range(n):
        for j in range(m):
            if a[i][j] not in ['.', 'S' ,'E']:
                continue
            
            for rr, cc in dir:
                for ii in range(21):
                    for jj in range(21):
                        if ii == 0 and jj == 0:
                            continue

                        ni, nj = i + ii * rr, j + jj * cc

                        if not is_valid(ni, nj) or a[ni][nj] == '#':
                            continue

                        if score[i][j] > score[ni][nj]:
                            continue
                        
                        x = (i, j)
                        y = (ni, nj)

                        if x > y:
                            x, y = y, x
                            
                        key = (x, y)
                        if key in done:
                            continue
                            
                        done.add(key)
                        dist = manhattan(i, j, ni, nj)

                        if dist <= 20:
                            x = abs(score[i][j] - score[ni][nj]) - dist
                            mp[x] += 1
            
    ans = 0

    for x in mp.keys():
        if x >= 100:
            ans += mp[x]

    print(ans)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
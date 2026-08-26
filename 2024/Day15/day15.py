import os
import time

in_f = open("Day15/input.in", "r")
ex_f = open("Day15/example2.in", "r")

def get_input(file):
    a = []
    b = []
    for line in file:
        if len(line) <= 1:
            a.append(b)
            b = []
            continue

        b.append(line[:-1])

    a.append(b)

    return a

def part_1(a):
    dir = {'>': (0, 1), '<': (0, -1), 'v': (1, 0), '^': (-1, 0)}
    
    b = list(''.join(a[1]))
    a = a[0].copy()

    for i in range(len(a)):
        a[i] = list(a[i])

    n = len(a)
    m = len(a[0])

    r, c = -1, -1
    for i in range(len(a)):
        for j in range(len(a[0])):
            if a[i][j] == '@':
                r, c = i, j

    def isvalid(r, c):
        return 1 <= r <= n-2 and 1 <= c <= m-2 and a[r][c] != '#'
    
    for ch in b:
        rr, cc = dir[ch]
        nr, nc = r + rr, c + cc

        if isvalid(nr, nc):
            sr, sc = nr, nc
            
            while isvalid(sr, sc) and a[sr][sc] == 'O':
                sr, sc = sr + rr, sc + cc

            if a[sr][sc] == '#':
                continue

            while sr != r or sc != c:
                a[sr][sc], a[sr-rr][sc-cc] = a[sr-rr][sc-cc], a[sr][sc]
                sr, sc = sr - rr, sc - cc
                
            r, c = nr, nc

    ans = 0
    for i in range(n):
        for j in range(m):
            if a[i][j] == 'O':
                ans += 100 * i + j
    
    print(ans)
        

def part_2(a):
    dir = {'>': (0, 1), '<': (0, -1), 'v': (1, 0), '^': (-1, 0)}
    
    b = list(''.join(a[1]))
    a = a[0].copy()

    for i in range(len(a)):
        a[i] = list(a[i])

        for j in range(len(a[i])):
            if a[i][j] == '#': a[i][j] = '##'
            elif a[i][j] == 'O': a[i][j] = "[]"
            elif a[i][j] == '.': a[i][j] = '..'
            elif a[i][j] == '@': a[i][j] = "@."
        
        a[i] = list(''.join(a[i]))

    n = len(a)
    m = len(a[0])

    r, c = -1, -1
    for i in range(len(a)):
        for j in range(len(a[0])):
            if a[i][j] == '@':
                r, c = i, j

    def isvalid(r, c):
        return 1 <= r <= n-2 and 1 <= c <= m-2 and a[r][c] != '#'
    
    def dfs(sr, sc, dir):
        st = []
        vst = [[False for _ in range(m)] for _ in range(n)]
        
        st.append((sr, sc))
        vst[sr][sc] = True

        if a[sr][sc] == '[':
            vst[sr][sc + 1] = True
            st.append((sr, sc + 1))
            
        if a[sr][sc] == ']':
            vst[sr][sc - 1] = True
            st.append((sr, sc - 1))

        points = []

        while len(st) != 0:
            r, c = st.pop()

            points.append((r, c))

            nr = r + dir
            nc = c

            if isvalid(nr, nc) and not vst[nr][nc]:
                vst[nr][nc] = True
                st.append((nr, nc))

                if a[nr][nc] == '[':
                    vst[nr][nc + 1] = True
                    st.append((nr, nc + 1))

                if a[nr][nc] == ']':
                    vst[nr][nc - 1] = True
                    st.append((nr, nc - 1))

        return points

    for ch in b:
        rr, cc = dir[ch]
        nr, nc = r + rr, c + cc

        if isvalid(nr, nc):
            if abs(rr) == 1 and (a[nr][nc] == '[' or a[nr][nc] == ']'):
                points = dfs(nr, nc, rr)
                next = [(r + rr, c, a[r][c]) for r, c in points]

                can_push = True

                for xr, xc, chr in next:
                    if not isvalid(xr, xc) or a[xr][xc] == '#':
                        can_push = False

                if not can_push:
                    continue

                for xr, xc in points:
                    a[xr][xc] = '.'

                for xr, xc, chr in next:
                    a[xr][xc] = chr

                a[r][c], a[nr][nc] = a[nr][nc], a[r][c]

            else:
                sr, sc = nr, nc

                while isvalid(sr, sc) and (a[sr][sc] == '[' or a[sr][sc] == ']'):
                    sr, sc = sr + rr, sc + cc

                if a[sr][sc] == '#':
                    continue

                while sr != r or sc != c:
                    a[sr][sc] = a[sr-rr][sc-cc]
                    sr, sc = sr - rr, sc - cc
                
                a[r][c] = '.'
                a[nr][nc] = '@'

            r, c = nr, nc
        
        # for x in a:
        #     print(''.join(x))
    
    ans = 0
    for i in range(n):
        for j in range(m):
            if a[i][j] == '[':
                ans += 100 * i + j
    
    print(ans)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
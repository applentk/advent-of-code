in_f = open("Day12/day12.in", "r")
ex_f = open("Day12/day12.ex", "r")

def get_input(file):
    a = []
    for line in file:
        a.append(list(line[:-1]))
    return a    

def part_1(a):
    n = len(a)
    m = len(a[0])

    def is_valid(r, c):
        return 0 <= r <= n-1 and 0 <= c <= m-1

    vst = [[False for _ in range(m)] for _ in range(n)]

    def dfs(r, c):
        dx = [1, -1, 0, 0]
        dy = [0, 0, 1, -1]

        b = a[r][c]

        st = []
        st.append((r, c))
        vst[r][c] = True

        cnt = 0
        bordor = 0

        while len(st) > 0:
            r, c = st.pop()

            cnt += 1

            for rr, cc, in zip(dx, dy):
                nr, nc = r + rr, c + cc

                if not is_valid(nc, nr) or (is_valid(nc, nr) and b != a[nr][nc]):
                    bordor += 1

                if is_valid(nr, nc) and not vst[nr][nc] and b == a[nr][nc]:
                    vst[nr][nc] = True
                    st.append((nr, nc))

        return cnt, bordor

    ans = 0
    for i in range(n):
        for j in range(m):    
            if not vst[i][j]:
                cnt, bordor = dfs(i, j)
                ans += cnt * bordor
    print(ans)

def part_2(a):
    n = len(a)
    m = len(a[0])

    def is_valid(r, c):
        return 0 <= r <= n-1 and 0 <= c <= m-1

    vst = [[False for _ in range(m)] for _ in range(n)]
    group = [[-1 for _ in range(m)] for _ in range(n)]

    def dfs(r, c, g):
        dx = [1, -1, 0, 0]
        dy = [0, 0, 1, -1]

        b = a[r][c]

        st = []
        st.append((r, c))
        vst[r][c] = True

        cnt = 0

        while len(st) > 0:
            r, c = st.pop()

            group[r][c] = g
            cnt += 1

            for rr, cc, in zip(dx, dy):
                nr, nc = r + rr, c + cc
                if is_valid(nr, nc) and not vst[nr][nc] and b == a[nr][nc]:
                    vst[nr][nc] = True
                    st.append((nr, nc))


        return cnt

    group_cnt = {}
    cur_group = 0
    for i in range(n):
        for j in range(m):
            if not vst[i][j]:
                cnt = dfs(i, j, cur_group)
                group_cnt[cur_group] = cnt
                cur_group += 1

    group_side = {}
    
    for i in range(n):
        j = 0
        while j < m:
            if i == 0 or i == n-1 or group[i-1][j] != group[i][j] or group[i+1][j] != group[i][j]:
                gn = group[i][j]

                top_plused = False
                bot_plused = False

                while j < m and group[i][j] == gn:
                    if not top_plused and (i == 0 or (i != 0 and group[i][j] != group[i-1][j])):
                        top_plused = True
                        group_side[gn] = group_side.get(gn, 0) + 1

                    if not bot_plused and (i == n-1 or (i != n-1 and group[i][j] != group[i+1][j])):
                        bot_plused = True
                        group_side[gn] = group_side.get(gn, 0) + 1

                    if i != 0 and group[i][j] == group[i-1][j]:
                        top_plused = False

                    if i != n-1 and group[i][j] == group[i+1][j]:
                        bot_plused = False

                    j += 1
                    
            else:         
                j += 1

    for j in range(m):
        i = 0
        while i < n:
            if j == 0 or j == m-1 or group[i][j-1] != group[i][j] or group[i][j+1] != group[i][j]:
                gn = group[i][j]

                left_plused = False
                right_plused = False

                while i < n and group[i][j] == gn:
                    if not left_plused and (j == 0 or (j != 0 and group[i][j] != group[i][j-1])):
                        left_plused = True
                        group_side[gn] = group_side.get(gn, 0) + 1
                    
                    if not right_plused and (j == m-1 or (j != m-1 and group[i][j] != group[i][j+1])):
                        right_plused = True
                        group_side[gn] = group_side.get(gn, 0) + 1

                    if j != 0 and group[i][j] == group[i][j-1]:
                        left_plused = False

                    if j != m-1 and group[i][j] == group[i][j+1]:
                        right_plused = False

                    i += 1
                
            else:     
                i += 1
            
    ans = 0
    for x in group_cnt:
        ans += group_cnt[x] * group_side[x]

    print(ans)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
in_f = open("Day10/day10.in", "r")
ex_f = open("Day10/day10.ex", "r")

def get_input(file):
    a = []
    for line in file:
        a.append(list(map(int, line[:-1])))
    return a

def part_1(a):
    n = len(a)
    m = len(a[0])

    def is_valid(r, c):
        return 0 <= r <= n-1 and 0 <= c <= m-1

    def dfs(sr, sc):
        st = []
        st.append((sr, sc, -1))

        points = set()
        while len(st) > 0:
            r, c, step = st.pop()

            if a[r][c] == 9:
                points.add((r, c))
                continue

            for dr in [0, 1, -1]:
                for dc in [0, 1, -1]:
                    nx, ny = dr + r, dc + c

                    if abs(dr) == abs(dc): continue
                    if not is_valid(nx, ny): continue
                    if a[r][c] + 1 != a[nx][ny]: continue

                    st.append((nx, ny, step + 1))

        return len(points)

    cnt = 0
    for i in range(n):
        for j in range(m):
            if a[i][j] == 0:
                cnt += dfs(i, j)

    print(cnt)

def part_2(a):
    n = len(a)
    m = len(a[0])

    def is_valid(r, c):
        return 0 <= r <= n-1 and 0 <= c <= m-1

    def dfs(sr, sc):
        st = []
        st.append((sr, sc, -1))

        cnt = 0
        while len(st) > 0:
            r, c, step = st.pop()

            if a[r][c] == 9:
                cnt += 1
                continue

            for dr in [0, 1, -1]:
                for dc in [0, 1, -1]:
                    nx, ny = dr + r, dc + c

                    if abs(dr) == abs(dc): continue
                    if not is_valid(nx, ny): continue
                    if a[r][c] + 1 != a[nx][ny]: continue

                    st.append((nx, ny, step + 1))

        return cnt

    cnt = 0
    for i in range(n):
        for j in range(m):
            if a[i][j] == 0:
                cnt += dfs(i, j)

    print(cnt)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
from itertools import product 

in_f = open("Day8/day8.in", "r")
ex_f = open("Day8/day8.ex", "r")


def get_input(file):
    a = []
    for line in file:
        a.append(list(line[:-1]))

    return a


def part_1(a):
    n = len(a)
    m = len(a[0])

    def is_valid(x, y):
        return 0 <= x <= n-1 and 0 <= y <= m-1

    node = []
    for i in range(n):
        for j in range(m):
            if a[i][j] != '.':
                node.append((i, j))
            
    node.sort()

    def create_anti_nodes(x1, y1, x2, y2):
        dx = x1 - x2
        dy = y1 - y2

        pos = []

        x3 = x1 + dx
        y3 = y1 + dy
        x4 = x2 - dx
        y4 = y2 - dy

        if is_valid(x3, y3):
            pos.append((x3, y3))

        if is_valid(x4, y4):
            pos.append((x4, y4))

        return pos

    st = set()

    for i in range(len(node)):
        for j in range(i+1, len(node)):
            x1, y1 = node[i]
            x2, y2 = node[j]

            if a[x1][y1] != a[x2][y2]: continue

            nodes = create_anti_nodes(*node[i], *node[j])
            for x in nodes:
                st.add(x)

    print(len(st))


def part_2(a):
    n = len(a)
    m = len(a[0])

    def is_valid(x, y):
        return 0 <= x <= n-1 and 0 <= y <= m-1

    node = []
    for i in range(n):
        for j in range(m):
            if a[i][j] != '.':
                node.append((i, j))
            
    def create_anti_nodes(x1, y1, x2, y2):
        dx = x1 - x2
        dy = y1 - y2

        pos = []

        x3 = x1 + dx
        y3 = y1 + dy
        x4 = x2 - dx
        y4 = y2 - dy

        while is_valid(x3, y3):
            pos.append((x3, y3))
            x3 += dx
            y3 += dy

        while is_valid(x4, y4):
            pos.append((x4, y4))
            x4 -= dx
            y4 -= dy

        return pos

    st = set()
    for x in node:
        st.add(x)

    for i in range(len(node)):
        for j in range(i+1, len(node)):
            x1, y1 = node[i]
            x2, y2 = node[j]

            if a[x1][y1] != a[x2][y2]: continue

            nodes = create_anti_nodes(*node[i], *node[j])
            for x in nodes:
                st.add(x)

    print(len(st))
            

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
in_f = open("Day4/day4.in")
ex_f = open("Day4/day4.ex")

def get_input(file):
    a = []
    for line in file:
        a.append(line)
    return a

def part_1(a):
    n = len(a)
    m = len(a[0])-1

    def find(x, y):
        cnt = 0
        for dx in [0, 1, -1]:
            for dy in [0, 1, -1]:
                word = ""
                for i in range(4):
                    px = x + (0 if dx == 0 else i if dx > 0 else -i)
                    py = y + (0 if dy == 0 else i if dy > 0 else -i) 

                    if 0 <= px <= n-1 and 0 <= py <= m-1:
                        word += a[px][py]

                if word == "XMAS":
                    cnt += 1
        
        return cnt

    cnt = 0
    for i in range(n):
        for j in range(m):
            if a[i][j] == 'X':
                cnt += find(i, j)
    
    print(cnt)


def part_2(a):
    n = len(a)
    m = len(a[0])-1

    def find(x, y):
        s = ""
        t = ""

        for dx in [0, 1, -1]:
            for dy in [0, 1, -1]:
                if dx == 0 or dy == 0:
                    continue

                if (dx == dy):
                    s += a[x+dx][y+dy]
                else:
                    t += a[x+dx][y+dy]
        
        s = "".join(sorted(s))
        t = "".join(sorted(t))

        return (s == "MS" and t == "MS")
    
    cnt = 0
    for i in range(1, n-1):
        for j in range(1, m-1):
            if a[i][j] == 'A' and find(i, j):
                cnt += 1

    print(cnt)


ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

part_2(ex_a)
part_2(in_a)
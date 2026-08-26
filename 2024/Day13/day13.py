import math


in_f = open("Day13/input.in", "r")
ex_f = open("Day13/example.in", "r")

def get_input(file):
    a = []
    b = []
    k = 0
    for line in file:
        line = line.replace("\n", "")
        if len(line) == 0:
            a.append(b)
            b = []
            k = 0
        else:
            if k < 2:
                _, _, x, y = line.split()
                b.append((int(x[2:]), int(y[2:])))
            else:
                _, x, y = line.split()
                b.append((int(x[2:]), int(y[2:])))
            k += 1

    a.append(b)

    return a

def part_1(a):
    def f(a, b, y, c):
        return (c - b * y) // a

    ans = 0

    for k in a:
        a1, a2 = k[0]
        b1, b2 = k[1]
        dx, dy = k[2]

        cost = int(1e9)

        for y in range(101):
            x = f(a1, b1, y, dx)

            if x < 0: continue

            a = a1 * x + b1 * y
            b = a2 * x + b2 * y

            if a == dx and b == dy:
                cost = min(cost, x*3 + y)

        if cost != 1e9:
            ans += cost

    print(ans)


def part_2(a):
    def gaussian_elimination(A, b):
        n = len(A)

        for i in range(n):
            A[i].append(b[i])

        for i in range(n):
            max_row = max(range(i, n), key=lambda r: abs(A[r][i]))
            if i != max_row:
                A[i], A[max_row] = A[max_row], A[i]

            for j in range(i + 1, n):
                factor = A[j][i] / A[i][i]
                for k in range(i, n + 1):
                    A[j][k] -= factor * A[i][k]

        x = [0] * n
        for i in range(n - 1, -1, -1):
            x[i] = A[i][n] / A[i][i]
            for j in range(i - 1, -1, -1):
                A[j][n] -= A[j][i] * x[i]

        return x

    ans = 0

    for k in a:
        a1, a2 = k[0]
        b1, b2 = k[1]
        dx, dy = k[2]

        dx += 10000000000000
        dy += 10000000000000

        A = [[a1, b1], [a2, b2]]
        b = [dx, dy]

        x = gaussian_elimination(A, b)
        x[0] = round(x[0])
        x[1] = round(x[1])

        if x[0] * a1 + x[1] * b1 == dx and x[0] * a2 + x[1] * b2 == dy:
            ans += x[0] * 3 + x[1]

    print(ans)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
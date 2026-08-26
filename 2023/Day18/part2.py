f = open("Input.in", "r")
# f = open("Example.in", "r")

a = []
for line in f:
    a.append(line.split()[2][2:-1])


dir = [(0, 1), (1, 0), (0, -1), (-1, 0)]

b = 0
point = [(0, 0)]

for x in a:
    value = int(x[0:-1], 16)

    b += value
    dr, dc = dir[int(x[-1])]
    
    r, c = point[-1]
    cur = (r + dr * value, c + dc * value)
    point.append(cur)

point.pop()

ans = abs(sum(point[i][0] * (point[i-1][1] - point[(i + 1) % len(point)][1]) for i in range(len(point)))) // 2
print(b + (ans - b // 2) + 1)
# f = open("Input.in", "r")
f = open("Example.in", "r")

a = []
for line in f:
    c, t, _ = line.split(" ")
    a.append((c, t))

def dir(c):
    if c == "R": return (0, 1)
    if c == "D": return (1, 0)
    if c == "L": return (0, -1)
    if c == "U": return (-1, 0)

b = 0
point = [(0, 0)]

for ch, x in a:
    x = int(x) + 1
    b += x
    dr, dc = dir(ch)
    
    r, c = point[-1]
    cur = (r + dr * x, c + dc * x)
    point.append(cur)

point.pop()

print(point)

ans = abs(sum(point[i][0] * (point[i-1][1] - point[(i + 1) % len(point)][1]) for i in range(len(point)))) // 2

print(ans)
c = ans - b // 2 + 1
print(b + c)
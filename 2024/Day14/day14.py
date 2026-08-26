import numpy as np
from PIL import Image

in_f = open("Day14/input.in", "r")
ex_f = open("Day14/example.in", "r")

def get_input(file):
    a = []
    for line in file:
        line = line.replace("\n", "")
        l, r = line.split(" ")
        l = tuple(map(int, l[2:].split(",")))
        r = tuple(map(int, r[2:].split(",")))

        a.append([l, r])
    return a

def part_1(a):
    w = 101
    h = 103

    res = []

    for x in a:
        p, v = x
        x, y, = p
        vx, vy = v

        for _ in range(100):
            x = (x + vx) % w
            y = (y + vy) % h
        
        res.append((x - w // 2, y - h // 2))

    tl, tr, bl, br = 0, 0, 0, 0

    for x, y in res:
        if x < 0:
            if y < 0:
                tl += 1
            elif y > 0:
                bl += 1
        elif x > 0:
            if y < 0:
                tr += 1
            elif y > 0:
                br += 1
    
    print(tl * tr * bl * br)

def part_2(a):
    w = 101
    h = 103

    for time in range(10000):
        res = [[0 for _ in range(w)] for _ in range(h)]
        for i in range(len(a)):
            p, v = a[i]
            x, y, = p
            vx, vy = v

            res[y][x] = 255

            x = (x + vx) % w
            y = (y + vy) % h
            
            a[i] = [(x, y), v]

        aa = np.array(res, dtype=np.uint8)
        im = Image.fromarray(aa)
        im.save(f"Day14/img/img{time}.png")
        im.close()

    #8006

def part_2_2(a):
    w = 101
    h = 103

    for time in range(10000):
        st = set()
        for i in range(len(a)):
            p, v = a[i]
            x, y, = p
            vx, vy = v

            nx = (x + vx * time) % w
            ny = (y + vy * time) % h

            st.add((nx, ny))

        if len(st) == len(a):
            print(time)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

# part_2_2(ex_a)
part_2_2(in_a)
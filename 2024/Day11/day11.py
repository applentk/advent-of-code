from functools import cache

in_f = open("Day11/day11.in", "r")
ex_f = open("Day11/day11.ex", "r")

def get_input(file):
    for line in file:
        return list(map(int, line.split()))

def split_mid(x):
    s = str(x)
    n = len(s) // 2
    l, r = int(s[:n]), int(s[n:])

    return l, r

def part_1(a):
    for _ in range(25):
        b = []
        for i in range(len(a)):
            if a[i] == 0:
                b.append(1)
            elif len(str(a[i])) % 2 == 0:
                l, r = split_mid(a[i])
                b.append(l)
                b.append(r)
            else:
                b.append(a[i] * 2024)
        
        a = b

    print(len(a))


def part_2(a):
    @cache
    def count(stone, step):
        if step == 0:
            return 1
        
        if stone == 0:
            return count(1, step - 1)
        
        if len(str(stone)) % 2 == 0:
            l, r = split_mid(stone)
            return count(l, step - 1) + count(r, step - 1)
        
        return count(stone * 2024, step - 1)

    print(sum(count(x, 75) for x in a))

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
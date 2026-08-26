# f = open("day2.ex.in", "r")
f = open("day2.in", "r")

a = []
for line in f:
    a.append(list(map(int, line.split())))

def is_safe(a):
    is_inc = all(a[i] < a[i+1] for i in range(len(a)-1))
    is_dec = all(a[i] > a[i+1] for i in range(len(a)-1))

    valid_range = all(1 <= abs(a[i] - a[i+1]) <= 3 for i in range(len(a)-1))

    return (is_inc or is_dec) and valid_range

def part_1():
    cnt = sum(1 for b in a if is_safe(b))
    print(cnt)

def part_2(): 
    cnt = 0

    for b in a:
        if (is_safe(b)):
            cnt += 1
            continue

        for i in range(len(b)):
            if is_safe(b[:i] + b[i+1:]):
                cnt += 1
                break
        
    print(cnt)

part_1()
part_2()
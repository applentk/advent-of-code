# f = open("day1.ex.in", "r")
f = open("day1.in", "r")

a = []
b = []

for line in f:
    l, r = map(int, line.split())
    a.append(l)
    b.append(r)

def part_1():
    a.sort()
    b.sort()
    
    print(sum(abs(a[i] - b[i]) for i in range(len(a))))

def part_2(): 
    freq = [0 for _ in range(max(max(a), max(b)) + 1)]
    for x in b:
        freq[x] += 1

    print(sum(x * freq[x] for x in a))

part_1()
part_2()

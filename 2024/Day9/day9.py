from itertools import product 

in_f = open("Day9/day9.in", "r")
ex_f = open("Day9/day9.ex", "r")


def get_input(file):
    a = []
    for line in file:
        return line
    
    return a

def part_1(a):
    res = []

    for i in range(len(a)):
        if a[i] == 0: continue

        if i % 2 == 0:
            for j in range(int(a[i])):
                res.append(i // 2)
        else:
            for j in range(int(a[i])):
                res.append(-1)

    i = 0
    j = len(res) - 1
    res = list(res)

    while i < j:
        while i < j and res[i] != -1: i += 1
        while i < j and res[j] == -1: j -= 1

        res[i], res[j] = res[j], res[i]
        i += 1
        j -= 1

    sum = 0
    for i in range(len(res)):
        if res[i] != -1:
            sum += int(res[i]) * i
    
    print(sum)    


def part_2(a):
    a = list(map(int, a))
    b = []

    for i in range(len(a)):
        if a[i] == 0: continue

        if i % 2 == 0:
            for _ in range(a[i]):
                b.append(i // 2)
        else:
            for _ in range(a[i]):
                b.append(-1)

    n = len(b)

    # '.' from [i, end]
    def search_empty(i):
        end = i+1
        while end < n and b[end] == -1:
            end += 1

        while i >= 0 and b[i] == -1:
            i -= 1
        
        return i + 1, end - 1
    
    def search_have(i):
        id = b[i]
        start = i

        while start >= 0 and b[start] == id:
            start -= 1
        
        while i < n and b[i] == id:
            i += 1

        return start + 1, i - 1
    
    # i for number
    # j for hole 

    for i in range(n-1, 0, -1):
        if b[i] == -1: continue

        ln, rn = search_have(i)
        n_len = rn - ln + 1

        for j in range(i):
            if b[j] != -1: continue

            lh, rh = search_empty(j)
            h_len = rh - lh + 1

            if ln > rn: break
            if lh > ln: break

            if n_len <= h_len:
                for k in range(n_len):
                    b[lh + k], b[ln + k] = b[ln + k], b[lh + k]
                
                h_len -= n_len
                ln += n_len

            if h_len == 0:
                break

    sum = 0  
    for i in range(len(b)):
        if b[i] != -1:
            sum += i * int(b[i])
    
    print(sum)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
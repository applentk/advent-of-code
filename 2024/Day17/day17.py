f1 = open("Day17/example.in", "r")
f11 = open("Day17/example2.in", "r")
f2 = open("Day17/input.in", "r")

line = f2.read().split('\n')

ar = list(map(int, line[3].split(',')))

A = 117440

def find(aa):
    A = aa
    B = 0
    C = 0

    def conv(combo):
        if 0 <= combo <= 3:
            return combo
        if combo == 4:
            return A
        if combo == 5:
            return B
        if combo == 6:
            return C
        
        return None

    out = ""

    i = 0
    while i < (len(ar) - 1):
        opc = ar[i]
        opr = ar[i+1]

        copr = conv(opr)
        
        if opc == 0:
            A = A // (2 ** copr)
        if opc == 1:
            B = B ^ opr
        if opc == 2:
            B = copr % 8
        if opc == 3:
            if A != 0:
                i = opr
                continue
        if opc == 4:
            B = B ^ C
        if opc == 5:
            out += str(int(copr % 8))
        if opc == 6:
            B = A // (2 ** copr)
        if opc == 7:
            C = A // (2 ** copr)

        i += 2
    
    return out

target = line[3].split(',')
nt = len(target)

# 1 2 3
# 1 -> every 1
# 2 -> every 8
# 3 -> every 64

# each position has at most 8 number
# 1 2 ... n
# n -> every 8 ** (n-1)

cur = 0
for i in range(1, len(target) + 1):
    j = 0
    while j < 8 and find(cur)[-i] != target[-i]:
        cur += 8 ** (nt - i)
        j += 1

    print(cur, find(cur))
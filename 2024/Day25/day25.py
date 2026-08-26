from collections import Counter, defaultdict, deque
from heapq import heappop, heappush
from itertools import permutations
from itertools import chain, combinations

import networkx as nx
import matplotlib.pyplot as plt

in_f = open("Day25/input.in", "r")
ex_f = open("Day25/example.in", "r")

def get_input(file):
    a = []
    b = []

    for line in file.read().replace('\r', '').split('\n'):
        if len(line) <= 1:
            a.append(b)
            b = []
            continue

        b.append(line)

    a.append(b)

    return a

def part_1(a):
    def is_fit(x, y):
        for i in range(len(x)):
            for j in range(len(x[i])):
                if x[i][j] == y[i][j] and (x[i][j] == '#' or y[i][j] == '#'):
                    return False

        return True 

    cnt = 0
    for i in range(len(a)):
        for j in range(i+1, len(a)):
            if is_fit(a[i], a[j]):
                cnt += 1

    print(cnt)
    
def part_2(_):
    print("Merry Chrismas !")

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
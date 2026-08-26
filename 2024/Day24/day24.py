from collections import Counter, defaultdict, deque
from heapq import heappop, heappush
from itertools import permutations
from itertools import chain, combinations

import networkx as nx
import matplotlib.pyplot as plt

in_f = open("Day24/input.in", "r")
ex_f = open("Day24/example2.in", "r")

def get_input(file):
    a = []
    b = []

    for line in file.read().split("\n"):
        if len(line) <= 1:
            a.append(b)
            b = []
            continue

        b.append(line.split())

    a.append(b)

    return a

def part_1(a):
    bit = defaultdict()

    for x, y in a[0]:
        bit[x[:-1]] = int(y)

    b = a[1]

    def execo(s, l, r):
        if s == 'AND':
            return l & r
        if s == 'OR':
            return l | r
        if s == 'XOR':
            return l ^ r

    while b:
        d = []
        for xx, oo, yy, _, dest in b:
            if xx not in bit or yy not in bit:
                d.append((xx, oo, yy, _, dest))
            else:
                bit[dest] = execo(oo, bit[xx], bit[yy])
        b = d

    c = [x for x in bit if x[0] == 'z']
    c.sort(reverse=True)

    bin = int(''.join([str(bit[x]) for x in c]), 2)
    print(bin)

def show_graph(edges, related_nodes):
    G = nx.DiGraph(edges)

    subgraph_nodes = set()
    for node in related_nodes:
        subgraph_nodes.update(nx.ancestors(G, node))
        subgraph_nodes.update(nx.descendants(G, node)) 
        subgraph_nodes.add(node)

    subgraph = G

    topo_sort = list(nx.topological_sort(subgraph))
    layers = {}
    for node in topo_sort:
        if subgraph.in_degree(node) == 0:
            layers[node] = 0
        else:
            layers[node] = max(layers[neighbor] for neighbor in subgraph.predecessors(node)) + 1

    layer_groups = {}
    for node, layer in layers.items():
        if layer not in layer_groups:
            layer_groups[layer] = []
        layer_groups[layer].append(node)

    pos = {}
    for layer, nodes in layer_groups.items():
        y_spacing = 1.5
        x_spacing = 2
        for i, node in enumerate(nodes):
            pos[node] = (layer * x_spacing, i * y_spacing - (len(nodes) - 1) * y_spacing / 2)

    node_colors = ["red" if str(node).startswith("z") and str(node) in related_nodes else "skyblue" for node in subgraph.nodes]

    plt.figure(figsize=(10, 6))
    nx.draw(subgraph, pos, with_labels=True, node_color=node_colors, edge_color="gray",
            node_size=2000, font_size=10, arrowsize=20)

    for layer, nodes in layer_groups.items():
        plt.text(layer * 2 - 0.5, max(pos[node][1] for node in nodes) + 1,
                 f"Layer {layer + 1}", fontsize=12, color="darkred", ha='center')

    plt.title(f"Subgraph Related to Nodes: {related_nodes}", fontsize=16)
    plt.axis('off')
    plt.show()


def part_2(a):
    bit = defaultdict()

    for x, y in a[0]:
        bit[x[:-1]] = int(y)

    b = a[1]

    def execo(s, l, r):
        if s == 'AND':
            return l & r
        if s == 'OR':
            return l | r
        if s == 'XOR':
            return l ^ r

    g = nx.DiGraph()

    key_op = {
        "AND" : 0,
        "XOR" : 1,
        "OR" : 2
    }

    b.sort(key=lambda x: (key_op[x[1]], x[4]))

    def edit_dest(xx, yy):
        xx_pos = -1
        for i in range(len(b)):
            if b[i][4] == xx:
                xx_pos = i
                break

        yy_pos = -1
        for i in range(len(b)):
            if b[i][4] == yy:
                yy_pos = i
                break

        assert(xx_pos != -1 and yy_pos != -1)
        
        tmp = b[xx_pos][4]
        b[xx_pos][4] = b[yy_pos][4]
        b[yy_pos][4] = tmp

    edit_dest("z23", "qqp")
    edit_dest("z16", "pbv")
    edit_dest("z36", "fbq")
    edit_dest("qff", "qnw")

    nodes = [
        "z23", "qqp",
        "z16", "pbv",
        "z36", "fbq",
        "qff", "qnw"
    ]

    print(','.join(sorted(nodes)))

    all_adj = defaultdict(set)
    while b:
        d = []
        for xx, oo, yy, _, dest in b:
            if xx not in bit or yy not in bit:
                d.append((xx, oo, yy, _, dest))
            else:
                g.add_edge(xx, dest)
                g.add_edge(yy, dest)

                all_adj[dest].add(xx)
                all_adj[dest].add(yy)

                bit[dest] = execo(oo, bit[xx], bit[yy])
        b = d

    for x in all_adj:
        # print(x, all_adj[x])
        assert(len(all_adj[x]) == 2)

    x_bit = [x for x in bit if x[0] == 'x']
    y_bit = [x for x in bit if x[0] == 'y']
    z_bit = [x for x in bit if x[0] == 'z']

    x_bit.sort(reverse=True)
    y_bit.sort(reverse=True)
    z_bit.sort(reverse=True)

    st_x = [str(bit[x]) for x in x_bit]
    st_y = [str(bit[y]) for y in y_bit]
    st_z = [str(bit[z]) for z in z_bit]

    # print(st_x)

    should_be = bin(int(''.join(st_x), 2) + int(''.join(st_y), 2)).replace("0b", "")

    # print(len(should_be))
    # print(sum(1 for x in st_z if x == '1'), sum(1 for x in st_z if x == '0'))
    # print(sum(1 for x in should_be if x == '1'), sum(1 for x in should_be if x == '0'))

    # print("Result:   ", ''.join(st_z))
    # print("Expected: ", should_be)

    def to_z(i):
        num = len(st_z) - i - 1
        if len(str(num)) == 1:
            num = '0' + str(num)
        return 'z' + str(num)

    pos = []
    
    for i in range(len(st_z)):
        if st_z[i] != should_be[i]:
            pos.append(to_z(i))

    # print(pos, len(pos))
    show_graph(g, pos)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

# part_2(ex_a)
part_2(in_a)


# ANS
# fbq,pbv,qff,qnw,qqp,z16,z23,z36

# WHAT THE FUCK THIS IS SHIT BRUH 
# MY BRAIN IS LITERALLY FRYING HOLY GOD
# MF PUT 45 FULL ADDER TO THIS SHIT
# LMAO AHAHAHHAHAHAHAHAHAHAHAHAHHA

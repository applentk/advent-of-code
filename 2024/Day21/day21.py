from collections import Counter, deque
from heapq import heappop, heappush
from itertools import permutations

in_f = open("Day21/input.in", "r")
ex_f = open("Day21/example.in", "r")

def get_input(file):
    a = []

    for line in file.read().split("\n"):
        a.append(line)

    return a

def part_1(a):
    dr = [0, -1, 1, 0]
    dc = [-1, 0, 0, 1]

    rdirr = {
        '>' : (0, 1) ,
        '<' : (0, -1),
        'v' : (1, 0) ,
        '^' : (-1, 0),
        ''  : (0, 0),
    }

    dirr = {
        (0, 1) : '>',
        (0, -1): '<',
        (1, 0) : 'v',
        (-1, 0): '^',
        (0, 0): '',
    }

    dir_prio = {
        '^': 3,
        '>': 2,
        'v': 1,
        '<': 0
    }
    
    numpad = [
        ['7', '8', '9'],
        ['4', '5', '6'],
        ['1', '2', '3'],
        [' ', '0', 'A']
    ]

    numpad_pos = {numpad[i][j]: (i, j) for i in range(len(numpad)) for j in range(len(numpad[i]))}

    controller = [
        [' ','^','A'],
        ['<','v','>'],
    ]

    controller_pos = {controller[i][j]: (i, j) for i in range(len(controller)) for j in range(len(controller[i]))}

    cur_num = (3, 2)
    cur_con = (0, 2)
    cur_ply = (0, 2)

    def safe_to_walk(r, c, pattern, b):
        for ch in pattern:
            if b[r][c] == ' ':
                return False

            rr, cc = rdirr[ch]
            r, c = r + rr, c + cc
        
        return b[r][c] != ' '

    # greedily press same button
    def calc(sr, sc, dsr, dsc, b):
        dir_r = (dsr - sr) // max(1, abs(sr - dsr))
        dir_c = (dsc - sc) // max(1, abs(sc - dsc))
        
        p_r = dirr[(dir_r, 0)] * abs(sr - dsr)
        p_c = dirr[(0, dir_c)] * abs(sc - dsc)

        to_press = [*p_r, *p_c]
        to_press.sort(key=lambda x: dir_prio[x])

        if not safe_to_walk(sr, sc, to_press, b):
            to_press.sort(key=lambda x: dir_prio[x], reverse=True)

        return to_press

    ans = 0

    for inc in a:
        num_path = ""

        for ch in inc:
            cr, cc = cur_num
            dsr, dsc = numpad_pos[ch]

            path = calc(cr, cc, dsr, dsc, numpad)
            cur_num = dsr, dsc
            num_path += ''.join(path) + 'A'
        
        for _ in range(2):
            con_path = ""

            for ch in num_path:
                cr, cc = cur_con
                dsr, dsc = controller_pos[ch]

                path = calc(cr, cc, dsr, dsc, controller)
                cur_con = dsr, dsc
                con_path += ''.join(path) + 'A'
            
            num_path = con_path

        ans += len(con_path) * int(inc[:-1])

    print(ans)

def part_2(a):
    dr = [0, -1, 1, 0]
    dc = [-1, 0, 0, 1]

    rdirr = {
        '>' : (0, 1) ,
        '<' : (0, -1),
        'v' : (1, 0) ,
        '^' : (-1, 0),
        ''  : (0, 0),
    }

    dirr = {
        (0, 1) : '>',
        (0, -1): '<',
        (1, 0) : 'v',
        (-1, 0): '^',
        (0, 0): '',
    }

    dir_prio = {
        '^': 3,
        '>': 2,
        'v': 1,
        '<': 0
    }
    
    numpad = [
        ['7', '8', '9'],
        ['4', '5', '6'],
        ['1', '2', '3'],
        [' ', '0', 'A']
    ]

    numpad_pos = {numpad[i][j]: (i, j) for i in range(len(numpad)) for j in range(len(numpad[i]))}

    controller = [
        [' ','^','A'],
        ['<','v','>'],
    ]

    controller_pos = {controller[i][j]: (i, j) for i in range(len(controller)) for j in range(len(controller[i]))}

    cur_num = (3, 2)
    cur_con = (0, 2)


    def safe_to_walk(r, c, pattern, b):
        for ch in pattern:
            if b[r][c] == ' ':
                return False

            rr, cc = rdirr[ch]
            r, c = r + rr, c + cc
        
        return b[r][c] != ' '

    # greedily press same button
    def calc(sr, sc, dsr, dsc, b):
        dir_r = (dsr - sr) // max(1, abs(sr - dsr))
        dir_c = (dsc - sc) // max(1, abs(sc - dsc))
        
        p_r = dirr[(dir_r, 0)] * abs(sr - dsr)
        p_c = dirr[(0, dir_c)] * abs(sc - dsc)

        to_press = [*p_r, *p_c]
        to_press.sort(key=lambda x: dir_prio[x])

        if not safe_to_walk(sr, sc, to_press, b):
            to_press.sort(key=lambda x: dir_prio[x], reverse=True)

        return to_press

    # pre-calculated for every walk ways
    pre_path = {}
    buttons = [x for b in controller for x in b]
    buttons.pop(0)

    for aa in buttons:
        for bb in buttons:
            ra, ca = controller_pos[aa]
            rb, cb = controller_pos[bb]

            pre_path[(aa, bb)] = ''.join(calc(ra, ca, rb, cb, controller))

    ans = 0

    for inc in a:
        num_path = ""

        for ch in inc:
            cr, cc = cur_num
            dsr, dsc = numpad_pos[ch]

            path = calc(cr, cc, dsr, dsc, numpad)
            cur_num = dsr, dsc
            num_path += ''.join(path) + 'A'

        mp = Counter()

        print(num_path)

        for ch in num_path:
            cr, cc = cur_con
            dsr, dsc = controller_pos[ch]
            mp[(controller[cr][cc], ch)] += 1
            cur_con = dsr, dsc

        print(mp)

        for _ in range(23):
            new_mp = {}    


        # ans += len(con_path) * int(inc[:-1])

    print(ans)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
from itertools import product 

in_f = open("Day7/day7.in", "r")
ex_f = open("Day7/day7.ex", "r")

def get_input(file):
    a = []  
    for line in file:
        b = line.split(" ")
        a.append((int(b[0]), list(map(int, b[1:]))))

    return a

def part_1(a):
    cnt = 0

    for x, b in a:
        op = ['+', '*']
        all_op = product(op, repeat=len(b)-1)

        for ops in all_op:
            eq = []
            for i in range(len(b)-1):
                eq.append(b[i])
                eq.append(ops[i])
            eq.append(b[-1])

            sum = int(eq[0])

            for i in range(1, len(eq), 2):
                if eq[i] == '+':
                    sum += int(eq[i+1])
                elif eq[i] == '*':
                    sum *= int(eq[i+1])

            if sum == x:
                cnt += sum
                break
        
    print(cnt)


def part_2(a):
    cnt = 0

    for x, b in a:
        op = ['+', '*', '|']
        all_op = product(op, repeat=len(b)-1)

        for ops in all_op:
            eq = []
            for i in range(len(b)-1):
                eq.append(b[i])
                eq.append(ops[i])
            eq.append(b[-1])

            sum = int(eq[0])

            for i in range(1, len(eq), 2):
                if eq[i] == '+':
                    sum += int(eq[i+1])
                elif eq[i] == '*':
                    sum *= int(eq[i+1])
                else:
                    sum = int(str(sum) + str(eq[i+1]))
                    
            if sum == x:
                cnt += sum
                break
        
    print(cnt)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
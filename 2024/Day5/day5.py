from collections import deque

in_f = open("Day5/day5.in")
ex_f = open("Day5/day5.ex")

def get_input(file):
    a = []
    for line in file:
        a.append(line)
    return a

def part_1(a):
    rules = []
    updates = []

    is_rules_in = True
    for line in a:
        if len(line) == 1:
            is_rules_in = False
            continue
        
        if is_rules_in:
            rules.append(tuple(map(int, line.split("|"))))
        else:
            updates.append(list(map(int, line.split(","))))

    def is_valid(update):
        for x, y in rules:
            if x in update and y in update:
                if update.index(x) > update.index(y):
                    return False
        return True

    sum = 0
    for update in updates:
        if is_valid(update):
            sum += update[len(update) // 2]
    
    print(sum)

def part_2(a):
    rules = []
    updates = []

    is_rules_in = True
    for line in a:
        if len(line) == 1:
            is_rules_in = False
            continue
        
        if is_rules_in:
            rules.append(tuple(map(int, line.split("|"))))
        else:
            updates.append(list(map(int, line.split(","))))

    
    def is_valid(update):
        valid = True

        for i in range(len(update)):
            for j in range(i+1, len(update)):
                if (update[j], update[i]) in rules:
                    update.insert(i, update[j])
                    update.pop(j+1)
                    valid = False

        return valid, update

    sum = 0
    for update in updates:
        valid, updated = is_valid(update)
        if not valid:
            sum += updated[len(updated) // 2]
    
    print(sum)

ex_a = get_input(ex_f)
in_a = get_input(in_f)

part_1(ex_a)
part_1(in_a)

print()

part_2(ex_a)
part_2(in_a)
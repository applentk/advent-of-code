import re

f = open("Day3/day3.ex.in", "r")
f = open("Day3/day3.in", "r")

pattern = r"mul\(\s*(-?\d+(\.\d+)?)\s*,\s*(-?\d+(\.\d+)?)\s*\)"
pattern2 = r"do\(\)|don't\(\)"

a = []
s = ""

for line in f:
    s += line

matches = re.finditer(pattern, s)
matches2 = re.finditer(pattern2, s)

for x in matches:
    a.append(x)

for x in matches2:
    a.append(x)

a.sort(key=lambda x: x.start())

ans = 0
doing = True
for x in a:
    s = x.group()

    if s == "do()":
        doing = True
    elif s == "don't()":
        doing = False
    else:
        if doing:
            matches = re.findall(pattern, s)
            for a, _, b, _ in matches:
                ans += int(a) * int(b)

print(ans)
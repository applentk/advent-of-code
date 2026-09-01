import heapq

def main(inp: str):
    a = [list(map(int, list(s))) for s in inp.split('\n')]
    n = len(a)
    m = len(a[0])

    ans = int(1e18)

    memo: set[tuple[int, int, int, tuple[int, int]]] = set()
    heap = [(0, 0, 0, 0, (0, 0))]
    while heap:
        key = heapq.heappop(heap)
        i, j, acc, step, was = key

        if acc > ans:
            continue
        
        if i == n-1 and j == m-1 and step >= 4:
            ans = min(ans, acc + a[i][j])
            continue

        m_key = (i, j, step, was)
        if m_key in memo:
            continue

        memo.add(m_key)

        for dx in range(-1, 2):
            for dy in range(-1, 2):
                if abs(dx) == abs(dy):
                    continue

                if step == 10 and was == (dx, dy):
                    continue
                    
                if was != (0, 0) and step < 4 and was != (dx, dy):
                    continue
                
                if was != (0, 0) and was == (-dx, -dy):
                    continue
                    
                if not (0 <= i + dx <= n-1 and 0 <= j + dy <= m-1):
                    continue

                new_step = step + 1 if was == (dx, dy) else 1
                heapq.heappush(heap, (i + dx, j + dy, acc + a[i][j], new_step, (dx, dy)))

    print(ans - a[0][0])

    
with open("Input.in") as f:
    main(f.read())

ANSWER_INPUT = """26803-38596,161-351,37-56,9945663-10044587,350019-413817,5252508299-5252534634,38145069-38162596,1747127-1881019,609816-640411,207466-230638,18904-25781,131637-190261,438347308-438525264,5124157617-5124298820,68670991-68710448,8282798062-8282867198,2942-5251,659813-676399,57-99,5857600742-5857691960,9898925025-9899040061,745821-835116,2056-2782,686588904-686792094,5487438-5622255,325224-347154,352-630,244657-315699,459409-500499,639-918,78943-106934,3260856-3442902,3-20,887467-1022885,975-1863,5897-13354,43667065-43786338"""

TEST_INPUT = """1-100,200-300"""

test = False

INPUT = TEST_INPUT if test else ANSWER_INPUT

intervals = INPUT.split(",")

def part1():
    ans = 0
    for interval in intervals:
        start, end = map(int, interval.split('-', 1))
        for i in range(start, end + 1):
            n_len = len(str(i))
            if n_len % 2 != 0:
                continue
            mid = n_len // 2
            if str(i)[:mid] == str(i)[mid:]:
                ans += i
    return ans

def part2():
    ans = 0
    for interval in intervals:
        start, end = map(int, interval.split('-', 1))
        for i in range(start, end + 1):
            n = str(i)
            n_len = len(n)
            mid = n_len // 2

            for j in range(mid, 0, -1):
                if n_len % j != 0:
                    continue
                n_sequences = n.count(n[:j])
                if n_sequences == n_len // j:
                    ans += i
                    break  # only count the number once
    return ans

print("Part 1:", part1())
print("Part 2:", part2())

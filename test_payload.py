"""Checks best_payload against a brute force that tries every subset."""
import random
from itertools import combinations

from payload import best_payload


def brute_force(items, W, V):
    best = 0
    for r in range(len(items) + 1):
        for subset in combinations(items, r):
            if sum(x[0] for x in subset) <= W and sum(x[1] for x in subset) <= V:
                best = max(best, sum(x[2] for x in subset))
    return best


def check(items, W, V):
    value, chosen = best_payload(items, W, V)
    assert value == brute_force(items, W, V), (items, W, V)
    # the chosen instruments must fit and add up to the value
    assert len(set(chosen)) == len(chosen)
    assert sum(items[i][0] for i in chosen) <= W
    assert sum(items[i][1] for i in chosen) <= V
    assert sum(items[i][2] for i in chosen) == value


def main():
    # the case-study example
    assert best_payload([(2, 3, 10), (3, 1, 8), (4, 4, 15)], 5, 5) == (18, [0, 1])
    # nothing to pick
    assert best_payload([], 5, 5) == (0, [])
    # nothing fits
    assert best_payload([(6, 1, 50), (1, 6, 50)], 5, 5) == (0, [])
    # fits by weight but not by volume, so the cheaper one wins
    assert best_payload([(1, 9, 100), (1, 1, 1)], 10, 5) == (1, [1])
    # an instrument may be used only once (not 3 copies of the same one)
    assert best_payload([(1, 1, 5)], 3, 3) == (5, [0])

    random.seed(154)
    for _ in range(500):
        n = random.randint(0, 8)
        items = [(random.randint(0, 6), random.randint(0, 6), random.randint(0, 20))
                 for _ in range(n)]
        check(items, random.randint(0, 12), random.randint(0, 12))

    print("All tests passed (5 hand cases + 500 random cases vs brute force)")


if __name__ == "__main__":
    main()

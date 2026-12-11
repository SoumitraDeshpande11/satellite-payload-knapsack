"""Case Study 154: Satellite payload with weight and volume limits.

This is 0/1 knapsack with TWO limits instead of one.
dp[w][v] = best science value we can get using at most w weight and v volume.
"""


def best_payload(items, W, V, show=False):
    """items = list of (weight, volume, value).
    Returns (best_value, list of chosen instrument indexes, 0-based)."""

    # Step 1: the table. One row per weight 0..W, one column per volume 0..V.
    # It starts at 0 because with no instruments the value is 0.
    dp = [[0] * (V + 1) for _ in range(W + 1)]

    # took[i][w][v] = True if instrument i was taken to reach dp[w][v].
    # We only need it to say WHICH instruments are in the answer.
    took = []

    # Step 2: add the instruments one at a time.
    for i, (wt, vol, val) in enumerate(items):
        t = [[False] * (V + 1) for _ in range(W + 1)]
        # Loop BACKWARDS so this instrument is counted at most once.
        for w in range(W, wt - 1, -1):
            for v in range(V, vol - 1, -1):
                with_it = dp[w - wt][v - vol] + val   # take it
                if with_it > dp[w][v]:                # better than skipping it?
                    dp[w][v] = with_it
                    t[w][v] = True
        took.append(t)
        if show:
            print_table(dp, f"dp after instrument {i + 1} {items[i]}")

    # Walk back from (W, V) to find which instruments were taken.
    chosen = []
    w, v = W, V
    for i in range(len(items) - 1, -1, -1):
        if took[i][w][v]:
            chosen.append(i)
            w -= items[i][0]
            v -= items[i][1]
    chosen.reverse()

    # Step 3: the answer sits in the corner of the table.
    return dp[W][V], chosen


def print_table(dp, title):
    print(title)
    print("  w\\v " + " ".join(f"{v:3}" for v in range(len(dp[0]))))
    for w, row in enumerate(dp):
        print(f"  {w:3} " + " ".join(f"{x:3}" for x in row))
    print()


if __name__ == "__main__":
    # Example from the case study. Change these to try your own.
    items = [(2, 3, 10), (3, 1, 8), (4, 4, 15)]   # (weight, volume, value)
    W, V = 5, 5

    print("Instruments (weight, volume, value):")
    for i, it in enumerate(items):
        print(f"  {i + 1}: {it}")
    print(f"Limits: W = {W}, V = {V}\n")

    value, chosen = best_payload(items, W, V, show=True)

    total_w = sum(items[i][0] for i in chosen)
    total_v = sum(items[i][1] for i in chosen)
    print("Best value:", value)
    print("Take instruments:", [i + 1 for i in chosen])
    print(f"Uses weight {total_w}/{W}, volume {total_v}/{V}")

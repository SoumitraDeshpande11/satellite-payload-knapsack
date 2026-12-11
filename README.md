# Case Study 154: Satellite Payload with Weight and Volume Limits

A satellite can carry at most **W** units of weight and **V** units of volume.
Each instrument has a weight, a volume and a science value.
Pick instruments (each one whole, at most once) to get the **maximum total value**
while staying inside **both** limits.

This is the **0/1 knapsack problem with two limits**, so the DP table has one more
dimension: `dp[w][v]` instead of `dp[w]`.

## The idea

`dp[w][v]` = best value we can get with `w` weight and `v` volume available.

For each instrument `(wt, vol, val)`, every cell picks the better of two choices:

```
dp[w][v] = max( dp[w][v],                    # skip it
                dp[w - wt][v - vol] + val )  # take it
```

1. Start with a `(W+1) x (V+1)` grid of zeros.
2. For each instrument, loop `w` from `W` down to `wt` and `v` from `V` down to `vol`,
   and apply the rule above. Going **backwards** makes sure each instrument is used
   at most once (going forwards would let the same instrument be packed twice).
3. The answer is `dp[W][V]`.

To also say *which* instruments were picked, the code marks every cell where
"take" won, then walks back from `(W, V)`.

## Run it

Needs only Python 3 (no libraries).

```bash
python3 payload.py        # runs the case-study example and prints the grid after each instrument
python3 test_payload.py   # checks the solver against brute force
```

Output of `python3 payload.py` (last lines):

```
Best value: 18
Take instruments: [1, 2]
Uses weight 5/5, volume 4/5
```

Example from the case study: items `(w, v, value)` = `(2,3,10), (3,1,8), (4,4,15)`,
`W = 5`, `V = 5` → take the first two items, value **18**.

## Complexity

- Time: `O(n x W x V)`
- Memory: `O(W x V)` for the grid, plus `O(n x W x V)` for the "taken" marks
  (only needed to list the chosen instruments).

## Files

| File | What it is |
| --- | --- |
| `payload.py` | the solver `best_payload(items, W, V)` + the example |
| `test_payload.py` | 5 hand cases + 500 random cases checked against brute force |
| `documentation.pdf` | full explanation with a worked example and diagrams |

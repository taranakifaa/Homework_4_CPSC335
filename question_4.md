## 1. DP Table

- `dp[j]` = the lowest total cost to buy exactly `j` masks for `j = 0 through n`. If no mix of packs adds up to exactly `j` then `dp[j] = MAX_VAL`.
- `choice[j]` = the index of the last pack used in the best solution for `j`. Used to rebuild the list of packs at the end.

## 2. Base Cases

- `dp[0] = 0`, buying 0 masks costs nothing
- `dp[j] = MAX_VAL` for all `1 ≤ j ≤ n`, "not reachable yet."
- `choice[j] = NIL` for all `0 ≤ j ≤ n`.

## 3. Rule Used to Fill the Table

For each `j` from 1 to `n`

dp[j] = min over all packs i with k_i ≤ j and dp[j - k_i] != MAX_VAL of ( dp[j - k_i] + c_i )

Each pack `i` is tried as the last pack bought. The remaining `j - k_i` masks must then be bought as cheaply as possible, and that cost is already stored in `dp[j - k_i]`. Packs can be reused because the solution for `dp[j - k_i]` may include the same pack again. When pack `i` gives the minimum, set `choice[j] = i`.

## 4. Reconstructing the List of Chosen Packs

1. If `dp[n] = MAX_VAL`, there is no combination of packs that gives exactly `n` masks.
2. Else start at `j = n`.
3. While `j > 0`, add pack `choice[j]` to the result, then set `j = j - k_{choice[j]}`.
4. When `j = 0`, the result holds the packs (possibly repeated) whose sizes add up to exactly `n` with total cost `dp[n]`.

## Pseudocode

MAX_VAL = number larger than any possible total cost

P[i] = (k_i, c_i), where pack i has k_i masks and costs c_i
```
MIN-COST-MASKS(P[1 through m], n)
    let dp[0 through n], choice[0 through n] be new arrays
    dp[0] = 0
    choice[0] = NIL
    for j = 1 to n
        dp[j] = MAX_VAL
        choice[j] = NIL

    // fill the table
    for j = 1 to n
        for i = 1 to m
            (k, c) = P[i]
            if k ≤ j and dp[j - k] != MAX_VAL
                if dp[j - k] + c < dp[j]
                    dp[j] = dp[j - k] + c
                    choice[j] = i

    if dp[n] == MAX_VAL
        return "no exact combination exists"

    // reconstruct the list of packs
    result = empty list
    j = n
    while j > 0
        i = choice[j]
        append P[i] to result
        j = j - P[i].k

    return result, dp[n]
```
## Complexity

- Time: O(n · m) to fill the table, plus O(n) to reconstruct the list.
- Space: O(n) for `dp` and `choice`.

## Example

Packs: (2, $3) and (5, $6). Required masks: n = 7.

| j      | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|--------|---|---|---|---|---|---|---|---|
| dp[j]  | 0 | MAX_VAL | 3 | MAX_VAL | 6 | 6 | 9 | 9 |
| choice |  |  | 1 |  | 1 | 2 | 1 | 1 |

Blank = no pack chosen.

To reconstruct: at j = 7, choice is pack 1 (2 masks) so j becomes 5. At j = 5, choice is pack 2 (5 masks) so j becomes 0.

Result: one 5-pack and one 2-pack, for a total cost of $9.
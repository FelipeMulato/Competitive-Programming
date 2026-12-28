
/*
 * Modular Inverses
 *
 * res[i] = inverse(i) mod MOD
 *
 * Requires prime MOD and 0 <= n < MOD.
 *
 * Time: O(n)
 * Memory: O(n)
 */

vector<ll> linear_inv(int n) {
    vector<ll> res(n + 1, 0);

    if (n >= 1) res[1] = 1;

    for (int i = 2; i <= n; i++) {
        res[i] = MOD -
            (MOD / i) * res[MOD % i] % MOD;
    }

    return res;
}

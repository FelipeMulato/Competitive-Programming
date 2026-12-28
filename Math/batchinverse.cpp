
/*
 * Batch Inverse
 *
 * res[i] = inverse(a[i]) mod MOD
 *
 * All elements must be nonzero modulo MOD.
 * Requires inv(x) and prime MOD.
 *
 * Time: O(n + log MOD)
 * Memory: O(n)
 */

vector<ll> batch_inv(const vector<ll>& a) {
    int n = a.size();
    vector<ll> res(n + 1, 1);

    for (int i = 0; i < n; i++) {
        res[i + 1] = res[i] * a[i] % MOD;
    }

    ll cur = inv(res[n]);

    for (int i = n - 1; i >= 0; i--) {
        res[i] = res[i] * cur % MOD;
        cur = cur * a[i] % MOD;
    }

    res.resize(n);
    return res;
}

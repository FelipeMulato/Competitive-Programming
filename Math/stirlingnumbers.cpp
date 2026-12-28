
/*
 * Stirling Numbers of the Second Kind
 *
 * S(n, k): number of ways to partition n
 * distinct elements into k nonempty sets.
 *
 * Returns res[k] = S(n, k).
 *
 * Time: O(n^2)
 * Memory: O(n)
 */

vector<ll> stirling2(int n) {
    vector<ll> st(n + 1, 0);
    st[0] = 1;

    for (int i = 1; i <= n; i++) {
        for (int j = i; j >= 1; j--) {
            st[j] = (st[j - 1] + j * st[j]) % MOD;
        }

        st[0] = 0;
    }

    return st;
}

/**
 * Divide and Conquer DP Optimization
 * Partitions an array of N elements into M contiguous subsegments minimizing the total cost.
 * Requirement: The optimum split point must be monotonic, i.e., opt(i, j) <= opt(i, j+1).
 *              This is usually true if C(i, j) satisfies the Quadrangle Inequality.
 * Time Complexity: O(M * N log N) assuming C(i,j) is O(1).
 * Space Complexity: O(N).
 */
int n, m;
int curr_l = 0, curr_r = -1;
vector<ll> dp_before, dp_cur;
ll C(int i, int j){
    // Cost of [i,j], 0-indexed, inclusive

    // Two Pointers trick (remove if not needed)
    while(curr_l>i){curr_l--;cost+=add(curr_l);}
    while(curr_r<j){curr_r++;cost+=add(curr_r);}

    while(curr_l<i){cost+=remove(curr_l);curr_l++;}
    while(curr_r>j){cost+=remove(curr_r);curr_r--;}

}

// compute dp_cur[l], ... dp_cur[r] (inclusive)
void compute(int l, int r, int optl, int optr) {
    if (l > r)
        return;

    int mid = (l + r) >> 1;
    pair<ll, int> best = {LLONG_MAX, -1};

    for (int k = optl; k <= min(mid, optr); k++) {
        best = min(best, {(k ? dp_before[k - 1] : 0) + C(k, mid), k});
    }

    dp_cur[mid] = best.first;
    int opt = best.second;

    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}

ll solve() {
    dp_before.assign(n,0);
    dp_cur.assign(n,0);

    for (int i = 0; i < n; i++)
        dp_before[i] = C(0, i);

    for (int i = 1; i < m; i++) {
        compute(0, n - 1, 0, n - 1);
        dp_before = dp_cur;
    }

    return dp_before[n - 1];
}
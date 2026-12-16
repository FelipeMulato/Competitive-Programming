// Prefix tree: parent[i] = pi[i-1], root = 0.
// Proper borders: ancestors excluding itself and root.
// Prefix occurrences: subtree size.
// Minimum period: p = n - pi[n-1].
// Exact repetition: n % p == 0.
// Common prefix-suffix length: LCA in prefix tree.

vector<int> prefix_function( string& s) {
    int n = s.size();
    vector<int> pi(n);

    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];

        while (j && s[i] != s[j])
            j = pi[j - 1];

        j += (s[i] == s[j]);
        pi[i] = j;
    }

    return pi;
}
vector<int> kmp(string& s,  string& p) {
    auto pi = prefix_function(p);
    vector<int> occ;
    int m = p.size(), j = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        while (j && s[i] != p[j])
            j = pi[j - 1];

        j += (s[i] == p[j]);

        if (j == m) {
            occ.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }

    return occ;
}

vector<array<int, 26>> automaton(string& p) {
    int m = p.size();
    auto pi = prefix_function(p);
    vector<array<int, 26>> aut(m + 1);

    for (int i = 0; i <= m; i++) {
        for (int c = 0; c < 26; c++) {
            if (i < m && p[i] == 'a' + c)
                aut[i][c] = i + 1;
            else if (i == 0)
                aut[i][c] = 0;
            else
                aut[i][c] = aut[pi[i - 1]][c];
        }
    }

    return aut;
}
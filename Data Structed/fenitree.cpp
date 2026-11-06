template<typename T>
struct BIT {
    int N;
    vector<T> bit;

    BIT(int n) : N(n+1), bit(n+1, 0) {}

    BIT(const vector<T> &v) : N(v.size() + 1), bit(v.size() + 1, 0) {
        for (int i = 0; i < v.size(); i++)
            bit[i + 1] = v[i];

        for (int i = 1; i < N; i++) {
            int parent = i + (i & -i);
            if (parent < N) bit[parent] += bit[i];
        }
    }

    void update(int idx, T val) {
        for (; idx < N; idx += idx & -idx)
            bit[idx] += val;
    }

    T query(int idx) {
        T ans = 0;
        for (; idx > 0; idx -= idx & -idx)
            ans += bit[idx];
        return ans;
    }

    T query(int l, int r) { return query(r) - query(l-1); }

    // O(log N) Binary Lifting starting from index 'l'.
    // The algorithm keeps jumping forward as long as your condition is TRUE.
    // Change the condition after `nxt < l ||` using these variables to evaluate the range [l, nxt]:
    // 
    // - (sum + bit[nxt] - base) : The actual sum of elements in the current range [l, nxt]
    // - (nxt - l + 1)           : The length (number of elements) of the current range [l, nxt]
    int get(int l = 1, T val = 0) {
        int pos = 0;
        T sum = 0, base = query(l - 1);
        
        for (int i = LOGN; i >= 0; i--) {
            int nxt = pos + (1 << i);
            
           
            if (nxt < N && (nxt < l || sum + bit[nxt] - base == nxt - l + 1)) {
                sum += bit[nxt];
                pos = nxt;
            }
        }
        return pos; 
    }
};
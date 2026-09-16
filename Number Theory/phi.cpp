
\\Calculate Euler Totient froma given number n in o(sqrt(n)) time complexity
int phi(int n) {
    int result = n;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0)
                n /= i;
            result -= result / i;
        }
    }
    if (n > 1)
        result -= result / n;
    return result;
}

\\Calculate Euler Totient from 1 to n in o(n log log n) time complexity
void phi_1_to_n(int n) {
    vector<int> phi(n + 1);
    for (int i = 0; i <= n; i++)
        phi[i] = i;

    for (int i = 2; i <= n; i++) {
        if (phi[i] == i) {
            for (int j = i; j <= n; j += i)
                phi[j] -= phi[j] / i;
        }
    }
}

\\Function to calculate Power tower of a vector of integers modulo m using Euler Totient function in o(log n) time complexity
int qpow(int b, int e, int m) {
    int res = 1;
    for (; e; e /= 2) {
        if (e & 1) {
            res = (__int128)res * b;
            if (res >= m) res = res % m + m;
        }
        b = (__int128)b * b;
        if (b >= m) b = b % m + m;
    }
    return res;
}

int power_tower(vector<int>& v, int idx, int m) {
    if (m == 1) return 1;
    if (idx == sz(v)) return 1;

    int e = power_tower(v, idx + 1, phi[m]);
    return qpow(v[idx], e, m);
}
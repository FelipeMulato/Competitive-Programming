
/// SOS DP: Sum over subsets DP
// Computes f[mask] = sum of g[submask] for all submasks of mask(submask & mask == submask)
void SOS(vector<ll> &f, int n){
    for(int i=0;i<n;i++){
        for(int mask=0;mask<(1<<n);mask++){
            if(mask&(1<<i))f[mask] += f[mask^(1<<i)];
                
            
        }
    }
}

//Computes all sub mask from a given mask
void all_submask(int mask){
    for (int mask = 1; mask < (1 << n); mask++) {
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
            dp[mask] = min(dp[mask], dp[sub] + dp[mask ^ sub]);
        }
    }
}
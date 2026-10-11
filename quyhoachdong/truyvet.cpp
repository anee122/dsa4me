//day con tang dai nhat

vector<int> dp(n+1,1);
int ans = 1;
for(int i = 1;i <=n;i++){
    for(int j = 1;i < i;j++){
        if(a[j] < a[i]) dp[i] = max(dp[i],d[j]+1);
    }
    ans = max(ans,dp[i]);
}
cout << ans;    
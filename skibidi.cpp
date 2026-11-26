#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using ll = long long;
constexpr ll INF = (ll)4e18;
struct State {
    ll val;
    int cnt;
    // Ưu tiên tổng lớn hơn; nếu tổng bằng nhau thì ưu tiên số đoạn nhỏ hơn
    bool operator<(const State& other) const {
        if (val != other.val) return val < other.val;
        return cnt > other.cnt;
    }
};
// DP O(n * k): tối đa k đoạn con rời nhau (cho phép chọn ít hơn k đoạn)
ll solve_dp(int n, int k, const vector<ll>& a) {
    if (k <= 0 || n <= 0) return 0;
    vector<vector<ll>> dp0(k + 1, vector<ll>(2, -INF));
    vector<vector<ll>> dp1(k + 1, vector<ll>(2, -INF));
    dp0[0][0] = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= k; ++j) {
            dp1[j][0] = max(dp0[j][0], dp0[j][1]);
            dp1[j][1] = -INF;
            if (j > 0) {
                dp1[j][1] = max({
                    dp0[j][1] + a[i],
                    dp0[j - 1][0] + a[i],
                    dp0[j - 1][1] + a[i]
                });
            }
        }
        dp0.swap(dp1);
    }
    ll ans = 0;
    for (int j = 0; j <= k; ++j) {
        ans = max({ans, dp0[j][0], dp0[j][1]});
    }
    return ans;
}
// Tính phương án tối ưu với chi phí phạt lam cho mỗi đoạn bắt đầu mới
State calc_with_penalty(int n, const vector<ll>& a, ll lam) {
    State out{0, 0};
    State in{-INF, 0};
    for (int i = 1; i <= n; ++i) {
        State next_out = max(out, in);
        State extend_in = in;
        if (extend_in.val != -INF) {
            extend_in.val += a[i];
        }
        State start_new{out.val + a[i] - lam, out.cnt + 1};
        in = max(extend_in, start_new);
        out = next_out;
    }
    return max(out, in);
}
// Chặt nhị phân penalty cho trường hợp n * k lớn
ll solve_alien(int n, int k, const vector<ll>& a) {
    if (k <= 0 || n <= 0) return 0;
    ll sum_abs = 0;
    for (int i = 1; i <= n; ++i) sum_abs += llabs(a[i]);
    ll lo = -sum_abs - 5, hi = sum_abs + 5;
    ll best_lam = hi;
    while (lo <= hi) {
        ll mid = lo + (hi - lo) / 2;
        State cur = calc_with_penalty(n, a, mid);
        if (cur.cnt <= k) {
            best_lam = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    State best = calc_with_penalty(n, a, best_lam);
    return max(0LL, best.val + best_lam * best.cnt);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    if ((ll)n * k <= 2000000LL) {
        cout << solve_dp(n, k, a) << '\n';
    } else {
        cout << solve_alien(n, k, a) << '\n';
    }

    return 0;
}
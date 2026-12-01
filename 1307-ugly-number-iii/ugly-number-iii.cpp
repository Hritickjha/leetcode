class Solution {
public:
    using ll = long long;

    ll gcd(ll x, ll y) {
        return y == 0 ? x : gcd(y, x % y);
    }

    ll lcm(ll x, ll y) {
        return x / gcd(x, y) * y;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        ll ab = lcm(a, b);
        ll bc = lcm(b, c);
        ll ac = lcm(a, c);
        ll abc = lcm(ab, c);

        ll lo = 1, hi = 2000000000LL;

        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;

            ll cnt = mid / a + mid / b + mid / c
                   - mid / ab - mid / bc - mid / ac
                   + mid / abc;

            if (cnt >= n)
                hi = mid;
            else
                lo = mid + 1;
        }
        return (int)lo;
    }
};
struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, long long delta) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += delta;
        }
    }

    long long sumPrefix(int idx) const {
        long long ans = 0;
        for (; idx > 0; idx -= idx & -idx) {
            ans += bit[idx];
        }
        return ans;
    }

    long long rangeSum(int left, int right) const {
        if (right < left) return 0;
        return sumPrefix(right) - sumPrefix(left - 1);
    }
};


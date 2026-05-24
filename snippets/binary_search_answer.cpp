// Binary search on the minimum feasible answer.
// Replace feasible(x) with a monotonic predicate.

long long solve(long long lo, long long hi) {
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}


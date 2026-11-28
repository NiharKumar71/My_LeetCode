class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int m = INT_MAX;

        vector<int> freq(n + 1, 0);

        for (auto& x : items) {
            freq[x[0]]++;
            m = min(m, x[1]);
        }

        vector<int> multiples(n + 1, 0);

        for (int d = 1; d <= n; d++) {
            for (int j = d; j <= n; j += d) {
                multiples[d] += freq[j];
            }
        }

        long long minCapacity = 0;
        map<int, long long> groups;

        for (auto& x : items) {
            int factor = x[0];
            int price = x[1];

            long long freeCount = multiples[factor] - 1;

            if (price == m) {
                minCapacity += freeCount;
            } else {
                groups[price] += freeCount;
            }
        }

        long long ans = 0;
        long long used = 0;
        long long selected = 0;

        auto calculate = [&](long long q, long long cost) {
            long long remaining = budget - cost;
            long long cnt = remaining / m;

            return 2 * q + cnt + min(cnt, minCapacity);
        };

        ans = calculate(0, 0);

        for (auto [price, capacity] : groups) {
            if (price > 2LL * m) break;

            long long maxQ = min(capacity, (budget - used) / price);

            if (maxQ == 0) continue;

            long long lo = 0, hi = maxQ;

            while (lo < hi) {
                long long mid = lo + (hi - lo) / 2;

                long long cnt =
                    (budget - used - mid * price) / m;

                if (cnt <= minCapacity)
                    hi = mid;
                else
                    lo = mid + 1;
            }

            ans = max(ans, calculate(selected + maxQ,
                                     used + maxQ * price));

            ans = max(ans, calculate(selected + lo,
                                     used + lo * price));

            if (lo > 0) {
                ans = max(ans, calculate(selected + lo - 1,
                                         used + (lo - 1) * price));
            }

            selected += maxQ;
            used += maxQ * price;
        }

        return (int)ans;
    }
};
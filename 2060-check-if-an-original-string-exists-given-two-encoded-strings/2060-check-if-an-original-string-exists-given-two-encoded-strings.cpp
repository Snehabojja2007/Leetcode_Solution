
class Solution {
public:
    string s1, s2;
    unordered_map<long long, bool> memo;

    bool dfs(int i, int j, int diff) {

        int n = s1.size();
        int m = s2.size();

        // Both strings processed
        if (i == n && j == m) {
            return diff == 0;
        }

        // Encode (i, j, diff) into one integer
        long long key =
            ((long long)i << 22) |
            ((long long)j << 16) |
            (diff + 20000);

        auto it = memo.find(key);

        if (it != memo.end()) {
            return it->second;
        }

        bool ans = false;

        // 1. Process consecutive digits in s1
        if (i < n && isdigit(s1[i])) {

            int num = 0;

            for (int k = i; k < n && isdigit(s1[k]); k++) {

                num = num * 10 + (s1[k] - '0');

                if (dfs(k + 1, j, diff + num)) {
                    return memo[key] = true;
                }
            }
        }

        // 2. Process consecutive digits in s2
        if (j < m && isdigit(s2[j])) {

            int num = 0;

            for (int k = j; k < m && isdigit(s2[k]); k++) {

                num = num * 10 + (s2[k] - '0');

                if (dfs(i, k + 1, diff - num)) {
                    return memo[key] = true;
                }
            }
        }

        // 3. s1 has extra unmatched characters
        if (diff > 0 && j < m && isalpha(s2[j])) {

            if (dfs(i, j + 1, diff - 1)) {
                return memo[key] = true;
            }
        }

        // 4. s2 has extra unmatched characters
        if (diff < 0 && i < n && isalpha(s1[i])) {

            if (dfs(i + 1, j, diff + 1)) {
                return memo[key] = true;
            }
        }

        // 5. Both strings are aligned
        if (diff == 0 &&
            i < n && j < m &&
            isalpha(s1[i]) &&
            isalpha(s2[j]) &&
            s1[i] == s2[j]) {

            if (dfs(i + 1, j + 1, 0)) {
                return memo[key] = true;
            }
        }

        return memo[key] = false;
    }

    bool possiblyEquals(string str1, string str2) {

        s1 = str1;
        s2 = str2;

        memo.clear();
        memo.reserve(100000);

        return dfs(0, 0, 0);
    }
};

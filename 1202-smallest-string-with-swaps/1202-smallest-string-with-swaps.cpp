class Solution {
public:
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py)
            return;

        if (size[px] < size[py])
            swap(px, py);

        parent[py] = px;
        size[px] += size[py];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Step 1: Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Store characters group-wise
        unordered_map<int, vector<char>> mp;

        for (int i = 0; i < n; i++) {
            mp[find(i)].push_back(s[i]);
        }

        // Step 3: Sort each group
        for (auto &it : mp) {
            sort(it.second.begin(), it.second.end(), greater<char>());
        }

        // Step 4: Build smallest string
        for (int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = mp[root].back();
            mp[root].pop_back();
        }

        return s;
    }
};
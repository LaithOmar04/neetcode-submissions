class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), 
        [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });

        vector<vector<int>> res;
        int i = 0;
        int n = intervals.size();
        while(i < n) {
            int curL = intervals[i][0];
            int curR = intervals[i][1];
            while(i < n-1 && intervals[i+1][0] <= curR) {
                curR = max(intervals[i+1][1], curR);
                ++i;
            }
            res.push_back({curL, curR});
            ++i;
        }

        return res;
    }
};

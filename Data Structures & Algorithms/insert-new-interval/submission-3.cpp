class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        
        vector<vector<int>> newInts;
        int newL = newInterval[0];
        int newR = newInterval[1];
        bool inserted = false;
        
        int i = 0;
        while(i < intervals.size()) {
            int curL = intervals[i][0];
            int curR = intervals[i][1];

            // check if new int starts after cur ends
            if(inserted || newL > curR) {
                newInts.push_back(intervals[i]);
                ++i;
                continue;
            }

            // check if new int ends before cur starts
            if(newR < curL) {
                newInts.push_back(newInterval);
                newInts.push_back(intervals[i]);
                ++i;
                inserted = true;
                continue;
            }

            int tmpL = min(newL, curL);
            while(i < intervals.size()) {
                curL = intervals[i][0];
                curR = intervals[i][1];
                if(newR < curL) {
                    newInts.push_back({tmpL, newR});
                    newInts.push_back(intervals[i]);
                    inserted = true;
                    break;
                }

                if(newR <= curR) {
                    newInts.push_back({tmpL, curR});
                    inserted = true;
                    break;
                }

                ++i;
            }

            if(!inserted) {
                newInts.push_back({tmpL, newR});
                inserted = true;
            }

            ++i;
        }

        if(!inserted) {
            newInts.push_back(newInterval);
        }

        return newInts;
    }
};

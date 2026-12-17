/*
Given a data stream input of non-negative integers a1, a2, ..., an, summarize the numbers seen so far as a list of disjoint intervals.
Implement the SummaryRanges class:

* SummaryRanges() Initializes the object with an empty stream.
* void addNum(int value) Adds the integer value to the stream.
* int[][] getIntervals() Returns a summary of the integers in the stream currently as a list of disjoint intervals [starti, endi]. The answer should be sorted by starti.


Example 1:

Input
    ["SummaryRanges", "addNum", "getIntervals", "addNum", "getIntervals", "addNum", "getIntervals", "addNum", "getIntervals", "addNum", "getIntervals"]
    [[], [1], [], [3], [], [7], [], [2], [], [6], []]
    Output
    [null, null, [[1, 1]], null, [[1, 1], [3, 3]], null, [[1, 1], [3, 3], [7, 7]], null, [[1, 3], [7, 7]], null, [[1, 3], [6, 7]]]

    Explanation
        SummaryRanges summaryRanges = new SummaryRanges();
        summaryRanges.addNum(1);      // arr = [1]
        summaryRanges.getIntervals(); // return [[1, 1]]
        summaryRanges.addNum(3);      // arr = [1, 3]
        summaryRanges.getIntervals(); // return [[1, 1], [3, 3]]
        summaryRanges.addNum(7);      // arr = [1, 3, 7]
        summaryRanges.getIntervals(); // return [[1, 1], [3, 3], [7, 7]]
        summaryRanges.addNum(2);      // arr = [1, 2, 3, 7]
        summaryRanges.getIntervals(); // return [[1, 3], [7, 7]]
        summaryRanges.addNum(6);      // arr = [1, 2, 3, 6, 7]
        summaryRanges.getIntervals(); // return [[1, 3], [6, 7]]


Constraints:

* 0 <= value <= 10^4
* At most 3 * 10^4 calls will be made to addNum and getIntervals.
* At most 10^2 calls will be made to getIntervals.


* Follow up: What if there are lots of merges and the number of disjoint intervals is small compared to the size of the data stream?
*/

using namespace std;

#include <iostream>
#include <vector>

class SummaryRanges
{
private:
    vector<vector<int>> all_nums;

    void end_distance(size_t i, int value)
    {
        int end = -1;
        if (i + 1 < all_nums.size() && all_nums[i + 1][0] - value == 1)
            end = all_nums[i + 1][1];
        if (end >= 0)
        {
            all_nums[i][1] = end;
            all_nums.erase(all_nums.begin() + i + 1);
        }
        else
            all_nums[i][1] = value;
    }

    void start_distance(size_t i, int value)
    {
        int start = -1;
        if (i > 0 && value - all_nums[i - 1][1] == 1)
            start = all_nums[i - 1][0];
        if (start >= 0)
        {
            all_nums[i][0] = start;
            all_nums.erase(all_nums.begin() + i - 1);
        }
        else
            all_nums[i][0] = value;
    }

    void rearranging(int value, int end_pos = -1)
    {
        for (size_t i = 0; i < all_nums.size(); i++)
        {
            if (all_nums[i][0] <= value && all_nums[i][1] >= value)
                return;
            else if (all_nums[i][0] > value)
            {
                if (all_nums[i][0] - value > 1)
                    all_nums.insert(all_nums.begin() + i, {value, value});
                else
                    start_distance(i, value);
                return;
            }
            else if (all_nums[i][1] < value)
            {
                if (value - all_nums[i][1] > 1)
                    end_pos = i + 1;
                else
                {
                    end_distance(i, value);
                    return;
                }
            }
        }
        if (end_pos >= 0)
            all_nums.insert(all_nums.begin() + end_pos, {value, value});
    }

public:
    SummaryRanges()
    {
    }

    void addNum(int value)
    {
        if (all_nums.empty())
            all_nums.push_back({value, value});
        else
            rearranging(value);
        return;
    }

    vector<vector<int>> getIntervals()
    {
        return (all_nums);
    }

    ~SummaryRanges()
    {
        all_nums.clear();
    }
};

/*
    Your SummaryRanges object will be instantiated and called as such:
    SummaryRanges* obj = new SummaryRanges();
    obj->addNum(value);
    vector<vector<int>> param_2 = obj->getIntervals();
*/

void print_intervals(vector<vector<int>> intervals)
{
    cout << "[";
    for (vector<int> &interval : intervals)
    {
        cout << "[";
        for (size_t i = 0; i < interval.size(); i++)
        {
            cout << interval[i];
            if (i + 1 < interval.size())
            {
                cout << ", ";
            }
        }
        cout << "]";
    }
    cout << "]\n";
}

int main()
{
    SummaryRanges *obj = new SummaryRanges();

    obj->addNum(1);                       // arr = [1]
    print_intervals(obj->getIntervals()); // return [[1, 1]]

    obj->addNum(3);                       // arr = [1, 3]
    print_intervals(obj->getIntervals()); // return [[1, 1], [3, 3]]

    obj->addNum(3);                       // arr = [1, 3]
    print_intervals(obj->getIntervals()); // return [[1, 1], [3, 3]]

    obj->addNum(3);                       // arr = [1, 3]
    print_intervals(obj->getIntervals()); // return [[1, 1], [3, 3]]

    obj->addNum(7);                       // arr = [1, 3, 7]
    print_intervals(obj->getIntervals()); // return [[1, 1], [3, 3], [7, 7]]

    obj->addNum(2);                       // arr = [1, 2, 3, 7]
    print_intervals(obj->getIntervals()); // return [[1, 3], [7, 7]]

    obj->addNum(6);                       // arr = [1, 2, 3, 6, 7]
    print_intervals(obj->getIntervals()); // return [[1, 3], [6, 7]]

    delete (obj);
}
/*
A Range Module is a module that tracks ranges of numbers. Design a data structure to track the ranges represented as half-open intervals and query about them.
A half-open interval [left, right) denotes all the real numbers x where left <= x < right.

Implement the RangeModule class:

* RangeModule() Initializes the object of the data structure.
* void addRange(int left, int right) Adds the half-open interval [left, right), tracking every real number in that interval. Adding an interval that partially overlaps with currently tracked numbers should add any numbers in the interval [left, right) that are not already tracked.
* boolean queryRange(int left, int right) Returns true if every real number in the interval [left, right) is currently being tracked, and false otherwise.
* void removeRange(int left, int right) Stops tracking every real number currently being tracked in the half-open interval [left, right).

Example 1:

Input
    ["RangeModule", "addRange", "removeRange", "queryRange", "queryRange", "queryRange"]
    [[], [10, 20], [14, 16], [10, 14], [13, 15], [16, 17]]
    Output
    [null, null, null, true, false, true]

    Explanation
        RangeModule rangeModule = new RangeModule();
        rangeModule.addRange(10, 20);
        rangeModule.removeRange(14, 16);
        rangeModule.queryRange(10, 14); // return True,(Every number in [10, 14) is being tracked)
        rangeModule.queryRange(13, 15); // return False,(Numbers like 14, 14.03, 14.17 in [13, 15) are not being tracked)
        rangeModule.queryRange(16, 17); // return True, (The number 16 in [16, 17) is still being tracked, despite the remove operation)


Constraints:

* 1 <= left < right <= 10^9
* At most 10^4 calls will be made to addRange, queryRange, and removeRange.
*/

#include <iostream>
#include <vector>

using namespace std;

void stamp_ranges(vector<pair<int, int>> &list_range)
{
    cout << "{";
    for (size_t i = 0; i < list_range.size(); i++)
    {
        cout << "{" << list_range[i].first << " , " << list_range[i].second << "}, ";
    }
    cout << "};\n\n";
}

class RangeModule
{
private:
    vector<pair<int, int>> range_maker;

    int valid_remove(size_t i, int left, int right)
    {
        if (range_maker[i].first == left && range_maker[i].second == right)
        {
            range_maker.erase(range_maker.begin() + i);
            return (1);
        }
        else if (left > range_maker[i].first && right < range_maker[i].second)
        {
            range_maker.insert(range_maker.begin() + i + 1, {right, range_maker[i].second});
            range_maker[i].second = left;
            return (1);
        }
        return (0);
    }

    void last_erase(pair<int, int> &pos_remove, int left, int right)
    {
        if (pos_remove.first > -1 && pos_remove.second > -1)
        {
            range_maker.erase(range_maker.begin() + pos_remove.first, range_maker.begin() + pos_remove.second);
            range_maker[pos_remove.first - 1].second = left;
            range_maker[pos_remove.first].first = right;
        }
    }

public:
    RangeModule()
    {
    }

    void addRange(int left, int right)
    {
        pair<int, int> pos_range = {-1, -1};
        pair<int, int> new_range = {left, right};

    }

    bool queryRange(int left, int right)
    {
        for (const pair<int, int> &this_range : range_maker)
        {
            if (left >= this_range.first && right <= this_range.second)
                return (true);
        }
        return (false);
    }

    void removeRange(int left, int right)
    {
        pair<int, int> pos_remove = {-1, -1};

        for (size_t i = 0; i < range_maker.size(); i++)
        {
            if (range_maker[i].second > left && range_maker[i].first < right)
            {
                if (valid_remove(i, left, right))
                    return;

                if (pos_remove.first == -1 && left > range_maker[i].first)
                    pos_remove.first = i + 1;
                else
                    pos_remove.second = i;
            }
        }

        last_erase(pos_remove, left, right);
        stamp_ranges(range_maker);
    }
};

/*
    Your RangeModule object will be instantiated and called as such:
    RangeModule* obj = new RangeModule();
    obj->addRange(left,right);
    bool param_2 = obj->queryRange(left,right);
    obj->removeRange(left,right);
*/

int main()
{
    /*     {
            RangeModule *obj = new RangeModule();

            obj->addRange(10, 20);

            obj->removeRange(14, 16);

            bool param_1 = obj->queryRange(10, 14);
            cout << boolalpha << "param_1 = " << param_1 << endl; // return True,(Every number in [10, 14) is being tracked)

            bool param_2 = obj->queryRange(13, 15);
            cout << boolalpha << "param_2 = " << param_2 << endl; // return False,(Numbers like 14, 14.03, 14.17 in [13, 15) are not being tracked)

            bool param_3 = obj->queryRange(16, 17);
            cout << boolalpha << "param_3 = " << param_3 << endl; // return True, (The number 16 in [16, 17) is still being tracked, despite the remove operation)

            delete (obj);
        }

        {
            cout << "------------------------------------------\n";

            RangeModule *obj = new RangeModule();

            obj->addRange(6, 8);

            obj->removeRange(7, 8);

            obj->removeRange(8, 9);

            obj->addRange(8, 9);

            obj->removeRange(1, 3);

            obj->addRange(1, 8);

            bool param_1 = obj->queryRange(2, 4);
            cout << boolalpha << "param_1 = " << param_1 << endl;

            bool param_2 = obj->queryRange(2, 9);
            cout << boolalpha << "param_2 = " << param_2 << endl;

            bool param_3 = obj->queryRange(4, 6);
            cout << boolalpha << "param_3 = " << param_3 << endl;

            delete (obj);
        }

        {

            cout << "------------------------------------------\n";

            RangeModule *obj = new RangeModule();

            obj->addRange(5, 7);

            bool param_1 = obj->queryRange(2, 7);
            cout << boolalpha << "param_1 = " << param_1 << endl;

            obj->addRange(6, 9);

            bool param_2 = obj->queryRange(2, 9);
            cout << boolalpha << "param_2 = " << param_2 << endl;

            obj->addRange(2, 7);

            obj->removeRange(3, 10);

            obj->removeRange(1, 8);

            obj->removeRange(1, 10);

            bool param_3 = obj->queryRange(4, 7);
            cout << boolalpha << "param_3 = " << param_3 << endl;

            delete (obj);
        } */

    {
        RangeModule *obj = new RangeModule();

        obj->addRange(1, 7);


        delete (obj);
    }
}
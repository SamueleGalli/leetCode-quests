/*
Implement the RandomizedSet class:

* RandomizedSet() Initializes the RandomizedSet object.
* bool insert(int val) Inserts an item val into the set if not present. Returns true if the item was not present, false otherwise.
* bool remove(int val) Removes an item val from the set if present. Returns true if the item was present, false otherwise.
* int getRandom() Returns a random element from the current set of elements (it's guaranteed that at least one element exists when this method is called). Each element must have the same probability of being returned.

You must implement the functions of the class such that each function works in average O(1) time complexity.

Example 1:

Input
    ["RandomizedSet", "insert", "remove", "insert", "getRandom", "remove", "insert", "getRandom"]
    [[], [1], [2], [2], [], [1], [2], []]
    Output
    [null, true, false, true, 2, true, false, 2]

    Explanation
        RandomizedSet randomizedSet = new RandomizedSet();
        randomizedSet.insert(1); // Inserts 1 to the set. Returns true as 1 was inserted successfully.
        randomizedSet.remove(2); // Returns false as 2 does not exist in the set.
        randomizedSet.insert(2); // Inserts 2 to the set, returns true. Set now contains [1,2].
        randomizedSet.getRandom(); // getRandom() should return either 1 or 2 randomly.
        randomizedSet.remove(1); // Removes 1 from the set, returns true. Set now contains [2].
        randomizedSet.insert(2); // 2 was already in the set, so return false.
        randomizedSet.getRandom(); // Since 2 is the only number in the set, getRandom() will always return 2.


Constraints:

* -2^31 <= val <= 2^31 - 1
* At most 2 * 10^5 calls will be made to insert, remove, and getRandom.
* There will be at least one element in the data structure when getRandom is called.
*/

using namespace std;

#include <iostream>
#include <unordered_map>
#include <vector>
#include <random>

class RandomizedSet
{
private:
    unordered_map<int, size_t> position;
    vector<int> elements;
    mt19937 gen{random_device{}()};

public:
    RandomizedSet()
    {
    }

    bool insert(int val)
    {
        if (position.count(val))
            return (false);

        elements.push_back(val);
        position[val] = elements.size() - 1;

        return (true);
    }

    bool remove(int val)
    {
        if (!position.count(val))
            return (false);

        size_t to_remove = position[val];

        if (to_remove != elements.size() - 1)
        {
            elements[to_remove] = elements.back();
            position[elements[to_remove]] = to_remove;
        }

        position.erase(val);
        elements.pop_back();
        return (true);
    }

    int getRandom()
    {
        uniform_int_distribution<size_t> index(0, elements.size() - 1);

        return (elements[index(gen)]);
    }

    ~RandomizedSet()
    {
    }
};

/*
    Your RandomizedSet object will be instantiated and called as such:
    RandomizedSet* obj = new RandomizedSet();
    bool param_1 = obj->insert(val);
    bool param_2 = obj->remove(val);
    int param_3 = obj->getRandom();
*/

int main()
{
    RandomizedSet *obj = new RandomizedSet();

    bool param_1 = obj->insert(1);
    cout << boolalpha << "param_1 = " << param_1 << endl; // Inserts 1 to the set. Returns true as 1 was inserted successfully.

    bool param_2 = obj->remove(2);
    cout << boolalpha << "param_2 = " << param_2 << endl; // Returns false as 2 does not exist in the set.

    bool param_3 = obj->insert(2);
    cout << boolalpha << "param_3 = " << param_3 << endl; // Inserts 2 to the set, returns true. Set now contains [1,2].

    int param_4 = obj->getRandom();
    cout << "param_4 = " << param_4 << endl; // getRandom() should return either 1 or 2 randomly.

    bool param_5 = obj->remove(1);
    cout << boolalpha << "param_5 = " << param_5 << endl; // Removes 1 from the set, returns true. Set now contains [2].

    bool param_6 = obj->insert(2);
    cout << boolalpha << "param_6 = " << param_6 << endl; // 2 was already in the set, so return false.

    int param_7 = obj->getRandom();
    cout << "param_7 = " << param_7 << endl; // Since 2 is the only number in the set, getRandom() will always return 2.

    delete (obj);
}
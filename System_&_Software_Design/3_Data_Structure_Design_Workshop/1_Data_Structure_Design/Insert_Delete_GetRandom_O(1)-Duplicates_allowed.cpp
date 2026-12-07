/*
RandomizedCollection is a data structure that contains a collection of numbers, possibly duplicates (i.e., a multiset). It should support inserting and removing specific elements and also reporting a random element.

Implement the RandomizedCollection class:

* RandomizedCollection() Initializes the empty RandomizedCollection object.
* bool insert(int val) Inserts an item val into the multiset, even if the item is already present. Returns true if the item is not present, false otherwise.
* bool remove(int val) Removes an item val from the multiset if present. Returns true if the item is present, false otherwise. Note that if val has multiple occurrences in the multiset, we only remove one of them.
* int getRandom() Returns a random element from the current multiset of elements. The probability of each element being returned is linearly related to the number of the same values the multiset contains.
You must implement the functions of the class such that each function works on average O(1) time complexity.

* Note: The test cases are generated such that getRandom will only be called if there is at least one item in the RandomizedCollection.

Example 1:

Input
    ["RandomizedCollection", "insert", "insert", "insert", "getRandom", "remove", "getRandom"]
    [[], [1], [1], [2], [], [1], []]
    Output
    [null, true, false, true, 2, true, 1]

    Explanation
        RandomizedCollection randomizedCollection = new RandomizedCollection();
        randomizedCollection.insert(1);   // return true since the collection does not contain 1.
                                        // Inserts 1 into the collection.
        randomizedCollection.insert(1);   // return false since the collection contains 1.
                                        // Inserts another 1 into the collection. Collection now contains [1,1].
        randomizedCollection.insert(2);   // return true since the collection does not contain 2.
                                        // Inserts 2 into the collection. Collection now contains [1,1,2].
        randomizedCollection.getRandom(); // getRandom should:
                                        // - return 1 with probability 2/3, or
                                        // - return 2 with probability 1/3.
        randomizedCollection.remove(1);   // return true since the collection contains 1.
                                        // Removes 1 from the collection. Collection now contains [1,2].
        randomizedCollection.getRandom(); // getRandom should return 1 or 2, both equally likely.


Constraints:

* -2^31 <= val <= 2^31 - 1
* At most 2 * 10^5 calls in total will be made to insert, remove, and getRandom.
* There will be at least one element in the data structure when getRandom is called.
*/

using namespace std;

#include <iostream>
#include <vector>
#include <random>
#include <unordered_set>
#include <unordered_map>

class RandomizedCollection
{
private:
    unordered_map<int, unordered_set<size_t>> positions;
    vector<int> elements;
    mt19937 gen{random_device{}()};

public:
    RandomizedCollection()
    {
    }

    bool insert(int val)
    {
        elements.push_back(val);

        pair<unordered_map<int, unordered_set<size_t>>::iterator, bool> new_value = positions.try_emplace(val);

        new_value.first->second.insert(elements.size() - 1);

        return (new_value.second);
    }

    bool remove(int val)
    {
        unordered_map<int, unordered_set<size_t>>::iterator valid = positions.find(val);

        if (valid != positions.end())
        {
            int to_delete = elements.back();
            unordered_set<size_t> &this_set = positions[to_delete];

            if (elements.back() != val)
            {
                size_t index = *valid->second.begin();

                elements[index] = to_delete;
                valid->second.erase(index);
                this_set.insert(index);
            }

            this_set.erase(elements.size() - 1);
            elements.pop_back();

            if (valid->second.empty())
                positions.erase(valid);

            return (true);
        }
        else
            return (false);
    }

    int getRandom()
    {
        uniform_int_distribution<size_t> index(0, elements.size() - 1);

        return (elements[index(gen)]);
    }

    ~RandomizedCollection()
    {
    }
};

/*
    Your RandomizedCollection object will be instantiated and called as such:
    RandomizedCollection* obj = new RandomizedCollection();
    bool param_1 = obj->insert(val);
    bool param_2 = obj->remove(val);
    int param_3 = obj->getRandom();
*/

int main()
{
    RandomizedCollection *obj = new RandomizedCollection();

    bool param_1 = obj->insert(1);                        // return true since the collection does not contain 1.
    cout << boolalpha << "param_1 = " << param_1 << endl; // Inserts 1 into the collection.

    bool param_2 = obj->insert(1);                        // return false since the collection contains 1.
    cout << boolalpha << "param_2 = " << param_2 << endl; // Inserts another 1 into the collection. Collection now contains [1,1].

    bool param_3 = obj->insert(2);                        // return true since the collection does not contain 2.
    cout << boolalpha << "param_3 = " << param_3 << endl; // Inserts 2 into the collection. Collection now contains [1,1,2].

    int param_4 = obj->getRandom();          // getRandom should:
    cout << "param_4 = " << param_4 << endl; // - return 1 with probability 2/3, or
                                             // - return 2 with probability 1/3.

    bool param_5 = obj->remove(1);                        // return true since the collection contains 1.
    cout << boolalpha << "param_5 = " << param_5 << endl; // Removes 1 from the collection. Collection now contains [1,2].

    int param_6 = obj->getRandom(); // getRandom should return 1 or 2, both equally likely.
    cout << "param_6 = " << param_6 << endl;

    delete (obj);
}
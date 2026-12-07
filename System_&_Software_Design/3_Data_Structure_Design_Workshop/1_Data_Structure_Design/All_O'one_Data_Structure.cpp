/*
Design a data structure to store the strings' count with the ability to return the strings with minimum and maximum counts.
Implement the AllOne class:

AllOne() Initializes the object of the data structure.
inc(String key) Increments the count of the string key by 1. If key does not exist in the data structure, insert it with count 1.
dec(String key) Decrements the count of the string key by 1. If the count of key is 0 after the decrement, remove it from the data structure. It is guaranteed that key exists in the data structure before the decrement.
getMaxKey() Returns one of the keys with the maximal count. If no element exists, return an empty string "".
getMinKey() Returns one of the keys with the minimum count. If no element exists, return an empty string "".
Note that each function must run in O(1) average time complexity.

Example 1:

Input
    ["AllOne", "inc", "inc", "getMaxKey", "getMinKey", "inc", "getMaxKey", "getMinKey"]
    [[], ["hello"], ["hello"], [], [], ["leet"], [], []]
    Output
    [null, null, null, "hello", "hello", null, "hello", "leet"]

    Explanation
        AllOne allOne = new AllOne();
        allOne.inc("hello");
        allOne.inc("hello");
        allOne.getMaxKey(); // return "hello"
        allOne.getMinKey(); // return "hello"
        allOne.inc("leet");
        allOne.getMaxKey(); // return "hello"
        allOne.getMinKey(); // return "leet"

Constraints:

* 1 <= key.length <= 10
* key consists of lowercase English letters.
* It is guaranteed that for each call to dec, key is existing in the data structure.
* At most 5 * 10^4 calls will be made to inc, dec, getMaxKey, and getMinKey.
*/

using namespace std;

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <list>
#include <unordered_set>

struct Node
{
    int count = 0;
    unordered_set<string> keys;

    Node(int new_count, string new_key = "") : count(new_count)
    {
        if (new_key != "")
            keys.insert(new_key);
    }

    void add_element(string new_key)
    {
        keys.insert(new_key);
    }

    friend class AllOne;
};

class AllOne
{
private:
    unordered_map<string, list<Node>::iterator> occurrences;
    list<Node> counter;

    list<Node>::iterator inc_dec(unordered_map<string, list<Node>::iterator>::iterator this_element, string key, int plus)
    {
        if (counter.empty() || this_element == occurrences.end())
        {
            if (!counter.empty() && counter.front().count == 1)
                counter.front().keys.insert(key);
            else
                counter.emplace_front(1, key);
            return (counter.begin());
        }

        list<Node>::iterator pos = counter.end();
        list<Node>::iterator curr = this_element->second;
        list<Node>::iterator next_node = next(curr);
        int increment = curr->count + plus;

        curr->keys.erase(key);

        if (plus == 1)
        {
            if (next_node != counter.end() && next_node->count == increment)
            {
                next_node->keys.insert(key);
                pos = next_node;
            }
            else
                pos = counter.emplace(next_node, Node(increment, key));
        }
        else if (increment > 0)
        {
            if (curr != counter.begin() && prev(curr)->count == increment)
            {
                prev(curr)->keys.insert(key);
                pos = prev(curr);
            }
            else
                pos = counter.emplace(curr, Node(increment, key));
        }

        if (curr->keys.empty())
            counter.erase(curr);

        return (pos);
    }

public:
    AllOne()
    {
    }

    void inc(string key)
    {
        occurrences[key] = inc_dec(occurrences.find(key), key, 1);
    }

    void dec(string key)
    {
        list<Node>::iterator valid = inc_dec(occurrences.find(key), key, -1);

        if (valid != counter.end())
            occurrences[key] = valid;
        else
            occurrences.erase(key);
    }

    string getMaxKey()
    {
        string element = "";

        if (!counter.empty())
            element = *counter.back().keys.begin();

        return (element);
    }

    string getMinKey()
    {
        string element = "";

        if (!counter.empty())
            element = *counter.front().keys.begin();

        return (element);
    }

    ~AllOne()
    {
    }
};

/*
    Your AllOne object will be instantiated and called as such :
    AllOne *obj = new AllOne();
    obj->inc(key);
    obj->dec(key);
    string param_3 = obj->getMaxKey();
    string param_4 = obj->getMinKey();
*/

int main()
{
    AllOne *obj = new AllOne();

    obj->inc("hello");
    obj->inc("hello");

    string param_1 = obj->getMaxKey();
    cout << "param_1 = " << param_1 << endl; // return "hello"

    string param_2 = obj->getMinKey();
    cout << "param_2 = " << param_2 << endl; // return "hello"

    obj->inc("leet");

    string param_3 = obj->getMaxKey();
    cout << "param_3 = " << param_3 << endl; // return "hello"

    string param_4 = obj->getMinKey();
    cout << "param_4 = " << param_4 << endl; // return "leet"

    delete (obj);
}
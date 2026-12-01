/*
Design and implement a data structure for a Least Frequently Used (LFU) cache.

Implement the LFUCache class:
* LFUCache(int capacity) Initializes the object with the capacity of the data structure.
* int get(int key) Gets the value of the key if the key exists in the cache. Otherwise, returns -1.
* void put(int key, int value) Update the value of the key if present, or inserts the key if not already present. When the cache reaches its capacity, it should invalidate and remove the least frequently used key before inserting a new item. For this problem, when there is a tie (i.e., two or more keys with the same frequency), the least recently used key would be invalidated.

To determine the least frequently used key, a use counter is maintained for each key in the cache. The key with the smallest use counter is the least frequently used key.

When a key is first inserted into the cache, its use counter is set to 1 (due to the put operation). The use counter for a key in the cache is incremented either a get or put operation is called on it.

The functions get and put must each run in O(1) average time complexity.

Example 1:

    Input
    ["LFUCache", "put", "put", "get", "put", "get", "get", "put", "get", "get", "get"]
    [[2], [1, 1], [2, 2], [1], [3, 3], [2], [3], [4, 4], [1], [3], [4]]
    Output
    [null, null, null, 1, null, -1, 3, null, -1, 3, 4]

    Explanation
        // cnt(x) = the use counter for key x
        // cache=[] will show the last used order for tiebreakers (leftmost element is  most recent)
        LFUCache lfu = new LFUCache(2);
        lfu.put(1, 1);   // cache=[1,_], cnt(1)=1
        lfu.put(2, 2);   // cache=[2,1], cnt(2)=1, cnt(1)=1
        lfu.get(1);      // return 1
                         // cache=[1,2], cnt(2)=1, cnt(1)=2
        lfu.put(3, 3);   // 2 is the LFU key because cnt(2)=1 is the smallest, invalidate 2.
                         // cache=[3,1], cnt(3)=1, cnt(1)=2
        lfu.get(2);      // return -1 (not found)
        lfu.get(3);      // return 3
                         // cache=[3,1], cnt(3)=2, cnt(1)=2
        lfu.put(4, 4);   // Both 1 and 3 have the same cnt, but 1 is LRU, invalidate 1.
                         // cache=[4,3], cnt(4)=1, cnt(3)=2
        lfu.get(1);      // return -1 (not found)
        lfu.get(3);      // return 3
                         // cache=[3,4], cnt(4)=1, cnt(3)=3
        lfu.get(4);      // return 4
                         // cache=[4,3], cnt(4)=2, cnt(3)=3

Constraints:

* 1 <= capacity <= 10^4
* 0 <= key <= 10^5
* 0 <= value <= 10^9
* At most 2 * 10^5 calls will be made to get and put.
*/

using namespace std;

#include <unordered_map>
#include <list>
#include <iostream>

class Data
{
private:
    int value;
    int counter;
    list<int>::iterator pos;

public:
    Data()
    {
    }

    Data(int _value, list<int>::iterator _pos) : value(_value), counter(1), pos(_pos)
    {
    }

    void update(int _value)
    {
        value = _value;
        counter++;
    }
    friend class LFUCache;
};

class LFUCache
{
    unordered_map<int, Data> LFU;
    unordered_map<int, list<int>> counter_key;
    size_t map_capacity = 0;
    int min_counter = 1;

public:
    LFUCache(int capacity)
    {
        map_capacity = static_cast<size_t>(capacity);
    }

    int get(int key)
    {
        if (LFU.count(key))
        {
            Data &current_Data = LFU[key];
            list<int> &current_counter = counter_key[current_Data.counter];
            list<int> &next_counter = counter_key[current_Data.counter + 1];

            if (current_counter.size() == 1 && min_counter == current_Data.counter)
                min_counter++;

            next_counter.splice(next_counter.end(), current_counter, current_Data.pos);

            if (current_counter.empty())
                counter_key.erase(current_Data.counter);

            current_Data.counter++;

            return (current_Data.value);
        }
        else
            return (-1);
    }

    void put(int key, int value)
    {
        if (LFU.count(key))
        {
            Data &cp_Data = LFU[key];
            list<int> &current_counter = counter_key[cp_Data.counter];
            list<int> &next_counter = counter_key[cp_Data.counter + 1];

            if (current_counter.size() == 1 && min_counter == cp_Data.counter)
                min_counter++;

            next_counter.splice(next_counter.end(), current_counter, cp_Data.pos);

            if (current_counter.empty())
                counter_key.erase(cp_Data.counter);

            cp_Data.update(value);
            return;
        }

        list<int> &new_element = counter_key[1];
        list<int>::iterator new_pos = new_element.insert(new_element.end(), key);

        if (LFU.size() >= map_capacity)
        {
            list<int> &to_remove = counter_key[min_counter];
            int to_erease = to_remove.front();

            to_remove.pop_front();
            LFU.erase(to_erease);
        }
        min_counter = 1;
        LFU.try_emplace(key, value, new_pos);
    }
    ~LFUCache()
    {
        LFU.clear();
        counter_key.clear();
    }
};

/*
    Your LFUCache object will be instantiated and called as such:
    LFUCache* obj = new LFUCache(capacity);
    int param_1 = obj->get(key);
    obj->put(key,value);
*/

int main()
{
    LFUCache *obj = new LFUCache(2);
    obj->put(1, 1);                         // cache=[1,_], cnt(1)=1
    obj->put(2, 2);                         // cache=[2,1], cnt(2)=1, cnt(1)=1

    int param_1 = obj->get(1);               // return 1
    cout << "param_1 = " << param_1 << endl;
                                            // cache=[1,2], cnt(2)=1, cnt(1)=2
    obj->put(3, 3);                         // 2 is the LFU key because cnt(2)=1 is the smallest, invalidate 2.
                                            // cache=[3,1], cnt(3)=1, cnt(1)=2
    int param_2 = obj->get(2);               // return -1 (not found)
    cout << "param_2 = " << param_2 << endl;

    int param_3 = obj->get(3);               // return 3
    cout << "param_3 = " << param_3 << endl;
                                            // cache=[3,1], cnt(3)=2, cnt(1)=2
    obj->put(4, 4);                         // Both 1 and 3 have the same cnt, but 1 is LRU, invalidate 1.
                                            // cache=[4,3], cnt(4)=1, cnt(3)=2
    int param_4 = obj->get(1);               // return -1 (not found)
    cout << "param_4 = " << param_4 << endl;
    
    int param_5 = obj->get(3);               // return 3
                                            // cache=[3,4], cnt(4)=1, cnt(3)=3
    cout << "param_5 = " << param_5 << endl;
    int param_6 = obj->get(4);               // return 4
                                            // cache=[4,3], cnt(4)=2, cnt(3)=3
    cout << "param_6 = " << param_6 << endl;

    delete (obj);
}
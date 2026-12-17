/*

Design your implementation of the circular queue. The circular queue is a linear data structure in which the operations are performed based on FIFO (First In First Out) principle, and the last position is connected back to the first position to make a circle. It is also called "Ring Buffer".
One of the benefits of the circular queue is that we can make use of the spaces in front of the queue. In a normal queue, once the queue becomes full, we cannot insert the next element even if there is a space in front of the queue. But using the circular queue, we can use the space to store new values.

Implement the MyCircularQueue class:

* MyCircularQueue(k) Initializes the object with the size of the queue to be k.
* int Front() Gets the front item from the queue. If the queue is empty, return -1.
* int Rear() Gets the last item from the queue. If the queue is empty, return -1.
* boolean enQueue(int value) Inserts an element into the circular queue. Return true if the operation is successful.
* boolean deQueue() Deletes an element from the circular queue. Return true if the operation is successful.
* boolean isEmpty() Checks whether the circular queue is empty or not.
* boolean isFull() Checks whether the circular queue is full or not.
* You must solve the problem without using the built-in queue data structure in your programming language.

Example 1:

Input
    ["MyCircularQueue", "enQueue", "enQueue", "enQueue", "enQueue", "Rear", "isFull", "deQueue", "enQueue", "Rear"]
    [[3], [1], [2], [3], [4], [], [], [], [4], []]
    Output
    [null, true, true, true, false, 3, true, true, true, 4]

    Explanation
        MyCircularQueue myCircularQueue = new MyCircularQueue(3);
        myCircularQueue.enQueue(1); // return True
        myCircularQueue.enQueue(2); // return True
        myCircularQueue.enQueue(3); // return True
        myCircularQueue.enQueue(4); // return False
        myCircularQueue.Rear();     // return 3
        myCircularQueue.isFull();   // return True
        myCircularQueue.deQueue();  // return True
        myCircularQueue.enQueue(4); // return True
        myCircularQueue.Rear();     // return 4

Constraints:

* 1 <= k <= 1000
* 0 <= value <= 1000
* At most 3000 calls will be made to enQueue, deQueue, Front, Rear, isEmpty, and isFull.
*/

using namespace std;

#include <iostream>
#include <vector>

class MyCircularQueue
{
private:
    vector<int> circular_queue;
    int last = -1;
    int first = 0;
    int count = 0;

public:
    MyCircularQueue(int k)
    {
        circular_queue.reserve(k);

        for (int i = 0; i < k; i++)
            circular_queue.push_back(-1);
    }

    bool enQueue(int value)
    {
        size_t new_last = (last + 1) % static_cast<int>(circular_queue.size());
        if (circular_queue[new_last] == -1)
        {
            circular_queue[new_last] = value;
            last = new_last;
            count++;
            return (true);
        }
        return (false);
    }

    bool deQueue()
    {
        if (circular_queue[first] != -1)
        {
            circular_queue[first] = -1;
            first = (first + 1) % circular_queue.size();
            count--;
            return (true);
        }
        return (false);
    }

    int Front()
    {
        return (circular_queue[first]);
    }

    int Rear()
    {
        return (last == -1 ? -1 : circular_queue[last]);
    }

    bool isEmpty()
    {
        return (count == 0 ? true : false);
    }

    bool isFull()
    {
        return (count == static_cast<int>(circular_queue.size()) ? true : false);
    }
    ~MyCircularQueue()
    {
        circular_queue.clear();
    }
};

/*
    Your MyCircularQueue object will be instantiated and called as such : MyCircularQueue *obj = new MyCircularQueue(k);
    bool param_1 = obj->enQueue(value);
    bool param_2 = obj->deQueue();
    int param_3 = obj->Front();
    int param_4 = obj->Rear();
    bool param_5 = obj->isEmpty();
    bool param_6 = obj->isFull();
*/

int main()
{
    {
        MyCircularQueue *obj = new MyCircularQueue(3);

        bool param_1 = obj->enQueue(1);
        cout << boolalpha << "param_1 = " << param_1 << endl; // return True

        bool param_2 = obj->enQueue(2);
        cout << boolalpha << "param_2 = " << param_2 << endl; // return True

        bool param_3 = obj->enQueue(3);
        cout << boolalpha << "param_3 = " << param_3 << endl; // return True

        bool param_4 = obj->enQueue(4);
        cout << boolalpha << "param_4 = " << param_4 << endl; // return False

        int param_5 = obj->Rear();
        cout << "param_5 = " << param_5 << endl; // return 3

        bool param_6 = obj->isFull();
        cout << boolalpha << "param_6 = " << param_6 << endl; // return True

        bool param_7 = obj->deQueue();
        cout << boolalpha << "param_7 = " << param_7 << endl; // return True

        bool param_8 = obj->enQueue(4);
        cout << boolalpha << "param_8 = " << param_8 << endl; // return True

        int param_9 = obj->Rear();
        cout << "param_9 = " << param_9 << endl; // return 4

        delete (obj);
    }

    {
        cout << "-----------------------------------------------------\n\n\n";
        MyCircularQueue *obj = new MyCircularQueue(1);

        bool param_1 = obj->enQueue(1);
        cout << boolalpha << "param_1 = " << param_1 << endl;

        bool param_2 = obj->enQueue(2);
        cout << boolalpha << "param_2 = " << param_2 << endl;

        delete (obj);
    }

    {
        cout << "-----------------------------------------------------\n\n\n";
        MyCircularQueue *obj = new MyCircularQueue(3);

        int param_1 = obj->Rear();
        cout << "param_1 = " << param_1 << endl;

        bool param_2 = obj->enQueue(2);
        cout << boolalpha << "param_2 = " << param_2 << endl;

        bool param_3 = obj->enQueue(3);
        cout << boolalpha << "param_3 = " << param_3 << endl;

        bool param_4 = obj->enQueue(4);
        cout << boolalpha << "param_4 = " << param_4 << endl;

        int param_5 = obj->Rear();
        cout << "param_5 = " << param_5 << endl;

        bool param_6 = obj->isFull();
        cout << boolalpha << "param_6 = " << param_6 << endl;

        bool param_7 = obj->deQueue();
        cout << boolalpha << "param_7 = " << param_7 << endl;

        bool param_8 = obj->enQueue(4);
        cout << boolalpha << "param_8 = " << param_8 << endl;

        delete (obj);
    }
}
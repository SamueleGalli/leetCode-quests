/*
You are part of a university admissions office and need to keep track of the kth highest test score from applicants in real-time. This helps to determine cut-off marks for interviews and admissions dynamically as new applicants submit their scores.
You are tasked to implement a class which, for a given integer k, maintains a stream of test scores and continuously returns the kth highest test score after a new score has been submitted. More specifically, we are looking for the kth highest score in the sorted list of all scores.

Implement the KthLargest class:

* KthLargest(int k, int[] nums) Initializes the object with the integer k and the stream of test scores nums.
* int add(int val) Adds a new test score val to the stream and returns the element representing the kth largest element in the pool of test scores so far.

Example 1:

Input:
    ["KthLargest", "add", "add", "add", "add", "add"]
    [[3, [4, 5, 8, 2]], [3], [5], [10], [9], [4]]

    Output: [null, 4, 5, 5, 8, 8]

    Explanation:
        KthLargest kthLargest = new KthLargest(3, [4, 5, 8, 2]);
        kthLargest.add(3); // return 4
        kthLargest.add(5); // return 5
        kthLargest.add(10); // return 5
        kthLargest.add(9); // return 8
        kthLargest.add(4); // return 8

Example 2:

Input:
    ["KthLargest", "add", "add", "add", "add"]
    [[4, [7, 7, 7, 7, 8, 3]], [2], [10], [9], [9]]

    Output: [null, 7, 7, 7, 8]

    Explanation:
        KthLargest kthLargest = new KthLargest(4, [7, 7, 7, 7, 8, 3]);
        kthLargest.add(2); // return 7
        kthLargest.add(10); // return 7
        kthLargest.add(9); // return 7
        kthLargest.add(9); // return 8


Constraints:

* 0 <= nums.length <= 10^4
* 1 <= k <= nums.length + 1
* -10^4 <= nums[i] <= 10^4
* -10^4 <= val <= 10^4
* At most 10^4 calls will be made to add.
*/

using namespace std;

#include <iostream>
#include <vector>
#include <queue>

class KthLargest
{
private:
    size_t kth = 0;
    priority_queue<int, vector<int>, greater<int>> kth_element;

public:
    KthLargest(int k, vector<int> &nums)
    {
        kth = static_cast<size_t>(k);
        for (size_t i = 0; i < nums.size(); i++)
        {
            kth_element.push(nums[i]);
        }
        while (kth_element.size() > kth)
            kth_element.pop();
    }

    int add(int val)
    {
        kth_element.push(val);
        if (kth_element.size() > kth)
            kth_element.pop();

        return (kth_element.top());
    }

    ~KthLargest()
    {
        while (!kth_element.empty())
            kth_element.pop();
    }
};

/*
    Your KthLargest object will be instantiated and called as such:
    KthLargest* obj = new KthLargest(k, nums);
    int param_1 = obj->add(val);
*/

int main()
{
    {
        vector<int> nums = {4, 5, 8, 2};
        KthLargest *obj = new KthLargest(3, nums);

        int param_1 = obj->add(3);
        cout << "param_1 = " << param_1 << endl;

        int param_2 = obj->add(5);
        cout << "param_2 = " << param_2 << endl;

        int param_3 = obj->add(10);
        cout << "param_3 = " << param_3 << endl;

        int param_4 = obj->add(9);
        cout << "param_4 = " << param_4 << endl;

        int param_5 = obj->add(4);
        cout << "param_5 = " << param_5 << endl;

        delete (obj);
        cout << "----------------------------------------\n";
    }
    {
        vector<int> nums = {7, 7, 7, 7, 8, 3};
        KthLargest *obj = new KthLargest(4, nums);

        int param_1 = obj->add(2);
        cout << "param_1 = " << param_1 << endl;

        int param_2 = obj->add(10);
        cout << "param_2 = " << param_2 << endl;

        int param_3 = obj->add(9);
        cout << "param_3 = " << param_3 << endl;

        int param_4 = obj->add(9);
        cout << "param_4 = " << param_4 << endl;

        delete (obj);
    }
}
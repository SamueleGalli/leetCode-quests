# Cache System Design Base

In this **Section**, I implemented classic **Cache Eviction Policies** using **Maps** for **Fast Element Lookup** and **Lists** to manage and **Organize Cache Entries**

**The Policies I Explored Are**:

- `LFU` - **Least Frequently Used**
  - **Tracks** the **Number of Accesses** for each `cache` entry using an **Access Counter**
  - When the `cache` reaches its **Maximum Capacity**, **Evicts** the **Element** with the **Lowest Access Frequency**

- `LRU` - **Least Recently Used**
  - **Tracks** the **Recency of Accesses** by maintaining the **Usage Order** of `cache` **Entries**
  - When the `cache` reaches its **Maximum Capacity**, evicts the element that was **Accessed Least Recently**.

## Structure Ued

- **Doubly Linked List** - `list<type>`
  - **Header**: `<list>`
  - See [Lists](../../Data_Structure_and_Algorithms/03_Association_Slope/README.md) for a **Detailed Explanation**
  - A **Sequence Container** implemented as a **Doubly Linked List**
  - **Automatically Manages Nodes** and their **Connections**
  - **Efficient Insertion** and **Removal** when an `iterator` to the **Position** is **Available**
  - Does **Not Support Random Access** to **Elements**

  - **Common Operations**:
    - `front()`: Returns a **Reference** to the **First Element**
    - `push_front(value)`: **Inserts** an **Element** at the **beginning**
    - `pop_front()`: **Removes** the **First Element**
    - `back()`: Returns a **Eeference** to the **Last Element**.
    - `push_back(value)`: **Inserts** an **Element** at the **End**
    - `pop_back()`: **Removes** the **Last Element**
    - `insert(pos, value)`: **Inserts** an **Element** before the **Specified Position**
    - `erase(pos)`: **Removes** the **Element** at the **Specified Position**
    - `splice(pos, oldlist, it)`: **Transfers** an **Element** from **Another LList** before the **Specified Position**, **Without Copying** or **Moving** its contents

  - _Time Complexity_:
    - _Access_: `O(n)` - Requires **Sequential Traversal** to reach an **Element**
    - _Search_: `O(n)` - Requires **Traversing The List**
    - _Insertion_: `O(1)` - When an `iterator` to the **Position** is **Available**
    - _Removal_: `O(1)` - When an `iterator` to the **Element Is Available**.

### Useful Map Operation

- See [Maps](../../Data_Structure_and_Algorithms/03_Association_Slope/README.md) for a **Detailed Explanation**

- `try_emplace(key, args...)`: **Inserts** a **New Key** and **Constructs** its **Associated Value** using the **Provided Arguments**, only if the **Key Does Not Already Exist**
- Returns a `pair<iterator, bool>` **Indicating The Element** and whether **Insertion Occurred**

- _Time Complexity_:
  - `std::map`: `O(log n)`
  - `std::unordered_map`: `O(1)` _Average_, `O(n)` _Worst-Case_

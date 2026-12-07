# Cache System Design Base

In this **Section**, I implemented classic **Cache Eviction Policies** using **Maps** for **Fast Element Lookup** and **Lists** to manage and **Organize Cache Entries**

**The Policies I Explored Are**:

- `LFU` - **Least Frequently Used**
  - **Tracks** the **Number of Accesses** for each `cache` entry using an **Access Counter**
  - When the `cache` reaches its **Maximum Capacity**, **Evicts** the **Element** with the **Lowest Access Frequency**

- `LRU` - **Least Recently Used**
  - **Tracks** the **Recency of Accesses** by maintaining the **Usage Order** of `cache` **Entries**
  - When the `cache` reaches its **Maximum Capacity**, evicts the element that was **Accessed Least Recently**

## Structure Ued

- **Doubly Linked List** - `list<type>`
  - **Header**: `<list>`
  - See [Lists](../../Data_Structure_and_Algorithms/03_Association_Slope/README.md) for a **Detailed Explanation**
  - A **Sequence Container** implemented as a **Doubly Linked List**
  - **Automatically Manages Nodes** and their **Connections**
  - **Efficient Insertion** and **Removal** when an `iterator` to the **Position** is **Available**
  - Does **Not Support Random Access** to **Elements**

  - **Common Operations**:

|             **METHOD**              | **DEFINITION**                                                                                                                                                |
| :---------------------------------: | :------------------------------------------------------------------------------------------------------------------------------------------------------------ |
|              `front()`              | Returns a **Reference** to the **First Element**                                                                                                              |
|         `push_front(value)`         | **Inserts** an **Element** at the **beginning**                                                                                                               |
|            `pop_front()`            | **Removes** the **First Element**                                                                                                                             |
|              `back()`               | Returns a **Reference** to the **Last Element**                                                                                                               |
|         `push_back(value)`          | **Inserts** an **Element** at the **End**                                                                                                                     |
|            `pop_back()`             | **Removes** the **Last Element**                                                                                                                              |
|        `insert(pos, value)`         | **Inserts** an **Element** before the **Specified Position**                                                                                                  |
|            `erase(pos)`             | **Removes** the **Element** at the **Specified Position**                                                                                                     |
| `destList.splice(pos, oldList, it)` | Transfers an **Element** from **Another List** to **This List**, placing it **Before The Specified Position**, **Without Copying** or **Moving** its contents |
|             `next(it)`              | Returns an `iterator` to the **Next Element**                                                                                                                 |
|             `prev(it)`              | Returns an `iterator` to the **Previous Element**                                                                                                             |

- _Time Complexity_:
  - _Access_: `O(n)` - Requires **Sequential Traversal** to reach an **Element**
  - _Search_: `O(n)` - Requires **Traversing The List**
  - _Insertion_: `O(1)` - When an `iterator` to the **Position** is **Available**
  - _Removal_: `O(1)` - When an `iterator` to the **Element** is **Available**
  - _Front / Back Access_: `O(1)`
  - _Front / Back Insertion and Removal_: `O(1)`
  - _Iterator Movement `next` / `prev`_: `O(1)`
  - _Single Element Splice_: `O(1)`

### Useful Emplace Operations

- **Used For**:
  - See [Maps](../../Data_Structure_and_Algorithms/03_Association_Slope/README.md) for a **Detailed Explanation**
  - See [Lists](../../Data_Structure_and_Algorithms/03_Association_Slope/README.md) for a **Detailed Explanation**

- **Method Description**:
  - `emplace`: **Constructs** an **Element** directly **Inside** the **Container** using the **Provided Arguments**, forwarding them to the **Constructor** of the **Container's Value Type**
  - The **Arguments**, **Insertion Position** and **Return Value** depend on the **Container Type**

---

- **Method Reference**:

|         **METHOD**          | **DEFINITION**                                                                                                                                             |    **STUCTURE**    |       **RETURN**       |
| :-------------------------: | :--------------------------------------------------------------------------------------------------------------------------------------------------------- | :----------------: | :--------------------: |
|   `emplace(key, args...)`   | **Constructs** a **Key-Value Pair** and **Attempts** to insert it, does **Not Overwrite** an **Existing Element** with the **Same Key**                    | `map/unorderd_map` | `pair<iterator, bool>` |
| `try_emplace(key, args...)` | **Inserts** a **New Key** and **Constructs** its associated **Value** using the **Provided Arguments**, only if the **Key** does **Not** already **Exist** | `map/unorderd_map` | `pair<iterator, bool>` |
|   `emplace(pos, args...)`   | **Constructs** an **Element** before the **Specified Position**                                                                                            |       `list`       |       `iterator`       |
|  `emplace_front(args...)`   | **Constructs** an **Element** at the **Beginning** of the **Container**                                                                                    |       `list`       |        `type &`        |
|   `emplace_back(args...)`   | **Constructs** an **Element** at the **End** of the **Container**                                                                                          |       `list`       |        `type &`        |

- **Argument Reference**:
  - `key`: The **Key** to insert in the `map` or `unordered_map`
  - `args...`: Arguments **Forwarded** to the **Constructor** of the **Container's Value Type**
  - `pos` | The **Iterator Position** before which the **Element** will be **Inserted** in the `list`

- **Return Type Reference**:
  - `pair<iterator, bool>`:
    - `iterator`: Points to the **Inserted Element** or to the **Existing Element** with the same **Key**
    - `bool`: Indicates whether the **Insertion** was **Successful**
  - `iterator`: Points to the **Inserted Element** in the `list`

- _Complexity Reference_:
  - `map`: `O(log n)`
  - `unordered_map`: `O(1)` _Average_, `O(n)` _Worst-Case_
  - `list`: `O(1)`

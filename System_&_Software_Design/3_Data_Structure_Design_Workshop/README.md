# Data Structure Design Workshop

- In this section, I document new `C++ Types` and **Components** I have **Learned**

- **Used Structure**:
  - **Pseudo-Random Number Engine**
    - **Header**: `<random>`
    - A **More Flexible** and **Customizable Alternative** to **C's** [rand](.././../Data_Structure_and_Algorithms/04_Sorting_Plateau/README.md)
    - **Generic Syntax**:

    ```cpp
      mt19937 gen{
          random_device{}()
      };

      uniform_int_distribution<int> dist(1,10);

      cout << "random number 1-10 = " << dist(gen) << endl;
    ```

    - **Random Number Generator** - `random_device`
      - Provides **Values** intended to be **Non-Deterministic**, depending on the **Available Implementation**
      - Commonly used as a **Seed Source** for **Random Number Engines**
      - `random_device{}()` - Creates a **Temporary Object** and calls `operator()` to **Generate A Value**
    - **Mersenne Twister Engine** - `mt19937`
      - A **Predefined Alias** for a **Specialization** of `mersenne_twister_engine`
      - Uses a **Seed** to **Initialize** its internal **State**
      - Generates a **Deterministic Sequence** of **Pseudo-Random Numbers**
      - Produces `32-bit` **Unsigned Integer Values**, has a **Period** of `2^19937 - 1`, and is **Not Cryptographically Secure**

    - **Uniform Integer Distribution** - `uniform_int_distribution<type> variable(start_range,end_range)`
      - Defines an **Inclusive Range**: `[start_range, end_range]`
      - Produces **Uniformly Distributed Integers** within the specified **Range**
      - Uses a **Random Engine** through `dist(gen)`

    - _Time Complexity_:
      - `dist(gen)`: `O(1)` **Amortized** per generated number
      - `random_device{}()`: **Implementation-Dependent**

  - **Iterator Navigation**
    - See [List](../1_Cache_System_Design_Base/README.md) for a **Detailed Explanation**
      - **Explored** `prev()` and `next()`:
      - `prev(iterator)`: Returns an **Iterator** to the **Previous Element**
      - `next(iterator)`: Returns an **Iterator** to the **Next Element**

    - _Time Complexity_:
    - _Iterator Movement (`next` / `prev` by one position)_: `O(1)`
    - _Iterator Movement by n Positions_: `O(n)`

---

- **Unused Structure**:
  - **Ordered Multiset** - `multiset<type>`
    - **Header**: `<set>`
    - See [Unordered Set](../../Data_Structure_and_Algorithms/05_Recursion_Maze/README.md) for an example of an **Unordered Associative Container**
    - An **Ordered Associative Container** that **Automatically** maintains **Elements** in **Sorted Order**
    - **Allows Duplicate Elements** - Equivalent Value
    - Uses a **Comparison Function** - `Compare` to determine the **Element Order**

    - **Common Operations**:
      - `insert(value)` - Inserts a new **Element**, allowing **Duplicates**
      - `find(value)` - Finds an **Element** with a specific **Value**
      - `count(value)` - Returns the **Number of Equivalent Elements**
      - `erase(value)` - Removes **All Elements** with the specified **Value**
      - `erase(iterator)` - Removes only the **Element** pointed to by the **Iterator**
      - `lower_bound(value)` - Returns an **Iterator** to the first **Element Greater Than** or **Equal** to the specified **Value**
      - `upper_bound(value)` - Returns an **Iterator** to the first **Element Strictly Greater** than the specified **Value**
      - `equal_range(value)` - Returns a `pair` of **Iterators** defining the range of all **Equivalent Elements** - `[first, last)`

    - _Time Complexity_:
      - _Search / Insertion_ - `O(log n)`
      - _Removal by Value_ - `O(log n + k)` **All Equivalent Elements**
        - `n` - **Total Number** of **Elements**
        - `k` - Number of **Equivalent Elements** - **Duplicates**
      - _Removal by Iterator_ - `O(1)` **Amortized**
      - _Clear_ - `O(n)`

  - **Ordered Multimap** - `multimap<Key, Value>`
    - **Header**: `<map>`
    - See [Maps](../../Data_Structure_and_Algorithms/03_Association_Slope/README.md) for a related **Ordered Associative Container** with **Unique Keys**
    - An **Ordered Associative Container** that stores **Key-Value Pairs**
    - **Automatically** maintains **Elements** in **Sorted Order Based** on their **Keys**
    - Allows **Duplicate Keys**, associating **Multiple Values** with the same **Key**
    - Uses a **Comparison Function** - `Compare` to determine the **Key Order**
    - Does **Not Support** `operator[]` or `at()` due to **Duplicate Keys**
    - **Common Operations**:
      - `insert({key, value})` - Inserts a **New Key-Value Pair**, allowing **Duplicate Keys**
      - `find(key)` - Finds an **Element** with the **Specified Key** and returns an **Iterator** to it, otherwise **Returns** `end()`
      - `count(key)` - Returns the **Number Of Elements** with the specified **Key**
      - `erase(key)` - **Removes All Elements** with the **Specified Key**
      - `erase(iterator)` - Removes only the **Element** pointed to by the **Iterator**
      - `equal_range(key)` - Returns a **Pair Of Iterators** defining the **Range** of **All Elements** with the **Specified Key**

    - _Time Complexity_:
      - _Search / Insertion_ - `O(log n)`
      - _Count / Removal by Key_ - `O(log n + k)`
      - _Removal by Iterator_ - `O(1) Amortized`
      - _Clear_ - `O(n)`

  - **Conditional Search Algorithm** - `find_if(first, last, predicate)`
  - **Header**: `<algorithm>`
  - Searches a **Range** for the **First Element** satisfying a **Specified Condition**
  - Uses a **Unary Predicate** - **Function** or **Lambda** returning `bool`
  - Returns an `iterator` to the **First Matching Element**, otherwise **Eeturns** `last`
  - **Time Complexity**: `O(n)` - **Linear Search**

---

- I designed a **Circular Queue** `class` with the **Following Characteristics**:
  - **Circular Queue** - **Custom FIFO Data Structure**
    - **Underlying Container**: `vector<type>`
    - A **FIFO Data Structure** that treats an `array` as a **Circular Buffer**
    - Uses `front` and `rear` to manage **Insertion** and **Removal Positions**
    - Reuses **Available Positions** by **Wrapping Indices** using the **Modulo Operator** - `%`
    - Avoids **Element Shifting** after **Removal**
    - Uses `count` to distinguish between **Empty** and **Full** States

    - **Common Operations**:
      - `enQueue(value)` - Inserts an **Element** at the **Rear**
      - `deQueue()` - Removes the **Front Element**
      - `Front()` - Returns the **First Element**
      - `Rear()` - Returns the **Last Element**
      - `isEmpty()` - Checks whether the **Queue** contains **No Elements**
      - `isFull()` - Checks whether the **Queue** has reached its **Maximum Capacity**

    - _Time Complexity_:
      - _Insertion / Removal_ - `O(1)`
      - _Front / Rear Access_ - `O(1)`
      - _isEmpty() / isFull()_ - `O(1)`

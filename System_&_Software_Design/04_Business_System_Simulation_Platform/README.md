# Business System Simulation Platform

In this **Section**, I used the already introduced **Priority Queue** to **Efficiently** retrieve the `cheapest values` and created **Data Structures** to **Simulate** classic **Business Problems**, such as **Banking Systems**, **Twitter**, and **Movie Renting Systems**

- See [Priority Queue](/Data_Structure_and_Algorithms/02_Sequence_Valley/README.md) for a **Detailed Explanation**

---

- I was also introduced to the following **Data Structures**:
  - **Tuple**
    - **Header**: `<queue>`
    - A **Generalization** of `pair`, allowing you to **Store** a **Fixed Number** of **Elements**, **Rather Than** being limited to **Two** with **Different Type**
    - **Elements** can be **Accessed** using `std::get<index>()`
    - Tuples **Support Lexicographical Comparison**, making them **Useful** when **Working** with **Ordered Containers**

    - **Main operations**:
      - `get<index>()`: **Returns** the **Element** at the **Specified Index**

    - _Time Complexity_
      - `O(1)`: **Accessing** an **Element** using `get<index>()`
      - `O(k)`: **Comparing Two Tuples**, where `k` is the **Number Of Elements** being **Compared**

    - See [pair](/Data_Structure_and_Algorithms/02_Sequence_Valley/README.md) for a **Detailed Explanation**

  - **Set**
    - **Header**: `<set>`
    - Similar to `unordered_set, but maintains its **Elements** in **Sorted Order** and **Stores** only **Unique Elements**
    - By **default**, elements are **Sorted In Ascending Order**.
    - Unlike `unordered_set`, which does **Not Guarantee** any specific iteration **Order**, set allows **Iterating** through all **Elements In Sorted Order**
    - Particularly **Useful** when elements **Need** to be **Continuously Inserted**, **Removed**, and **Retrieved** according to **Specific Sorting Criteria**
    - **Main Operations**:
      - `insert(value)`: Inserts a **New Element** with the `value`
      - `find(value)`: **Searches** for an **Element** and **Returns** an **Iterator** to it if **Found**, or `end()` **Otherwise**
      - `erase(value)`: **Removes** an **Element** with the specified `value`

    - _Time Complexity_:
      - `O(log n)`: **Insertion**, **Search**, and **Eemoval** by `value`
      - `O(1)`: **Accessing** `begin()`
      - `O(1)`: **Removing** an **Element** using an **Iterator** - _amortized_

    - See [unordered_set](/Data_Structure_and_Algorithms/05_Recursion_Maze/README.md) for a **Detailed Explanation**

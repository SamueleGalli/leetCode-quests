# Sorting Plateau

- **Binary Search**
  - **Header**: `None`
  - An efficient search algorithm for **Sorted Arrays**
  - Repeatedly **Halves** the **Search Range** by comparing the target value with the **Middle Element**, achieving `O(log n)` _time complexity_

---

- **Counting Sort** - **Merge Sort** - **Quickselect**
  - **Header**: `None`

  - **Counting Sort** - `sort`:
    - **Find** the **Maximum Value** in the array
    - **Create** a **Counting Array** of size `maximum value + 1`, where each index represents a value
    - **Count** how many times each value appears
    - **Reconstruct** the `original array` in **Sorted Order**, repeating each value according to its count

    - _Time Complexity_: `O(n + k)`
    - _Space Complexity_: `O(k)`

  - **Merge Sort** - `sort`:
    - **Recursively** divide the array into **Halves** until **Single Elements** are reached
    - **Merge** the portions back together in sorted order

    - _Time Complexity_: `O(n log n)`
    - _Space Complexity_: `O(n)`

  - **Quickselect** - `find`:
    - Select a **Pivot**
    - Partition the array by comparing elements with the **Pivot** and using `swap()` to move **Smaller Elements** to the `left` and **Larger Elements** to the `right`
    - Check the **Pivot Position** to determine which portion contains the **Target Position**
    - Continue only on that portion until the **Target Element** is found

    - _Time Complexity_:
      - _Average Case_: `O(n)`
      - _Worst Case_: `O(n²)`

---

- **Divide and Conquer**
  - A **Problem-Solving Technique** that divides a problem into smaller **Subproblems**, solves them `usually recursively` until **Base Cases** are reached, and uses their results to solve the **Original Problem**

---

## LAMBDA

- **Lambda Expression**
  - **Header**: `None`
  - **Anonymous Function** used to **Customize** existing algorithms

  - **Predicate functions** - A function that returns a `bool` value:
    - `Return true` → the condition is satisfied
    - `Return false` → the condition is not satisfied

  - **Comparator Function** - Used in sorting algorithms such as **std::sort**:
    - `Return true` → the first element should come before the second - **no Swap**
    - `Return false` → the first element should not come before the second - **Swap/Reorder**
  - The algorithm handles the **reordering** of elements

  ```cpp
  [Capture](parameters) -> return_type
  {
      body
  };

  //Ascending order
  std::sort(values.begin(), values.end(),
  [](int a, int b) -> bool
  {
      return a < b;
  });

  //Descending order
  std::sort(values.begin(), values.end(),
  [](int a, int b) -> bool
  {
      return a > b;
  });
  ```

| **Capture** | **Meaning**                                       |
| :---------- | :------------------------------------------------ |
| `[]`        | Captures nothing                                  |
| `[x]`       | Captures x by value                               |
| `[&x]`      | Captures x by reference                           |
| `[=]`       | Captures all used external variables by value     |
| `[&]`       | Captures all used external variables by reference |
| `[=, &x]`   | Captures all by value, except x by reference      |
| `[&, x]`    | Captures all by reference, except x by value      |

| **Component**    | **Meaning**                                     |
| :--------------- | :---------------------------------------------- |
| `Parameters`     | Values passed to the lambda                     |
| `-> return_type` | Optionally specifies the return type explicitly |
| `Body`           | Contains the code executed by the lambda        |

---

### Basic Function

- `sort(v.begin(), v.end())`
  - **Header**: `<algorithm>`

  - Sorts the **Elements** of `vector v` in:
    - `sort(v.begin(), v.end())`: **Ascending Order** - **Default Behavior**
    - `sort(v.begin(), v.end(), less<int>())`: **Explicit Ascending Order**
    - `sort(v.begin(), v.end(), greater<int>())`: **Descending Order**
    - `sort(v.begin(), v.end(), lambda)`: **Custom Order** using a `Lambda Expression`
  - _Time Complexity_: `O(n log n)`

---

|              **FUNCTION**              |  **LIBRARY**  | **DEFINITION**                                                                                        |         **RETURN**          | **COMPLEXITY** |
| :------------------------------------: | :-----------: | :---------------------------------------------------------------------------------------------------- | :-------------------------: | :------------: |
|            `v.reserve(size)`             |    `None`     | Reserve enough **Capacity** for the specified number of elements without changing the **vector Size** |           `void`            |    `O(n)*`     |
|             `sqrt(value)`              |   `<cmath>`   | Calculate the **Square Root** of a `value`                                                            |    `floating-point type`    |    `O(1)*`     |
|         `srand(time(nullptr))`         | `<iostream>`  | itialize the **Random Number Generator** using the **Current Time** as the `seed`                     |           `void`            |    `O(1)*`     |
|          `rand() % range + 1`          | `<iostream>`  | Generate a **Pseudo-Random Integer** in the **Range** from `1` to **Range** - Inclusive               |            `int`            |     `O(1)`     |
|              `swap(a, b)`              | `<iostream>`  | Exchange the values of two variables                                                                  |           `void`            |    `O(1)*`     |
|    `copy(first, last, destination)`    | `<algorithm>` | Copy **Elements** from a specified **Range** to a **Destination**                                     |           `void`            |     `O(n)`     |
|   `lower_bound(first, last, value)`    | `<algorithm>` | Return an **Iterator** to the **First Element Greater Than or Equal to Value**                        | `::iterator/const_iterator` |  `O(log n)*`   |
| `min_element/max_element(first, last)` | `<algorithm>` | Return an **Iterator** to the **Smallest/Larger Element** in the specified **Range**                      | `::iterator/const_iterator` |     `O(n)`     |

- **Note**
  - `reserve(size)`
    - `O(n)` when **Reallocation Occurs**, where `n` is the **Current Number Of Elements**
    - `O(1)` when the **Requested Capacity** is **Already Available**
  - `sqrt(value)`
    - `O(1)` is a **Practical Assumption** for **Built-In Numeric Types**
    - The `C++ standard` does not **Specify** a _formal time complexity_
  - `srand(time(nullptr))`
    - `O(1)` is a **Practical Assumption** - the `standard` does not **Guarantee** a _formal complexity_
  - `swap(a, b)`
    - `O(1)` for **Ordinary Objects** with `constant-time` move **Operations**
    - `O(n)` for `arrays` of `n` **Elements**
  - `lower_bound(first, last, value)`
    - `O(log n)` _comparisons_
    - **With Random Access Iterators** - `eg vector`, _total complexity_ is `O(log n)`
    - **With Forward/Bidirectional Iterators**, `iterator` **Increments** can be `O(n)`
  - `copy(first, last, destination)`
    - The **Destination** must have **Enough Space** for the **Copied Elements**
    - The **Source** and **Destination Ranges** must not **Overlap** in an **Invalid Way**
  - `rand() % range + 1`
    - `% range` can introduce **Modulo Bias**, meaning the **Generated Numbers** may **Not** have a **Perfectly Uniform Distribution**
    - **range** must be **Greater** than **Zero**

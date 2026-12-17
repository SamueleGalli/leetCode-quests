# Linear Shoal

- **Array or Vector** - `vector<type>`
  - **Header**: `<vector>`
  - A dynamic **Array** that stores elements in contiguous memory locations
  - Provides `O(1)` random access to elements using indices

  - Available operations:
    - `push_back(value)`: Insert an element at the **End** of the `vector` - _amortized Time Complexity_: `O(1)`
    - `pop_back()`: Remove the **Last Element** of the vector - _Time Complexity_ `O(1)`
    - `insert(v.begin() + pos, value)`: Insert an **Element Before** the **Specified Position** - _Time Complexity_: `O(n)`
    - `erase(v.begin() + start, v.begin() + end)`: **Removes** elements in the **Half-Open Interval** `[start, end)`, meaning `start` is **Included** and `end` is **Excluded** and **Returns** an `iterator` pointing to the **Element Immediately After** the **Erased** range or `v.end()` if **No Elements Remain** after it - _Time Complexity_: `O(n)`
  - `back()`: Accesses the **Last Element** of the vector - time _complexity_: `O(1)`

```mermaid
block-beta
    columns 6
    A["10"] B["50"] C["30"] D["60"] E["20"] F["40"]
```

---

- **Stack** - `stack<type>`
  - **Header**: `<stack>`
  - A**LIFO** - `Last-In, First-Out`: The last element added is the first one to be removed.

  - Available operations:
    - `push(value)`: Insert an **Element** at the top of the `stack` - _Time Complexity_: `O(1)`
    - `pop()`: Remove the **Top Element** of the `stack` - _Time Complexity_: `O(1)`
    - `top()`: Access the **Top Element** of the `stack` without removing it - - _Time Complexity_: `O(1)`

  - **Monotonic Stack**
    - A **Stack** maintained in a specific order:
      - **Increasing Stack**: Elements are maintained in **Increasing** order from bottom to top

      ```mermaid
      block-beta
          columns 6
          A["10"] B["20"] C["30"] D["40"] E["50"] F["60"]
      ```

      - **Decreasing Stack**: Elements are maintained in **Decreasing** order from bottom to top

      ```mermaid
      block-beta
          columns 6
          A["60"] B["50"] C["40"] D["30"] E["20"] F["10"]
      ```

    - _Time Complexity_: `O(n)` overall, each element is pushed and popped at most once
    - _Space complexity_: `O(n)` in the worst case

---

## CLASS

- **Class**
  - **Header**: `None`
  - A **User-Defined Type** that groups **Data** and **Functions** together to manage an object's state and behavior

  - It uses the following **Access Specifiers**:
    - `public`: Accessible from outside the `class`
    - `private`: Accessible only within the `class` and its `friends`
  - By **Default** is `private`

  - **Member Initialization List**
    - initialize **Class Members** directly when an object is constructed
    - Can only be used in **Constructors**

  ```cpp
    ClassName(value1, value2, ...) : member1(value1), member2(value2), ...
    {
    }
  ```

  - **Constructor**: A special member function used to initialize an `object`, with the same name as the `class` and no return type

  ```cpp
      ClassName()
      {
      }
  ```

  - **Destructor**
    - A **special member function** called when an `object` is **destroyed**, used to perform **cleanup operations**
    - It has the same name as the `class`, preceded by `~`.

  ```cpp
      ~ClassName()
      {
      }
  ```

  - **Operator Overloading**
    - Customize the **Behavior** of `operators` for **User-Defined Types**, such as `+, -, ==, etc`
    - `Operators` cannot be `overloaded` for **built-in types** alone

    - It can be:
      - **Unary Operators**: Operate on a single **Operand** - `-`, `++`, `--` ect
      - **Binary Operators**: Operate on two **Operands** - `a + a`, `b - b`, `c * c`
    - In a **Binary Operator**, `other` represents the **Other Operand** - `Right Operand`

  ```cpp
      //Unary operators
      type operator-()
      {
      }

      //Binary operators
      type operator-(type &other)
      {
      }
  ```

---

### Basic Function

|        **FUNCTION**        |      **LIBRARY**      | **DEFINITION**                                                                                                              |         **RETURN**          | **COMPLEXITY** |
| :------------------------: | :-------------------: | :-------------------------------------------------------------------------------------------------------------------------- | :-------------------------: | :------------: |
|       `stoi(value)`        |      `<string>`       | Convert a **String** to a **Integer**                                                                                       |            `int`            |     `O(n)`     |
|         `v.size()`         |        `None`         | Returns the number of elements contained in a **Container** or the number of characters in a **String**                     |          `size_t`           |     `O(1)`     |
|        `v.empty()`         |        `None`         | Checks whether a **Container** or **String** has no `elements or characters` and returns `true` if empty, otherwise `false` |           `bool`            |     `O(1)`     |
|        `abs(value)`        | `<iostream>, <cmath>` | Return the **Absolute Value** of a `number`                                                                                 |       `same as input`       |     `O(1)`     |
|        `v.begin()`         |        `None`         | Return an **Iterator** tp the **First Element**                                                                             | `::iterator/const_iterator` |     `O(1)`     |
|         `v.end()`          |        `None`         | Return an **Iterator** to the position **After** the **Last Element**                                                       | `::iterator/const_iterator` |     `O(1)`     |
| `static_cast<type>(value)` |        `None`         | Explicitly converts a **Value** from one type to **Another**                                                                |           `type`            |     `O(1)`     |

#### Extra

- **Iterator** - `container::iterator`
  - **Header** : `None`
  - An **Object** that represents a **Position** within a **Container**
  - Allows **Accessing** and **Traversing Elements** without **Needing** to know how they are **Internally Stored OrOrganized**

# wavelet_tree

# Wavelet Tree Implementation (C++)

## 📖 Overview
This repository provides an implementation of a **Wavelet Tree** in C++.  
A Wavelet Tree is a powerful data structure for answering **range queries** and **order statistics** efficiently, while supporting dynamic operations such as **push, pop, and swaps**.  

It is especially useful in problems involving:
- Frequency counting  
- Quantile (k-th smallest element) queries  
- Range queries (count numbers within a range [a, b])  
- Dynamic updates (swap adjacent, push, pop)  

---

## 🚀 Features
- **`rank(i, c)`** → Count occurrences of number `c` in the prefix `[1..i]`.  
- **`quantile(i, j, k)`** → Find the `k`-th smallest element in subarray `[i..j]`.  
- **`range(i, j, a, b)`** → Count numbers in `[a, b]` that occur in subarray `[i..j]`.  
- **`swap_pos(i)`** → Swap adjacent elements at positions `i` and `i+1`.  
- **`pushback(v)`** → Insert a new element `v` at the end.  
- **`popback()`** → Remove the last element.  

---

## 📂 File Structure
```
wavelet_tree.cpp   # Implementation and test driver
```

---

## 🛠️ Usage

### Compilation
```bash
g++ -std=c++17 wavelet_tree.cpp -o wavelet_tree
```

### Run
```bash
./wavelet_tree
```

---

## ✅ Example Output
For the provided `main()`:
```
1   # rank(11,4)
2   # rank(12,4)
10  # quantile(3,5,3)
2   # quantile(1,8,3)
5   # range(3,14,6,9)
4   # range(4,15,10,20)
1   # rank(3,1)
0   # rank(3,1) after swap
7   # range(1,11,4,15)
8   # range(1,11,4,15) after swap
2   # rank(size,10)
1   # rank(size,10) after pop
1   # rank(size,16)
2   # rank(size,16) after push
```

---

## 🧩 Example Code
```cpp
vector<int> a {4,5,1,10,7,7,2,2,6,9,16,4,9,20,10};
WaveletTree tree(a);

cout << tree.rank(11,4) << "\n";       // 1
cout << tree.quantile(1,8,3) << "\n";  // 2
cout << tree.range(3,14,6,9) << "\n";  // 5
```

---

## 📈 Complexity
- **Build:** `O(n log σ)` where `σ` = max element value.  
- **Rank:** `O(log σ)`  
- **Quantile:** `O(log σ)`  
- **Range queries:** `O(log σ)`  
- **Updates (swap, push, pop):** `O(log σ)`  

---

## 📌 Notes
- This implementation is **1-indexed** for queries.  
- For **sum queries**, you would need an augmented structure (like storing prefix sums at each node).  
- Can be extended with **pushfront/popfront** using a deque for `O(1)` operations.  

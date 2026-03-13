# Generic LRU Cache — C++

A fully **type-generic Least Recently Used (LRU) Cache** implemented in C++ using templates, achieving **O(1)** time complexity for both `get` and `put` operations.

---

## How It Works

The cache internally combines two data structures:

- **Doubly Linked List** — maintains the recency order of keys (MRU at head, LRU at tail)
- **Hash Map (`unordered_map`)** — provides O(1) key lookup to any node in the list

When the cache is full and a new key is inserted, the least recently used entry (tail of the list) is evicted automatically.

```
Cache state after put(1,"one"), put(2,"two"), get(1):

[HEAD] <-> [1:"one"] <-> [2:"two"] <-> [TAIL]
                ↑
          Most Recently Used
```

---

## Features

- **Generic / templated** — supports any key-value type combinations (`int`, `string`, custom types, etc.)
- **O(1) get & put** — constant time for all core operations
- **Automatic eviction** — LRU entry is evicted when capacity is exceeded
- **Update in-place** — putting an existing key updates value and promotes it to MRU
- **Display utility** — prints current cache state from MRU to LRU

---

## Usage

```cpp
// Integer keys, string values — capacity 2
LRUCache<int, string> cache(2);

cache.put(1, "one");
cache.put(2, "two");

cache.get(1);       // returns "one", promotes key 1 to MRU

cache.put(3, "three"); // evicts key 2 (LRU), inserts key 3

cache.display();
// Cache (MRU -> LRU):
// 3 -> three
// 1 -> one
```

```cpp
// Works with any types
LRUCache<string, int> wordCount(100);
wordCount.put("hello", 42);
```

---

## Time & Space Complexity

| Operation | Time Complexity | Notes |
|-----------|----------------|-------|
| `get(key)` | O(1) | Hash map lookup + list reorder |
| `put(key, val)` | O(1) | Hash map insert + list insert/evict |
| Space | O(capacity) | List + map both bounded by capacity |

---

## Build & Run

```bash
g++ -std=c++17 Generic_LRU_Cache.cpp -o lru_cache
./lru_cache
```

**Requirements:** C++17 or later, any standard compiler (g++, clang++, MSVC)

---

## Design Decisions

- **Sentinel head/tail nodes** eliminate edge-case checks for empty list or boundary nodes during insert/remove.
- **Template parameters** (`Key`, `Value`) allow the cache to work with any hashable key type without code duplication.
- `get()` throws `std::out_of_range` on a cache miss, matching STL conventions.

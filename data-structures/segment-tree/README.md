# Segment Tree

An object-oriented C++ segment tree template.

## Features

- Build from an array
- Range query
- Point update
- Easy to change merge logic

The default implementation is for range sum query.

## Complexity

| Operation | Complexity |
| --- | --- |
| Build | O(n) |
| Point update | O(log n) |
| Range query | O(log n) |
| Memory | O(n) |

## Change to Min or Max Query

Change the `merge` function and the neutral value.

For range minimum query:

```cpp
long long merge(long long a, long long b) {
    return min(a, b);
}
```


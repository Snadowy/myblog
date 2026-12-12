# 二分查找

给定一个升序数组和目标值 `x`，下面的实现寻找第一个值大于或等于 `x` 的位置。如果所有元素都小于 `x`，它返回数组长度。

## 维护搜索区间

设数组长度为 $n$。用半开区间 $[l,r)$ 表示尚未排除的元素位置，初始值为 $[0,n)$。每轮选择区间中点 `mid`。

- 若 `a[mid] < x`，中点及左侧都过小，令 `l = mid + 1`。
- 否则，中点已满足条件。令 `r = mid`，继续检查左侧有没有更早的答案。

循环结束时 `l == r`，左边的元素都小于 `x`，右边从 `l` 开始的元素都大于或等于 `x`。因此 `l` 就是所求的插入位置。

## C++ 实现

```cpp linenums="1"
#include <vector>

std::vector<int>::size_type lower_bound_index(const std::vector<int>& a, int x) {
    std::vector<int>::size_type left = 0;
    auto right = a.size();

    while (left < right) {
        const auto mid = left + (right - left) / 2;
        if (a[mid] < x) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}
```

!!! tip "判断目标值是否存在"
    找到位置 `i` 后，用 `i < a.size() && a[i] == x` 判断是否命中。先判断下标范围可以处理空数组和插入位置在末尾的情况。

## 复杂度

每轮将候选元素数量缩小到原来的一半或更少，因此时间复杂度为 $O(\log(n+1))$，额外空间复杂度为 $O(1)$。当 $n \ge 2$ 时，时间复杂度通常写作 $O(\log n)$。

## 测试样例

| 数组 | `x` | 返回下标 |
| --- | --- | --- |
| `[]` | `5` | `0` |
| `[2, 5, 5, 9]` | `5` | `1` |
| `[2, 5, 9]` | `7` | `2` |
| `[2, 5, 9]` | `10` | `3` |

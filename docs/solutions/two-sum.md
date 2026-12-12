# 两数之和

## 题意

给定整数数组 `nums` 和目标值 `target`，找到两个不同的下标，使对应元素之和等于目标值。如果没有符合条件的下标对，返回空结果。

例如 `nums = [2, 7, 11, 15]`，`target = 9`，可以返回 `[0, 1]`。

## 思路

遍历到下标 `i` 时，需要寻找值为 `target - nums[i]` 的元素。用哈希表保存已经经过的元素值和下标，就能直接查询差值。每轮先查询再记录，这样查到的下标总是小于 `i`。

## C++ 实现

```cpp
#include <unordered_map>
#include <vector>

std::vector<int> two_sum(const std::vector<int>& nums, int target) {
    std::unordered_map<long long, int> seen;
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        const long long complement = static_cast<long long>(target) - nums[i];
        const auto match = seen.find(complement);
        if (match != seen.end()) {
            return {match->second, i};
        }
        seen.emplace(nums[i], i);
    }
    return {};
}
```

实现假设数组长度可以用 `int` 表示。用 `long long` 计算差值，可以容纳两个 32 位整数相减的结果。

## 复杂度

哈希表单次插入和查询的平均时间为 $O(1)$，因此平均时间复杂度为 $O(n)$，额外空间复杂度为 $O(n)$。

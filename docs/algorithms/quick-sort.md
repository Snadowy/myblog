# 快速排序

快速排序用分治法对数组排序。每次选取一个基准值，把较小的元素移到左边，把较大的元素移到右边，再分别排序左右两段。

## 双指针划分

下面使用闭区间 $[l,r]$，并取中间位置的元素作为基准值 `pivot`。

1. 左指针 `i` 向右跳过小于 `pivot` 的元素，右指针 `j` 向左跳过大于 `pivot` 的元素。
2. 若 `i <= j`，交换这两个位置的元素，并把两个指针各向中间移动一格。即使两个值都等于 `pivot`，指针也会继续移动。
3. 指针交错后，左段 $[l,j]$ 的元素都不大于 `pivot`，右段 $[i,r]$ 的元素都不小于 `pivot`。分别递归处理这两段。

例如，数组 `[4, 1, 3, 2, 5]` 以 `3` 为基准。第一轮交换 `4` 和 `2`，得到 `[2, 1, 3, 4, 5]`。划分结束后，再给左段 `[2, 1]` 和右段 `[4, 5]` 排序。

## C++ 实现

```cpp linenums="1"
#include <utility>

void quick_sort(int a[], int left, int right) {
    if (left >= right) {
        return;
    }

    const int pivot = a[left + (right - left) / 2];
    int i = left;
    int j = right;

    while (i <= j) {
        while (a[i] < pivot) {
            ++i;
        }
        while (a[j] > pivot) {
            --j;
        }
        if (i <= j) {
            std::swap(a[i], a[j]);
            ++i;
            --j;
        }
    }

    quick_sort(a, left, j);
    quick_sort(a, i, right);
}
```

给长度为 `n` 的数组排序时，调用 `quick_sort(a, 0, n - 1)`。这里将 `n` 保存在 `int` 中，因此空数组对应右端点 `-1`，函数会直接返回。

## 复杂度

单次划分需要线性时间。划分大致均衡时，递归深度为 $O(\log n)$，总时间为 $O(n \log n)$。如果每次划分都只去掉常数个元素，最坏时间为 $O(n^2)$，递归栈最深可达 $O(n)$。

!!! tip "选择基准值"
    中间位置的元素可能是区间的最小值或最大值。也可以在当前区间内随机选择基准值，此时期望时间复杂度为 $O(n \log n)$。

# 字典查询（题目 8523）

给定一个查询串 $s$ 和一本有 $n$ 个单词的字典。找出所有包含 $s$ 的单词，按字典序从小到大输出，每行一个。

**“包含”要求字符连续，但可以从单词的任意位置开始。** 比如查找 `qaq` 时，`aqaq` 的最后三个字符恰好是 `qaq`，所以要输出它。`qaaq` 虽然能依次挑出 `q`、`a`、`q`，但中间必须跳过一个 `a`，所以不能选。

## 样例

输入

```text
5
qaq
qaqaq
aqaq
bqaq
qaaq
qwq
```

输出

```text
aqaq
bqaq
qaqaq
```

从第 1 位开始计数，`qaqaq` 的第 1 到 3 位、第 3 到 5 位都是 `qaq`。题目问的是哪些单词符合条件，所以这个单词只输出一行。另两个符合条件的单词分别以 `a` 和 `b` 开头，都排在以 `q` 开头的 `qaqaq` 前面。

## 第一步，用 find 筛选单词

`word.find(s)` 返回 $s$ 在 `word` 中第一次出现的起始下标，下标从 0 开始。找不到时，它返回特殊值 `string::npos`。

| 单词 | 查找 `qaq` 的返回值 | 是否保留 |
| --- | --- | --- |
| `qaqaq` | `0` | 是 |
| `aqaq` | `1` | 是 |
| `bqaq` | `1` | 是 |
| `qaaq` | `string::npos` | 否 |
| `qwq` | `string::npos` | 否 |

这里很容易写错。直接写 `if (word.find(s))` 会把下标 0 当成假，反而漏掉了 `qaqaq`，还会把表示查找失败的非零值 `string::npos` 当成真。正确的判断是 `word.find(s) != string::npos`。

每读入一个单词，只判断一次。若找到，就把它放入 `ans[k]`，再将 `k` 加一。这样即使同一个单词中有多处匹配，也只会存一次。若字典里有两行相同的单词，两行都符合条件时就都保留，题目没有要求去重。

## 第二步，只给筛选出的单词排序

题目中的字符串只含小写字母，直接使用 `string` 默认的比较规则即可。比较时从左往右找第一对不同的字符，字符较小的单词排在前面。如果一个单词是另一个的前缀，短的排在前面，例如 `qaq` 排在 `qaqaq` 前面。

读完后，数组的前 $k$ 项恰好保存了所有符合条件的单词。`sort(ans, ans + k)` 只改变这 $k$ 项的顺序，逐行输出就得到了题目要求的结果。若 $k=0$，排序区间为空，输出循环也不会执行。

## C++17 代码

[下载完整源码](8523-dictionary.cpp)

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

string ans[100005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k = 0;
    string s, word;
    cin >> n >> s;
    for (int i = 0; i < n; ++i) {
        cin >> word;
        if (word.find(s) != string::npos)
            ans[k++] = word;
    }

    sort(ans, ans + k);
    for (int i = 0; i < k; ++i)
        cout << ans[i] << '\n';
    return 0;
}
```

## 复杂度

设字典中所有单词的总长度为 $L$，查询串长度为 $m$，最长单词长度为 $W$，符合条件的单词有 $k$ 个。

- **筛选**。按朴素匹配估算，每个起点最多比较 $m$ 个字符，时间为 $O(Lm)$。本题 $L\le 10^6$，$m\le 100$，直接用 `find` 即可。
- **排序**。排序需要 $O(k\log k)$ 次字符串比较，每次最多比较 $W\le 100$ 个字符，最坏时间为 $O(Wk\log k)$。
- **空间**。全局数组预留了 $10^5+5$ 个字符串对象，保存的字符总数不超过 $L$。按题目上限估算，空间为 $O(n+L)$。

# 栈与队列

## 栈

栈按后进先出（LIFO）的顺序取出元素。匹配括号时，可以把尚未匹配的左括号压入栈，遇到右括号时检查栈顶。

```cpp
#include <stack>

bool balanced(const char* text) {
    std::stack<char> open;
    for (const char* p = text; *p != '\0'; ++p) {
        if (*p == '(') {
            open.push(*p);
        } else if (*p == ')') {
            if (open.empty()) return false;
            open.pop();
        }
    }
    return open.empty();
}
```

## 队列

队列按先进先出（FIFO）的顺序取出元素。广度优先搜索可以用队列存储已发现、等待访问的节点。

```cpp
#include <queue>

std::queue<int> pending;
pending.push(1);
pending.push(2);

const int first = pending.front();  // 1
pending.pop();
```

## 操作对照

| 操作 | `std::stack` | `std::queue` |
| --- | --- | --- |
| 添加元素 | `push` | `push` |
| 读取下一项 | `top` | `front` |
| 移除下一项 | `pop` | `pop` |
| 检查是否为空 | `empty` | `empty` |

!!! warning "访问前先检查"
    调用 `top()`、`front()` 或 `pop()` 之前，确保容器中还有元素。

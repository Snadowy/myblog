# 写作指南

## 添加一篇文章

1. 在 `docs/` 中选择栏目。算法文章放在 `docs/algorithms/`，数据结构放在 `docs/data-structures/`，题解放在 `docs/solutions/`。
2. 用 UTF-8 创建 Markdown 文件，例如 `docs/algorithms/prefix-sum.md`。用 `# 前缀和` 写文章标题，用 `##` 和 `###` 划分章节，右侧目录会根据这些章节生成。
3. 在 `mkdocs.yml` 的 `nav` 中添加 `- 前缀和: algorithms/prefix-sum.md`。路径从 `docs/` 开始计算，与同栏目内的文章条目保持相同缩进。
4. 用 `python -m mkdocs serve` 预览。提交并推送到 GitHub 的 `main` 分支后，发布工作流会构建网站。

也可以在 GitHub 仓库里用 **Add file → Create new file** 创建文章，再编辑 `mkdocs.yml`。网站发布后，文章右上角的编辑图标会打开对应的 GitHub 文件。使用 Pull Request 时，合并到 `main` 后会触发发布。

## 常用 Markdown

````markdown title="文章示例"
# 前缀和

## 定义

用 $S_i$ 表示第 $i$ 项前缀和。

$$
S_i = \sum_{k=1}^{i} a_k
$$

## C++ 实现

```cpp
prefix[i + 1] = prefix[i] + a[i];
```

!!! tip "下标约定"
    先定义 `prefix[0] = 0`。

## 相关阅读

- [时间复杂度](complexity.md)
````

## 链接和图片

- 文章之间用相对路径链接。例如，`docs/algorithms/prefix-sum.md` 可用 `[栈与队列](../data-structures/stack-and-queue.md)` 链接到另一个栏目。
- 把图片放进 `docs/assets/`。从 `docs/algorithms/` 的文章插入图片时，可以写 `![前缀和示意图](../assets/prefix-sum.png)`。
- 发布前，用 `python -m mkdocs build --strict` 检查配置、页面链接和标题锚点。

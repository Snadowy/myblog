# 算法笔记

用 MkDocs 和 Material 搭建的中文算法 Wiki。站点参考 [OI Wiki](https://oi-wiki.org/) 的顶部分区、左侧文章导航与右侧目录。首页、栏目名和示例文章都可以直接修改。

数学公式使用项目内置的 KaTeX 0.19.1，和网站一起发布。[KaTeX 许可证](docs/assets/katex/LICENSE)

## 在 Windows 本地预览

先准备 Git 和 [Python 3.12](https://www.python.org/downloads/)（安装时勾选 **Add python.exe to PATH**）。然后在 PowerShell 中运行下面的命令。

```powershell
cd D:\myblog
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
.\.venv\Scripts\python.exe -m mkdocs serve
```

打开 [http://127.0.0.1:8000/](http://127.0.0.1:8000/)。修改文章并保存后，预览会自动刷新。按 `Ctrl+C` 停止预览。下次预览可以直接运行最后一条命令。

要生成静态文件并检查链接，运行下面的命令。

```powershell
.\.venv\Scripts\python.exe -m mkdocs build --strict
```

生成的网页在 `site/` 下。

## 发布到 GitHub Pages

1. 在 GitHub 新建一个 **Public** 空仓库，例如 `myblog`。在创建页把 README、`.gitignore` 和许可证留空。
2. 在 `D:\myblog` 打开 PowerShell，把下面 URL 中的 `YOUR-USERNAME` 和 `myblog` 换成你的 GitHub 用户名和仓库名，再执行。

   ```powershell
   git init -b main
   git add .
   git commit -m "Initialize MkDocs site"
   git remote add origin https://github.com/YOUR-USERNAME/myblog.git
   git push -u origin main
   ```

3. 打开该仓库的 **Settings → Pages**，在 **Build and deployment → Source** 选择 **GitHub Actions**。
4. 打开 **Actions → Deploy MkDocs to GitHub Pages → Run workflow**，选择 `main` 并运行。首次推送早于 Pages 设置时，第一次自动运行可能失败，启用 Pages 后按这一步重新运行即可。
5. 部署成功后，可在 **Settings → Pages** 找到网址。普通项目仓库的地址形如 `https://YOUR-USERNAME.github.io/myblog/`。如果仓库名是 `YOUR-USERNAME.github.io`，站点地址就是 `https://YOUR-USERNAME.github.io/`。

之后推送或合并到 `main` 就会自动更新站点。工作流会读取 GitHub Pages 提供的站点地址，并给文章加上 GitHub 编辑入口。[GitHub Pages 官方文档](https://docs.github.com/en/pages/getting-started-with-github-pages/using-custom-workflows-with-github-pages)

## 写文章

下面以新增《前缀和》为例。

1. 创建 `docs/algorithms/prefix-sum.md`，首行写 `# 前缀和`，接着用 `## 定义`、`## 实现` 等小标题组织正文。
2. 在 [mkdocs.yml](mkdocs.yml) 的 `nav` 下找到「算法基础」，在「二分查找」后面添加一行 `- 前缀和: algorithms/prefix-sum.md`，保持相同缩进。
3. 启动本地预览，检查文章、导航和图片；提交并推送到 `main` 就会发布。

也可以在 GitHub 网页上创建 Markdown 文件并编辑 `mkdocs.yml`，或从已发布的文章右上角点击编辑图标。站内的[写作指南](docs/writing.md)有代码块、公式、提示框和相对链接的完整示例。

## 常用修改位置

| 要改什么 | 文件 |
| --- | --- |
| 站名、站点描述、栏目及文章顺序 | [mkdocs.yml](mkdocs.yml) |
| 首页内容 | [docs/index.md](docs/index.md) |
| 写作示例 | [docs/writing.md](docs/writing.md) |
| 颜色与布局 | [docs/stylesheets/wiki.css](docs/stylesheets/wiki.css) |
| GitHub Pages 发布流程 | [.github/workflows/pages.yml](.github/workflows/pages.yml) |

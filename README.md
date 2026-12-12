# 算法笔记

用 MkDocs 和 Material 搭建的中文算法 Wiki。数学公式使用项目内置的 KaTeX 0.19.1。[KaTeX 许可证](docs/assets/katex/LICENSE)

## 在 Windows 本地预览

先准备 Git 和 [Python 3.12](https://www.python.org/downloads/)。首次配置时，在 PowerShell 中运行：

```powershell
cd D:\myblog
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
```

在仓库目录运行以下命令，打开 [http://127.0.0.1:8000/](http://127.0.0.1:8000/) 预览。保存文章后页面会自动刷新。按 `Ctrl+C` 停止。

```powershell
.\.venv\Scripts\python.exe -m mkdocs serve
```

用严格模式检查导航和链接，并生成 `site/`：

```powershell
.\.venv\Scripts\python.exe -m mkdocs build --strict
```

## 发布到 GitHub Pages

1. 打开 GitHub 仓库的 **Settings → Pages**，在 **Build and deployment → Source** 选择 **GitHub Actions**。
2. 在仓库根目录提交更改并推送到 `main`。例如，发布清空文章后的站点：

   ```powershell
   git add -A -- docs mkdocs.yml README.md
   git commit -m "Remove existing articles"
   git push origin main
   ```

3. 在仓库的 **Actions** 页面打开 **Deploy MkDocs to GitHub Pages** 查看进度。推送先于 Pages 配置完成时，可在该工作流中点 **Run workflow**，选择 `main` 后手动运行。
4. 部署成功后，从 **Settings → Pages** 打开站点。[GitHub Pages 官方文档](https://docs.github.com/en/pages/getting-started-with-github-pages/using-custom-workflows-with-github-pages)

## 新建文章并发布

1. 在 `docs/` 下创建 Markdown 文件。比如先创建 `docs/algorithms/`，再在里面保存 `prefix-sum.md`。文件用 UTF-8 编码，首行写 `# 前缀和`，在下方写正文。
2. 编辑 [mkdocs.yml](mkdocs.yml) 中的 `nav`。下面是新增第一篇算法文章后的示例。文章路径相对于 `docs/`。

   ```yaml
   nav:
     - 首页: index.md
     - 算法基础:
         - 前缀和: algorithms/prefix-sum.md
   ```

3. 本地预览或运行严格构建，随后提交文章和导航配置。

   ```powershell
   .\.venv\Scripts\python.exe -m mkdocs build --strict
   git add -- docs/algorithms/prefix-sum.md mkdocs.yml
   git commit -m "Add prefix sum article"
   git push origin main
   ```

4. 等 **Actions → Deploy MkDocs to GitHub Pages** 运行成功，然后从站点导航打开新文章。

## 常用修改位置

| 要改什么 | 文件 |
| --- | --- |
| 站名、站点描述、栏目及文章顺序 | [mkdocs.yml](mkdocs.yml) |
| 首页内容 | [docs/index.md](docs/index.md) |
| 颜色与布局 | [docs/stylesheets/wiki.css](docs/stylesheets/wiki.css) |
| GitHub Pages 发布流程 | [.github/workflows/pages.yml](.github/workflows/pages.yml) |

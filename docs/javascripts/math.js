for (const element of document.querySelectorAll(".arithmatex")) {
  const source = element.textContent.trim();
  window.katex.render(source.slice(2, -2), element, {
    displayMode: source.startsWith("\\["),
    throwOnError: false,
  });
}

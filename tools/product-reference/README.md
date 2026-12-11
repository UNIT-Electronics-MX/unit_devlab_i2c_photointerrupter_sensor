# UE0174 Product Reference Source

The chapter order comes from `book.yml`. The manual uses the DevLab product reference template and the UE0174 schematic and board views in `hardware/`. Firmware commands and board-level ratings require the corresponding UE0174 specifications.

## Build

Run from the repository root with Pandoc and WeasyPrint or a supported Chrome/Chromium installation.

```bash
tools/product-reference/build.sh
bash .github/scripts/build_docs.sh
```

The reference builder writes Markdown, DOCX, HTML and PDF to `build/product-reference/` by default. The documentation builder copies the PDF and DOCX to `docs/hardware/` alongside the hardware resources.

The BOM and Gerber package in [assets/technical](assets/technical/) are technical inputs for documentation.

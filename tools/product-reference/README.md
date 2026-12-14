# DevLab I2C Photointerrupter Sensor Product Reference Source

MPN **UE0174**

The chapters in `chapters/` are assembled in the order specified by `book.yml`.
They use the UE0174 schematic and board views in `hardware/`. The BOM and Gerber
package in [assets/technical](assets/technical/) are technical references for the
component and mechanical sections.

Run from the repository root with Pandoc and WeasyPrint or a supported Chrome/Chromium installation.

```bash
./tools/product-reference/build.sh
```

The builder writes Markdown, DOCX, HTML and PDF to `build/product-reference/`
by default. Pass an output directory as the first argument to change the location.
GitHub Actions publishes the PDF and DOCX alongside the hardware downloads.

## Figure Sizes

Use chapter image widths of up to 4.25 in for board views, 6.2 in for technical
drawings, 5.4 in for pinouts, 6 in for diagrams, 5.8 in for connection guides
and 2.6 in for software screenshots. Preserve the original aspect ratio.

## Chapter Pagination

Let subsections flow across pages. Reserve explicit breaks for chapters and
figures that require a full page.

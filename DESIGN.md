# Qavsi Icons contract

Core is design-system independent. Size and color are explicit caller inputs;
there are no semantic colors, typography tokens, theme selection or selected
state decisions. AppIcon(name,source,size,color,filled,weight,appearance) routes exact
package:icon names. AppIcon and glyph renderers are decorative to accessibility.
Controls own accessible names and user input.

Material owns its catalog, font axes, and render fallback; applications package the fonts.
FILL0/1 is driven by the caller/style filled state; weight400, optical-size24,
grade0 and CurveRendering are Material defaults. Software falls back to
QtRendering. Exact metadata lookup returns a codepoint, never a ligature string
for a misspelled name. Color including transparent remains caller-owned.

Unknown package/glyph emits at most one warning per name/engine and uses an
explicit source fallback or a simple missing mark. Native local/qrc image tint
uses public QIcon/QPainter/QQuickPaintedItem::Image on RHI and software; no
private Qt Quick implementation types or shaders are needed. Relative URLs
resolve through the AppIcon caller's QQmlContext, not the helper module or process
working directory. Remote sources
are outside this bridge's current contract.

Phosphor owns its catalog and three upstream static fonts: regular, fill and
bold. One catalog serves all three, because their names and codepoints are
identical. The caller's filled state selects fill, and a weight of
Font.DemiBold or more selects bold; fill wins, since upstream has no
filled bold style. There are no axes, so no instances are generated and source
bytes are unchanged. Applications call
`qavsi_icons_add_phosphor_fonts(target ICONS names... [BOLD])` or use `ALL`.
Without BOLD, a bold request draws the regular icon with one warning per name.

Provider registration is engine-local via the standard QQmlEngine plugin
lifecycle, never a process-global QObject registry. Identical registration is
idempotent; a namespace collision or qt/image override fails. Late imports
notify existing icons after provider module initialization. Each optional provider
is excluded completely from a Core-only build/install, including font assets.
The only process-global state is Qt's immutable bundled font registration.

Verification must cover exact name and missing fallback, full metadata, FILL
axes and pixel shape, explicit tint/transparent, software renderer, separate
engines, late provider imports, registration conflict, source/installed and
relocated package consumption. This first slice does not include SF/FA or a
general remote-image loader, icon aliases, FILL animation or icon theme API.

Appearance is an opaque provider-specific value: a QtObject supports live property
bindings; replace a plain JS map as a whole to notify changes. Core declares
only what several icon sets share: size, color, filled and weight (a Font.Weight).
Each provider maps a shared property to its nearest style, and names are never
translated between sets. Anything one set alone understands, such as grade, stays
in appearance; a Material appearance.weight wins over weight. Material validates finite numeric axis values and bounds.

Native fallback retains one tinted QImage, rasterized in GUI-thread polish.
Render-thread paint only reads that image. Source/name/color/geometry/window/DPR
changes invalidate it; the CPU raster is bounded to 4096 device pixels per edge.
The official Rounded2.978 font/catalog is pinned to Google10ecc147,4304 names;
all 4004 unique codepoints map to nonzero font glyphs. Source bytes are unchanged.
A zero or non-finite icon size collapses the font glyph; it never selects QFont's
implicit default size. Invalid appearance values use the provider defaults.

Default wght400/opsz24/GRAD0 FILL0/1 use full-catalog static instances of that
same pinned font, with overlapping contours removed and unique family names.
This avoids cracks in Qt 6.12 Metal text rendering without changing CurveRendering
or its software QtRendering fallback. Fractional FILL and custom axes use the original variable font when packaged. Core/package routing and caller appearance remain
unchanged. Applications choose the embedded assets.
Non-default weights come from the variable font, not from extra static instances.
Measured at 20 px with the software backend, Qt 6.8.3 and 6.12.0 on Linux
(FreeType) render the variable font with every inner contour, identical to the
static instance at wght400 and to a baked wght350 instance. Only Qt's macOS
CoreText engine drops small inner contours of the variable font at small sizes,
so the defect is in that engine, not the font; macOS previews use
`-platform cocoa:fontengine=freetype`. Extra static weights would add assets and a
build-time skia-pathops dependency to work around a desktop-only Qt defect.
`fonts/instances.json` records hashes, axes, tools and verified catalog coverage;
`tools/generate-material-instances.py` is offline asset preparation, not a build
or runtime dependency.


Applications call `qavsi_icons_add_material_fonts(target ICONS names... [VARIABLE])`
or use `ALL` in place of `ICONS`. Both static instances are always added;
`VARIABLE` additionally packages the variable font. ICONS generates font subsets
at build time using Python 3 and fontTools and drops GSUB; ALL copies unchanged
fonts without Python. Unknown names and keywords fail at configure time. The
provider embeds the complete catalog and filters it against the packaged outline
font's cmap, so missing subset glyphs take the normal missing-icon path. No font
resources means the missing mark and one warning per name. Without VARIABLE,
fractional FILL rounds to an endpoint and other axes default to 400/0/24 with
one warning per name. Font assets and helper scripts are installed for relocated
find_package consumers; see README for source and installed examples.

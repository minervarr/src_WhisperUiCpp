#include "gui/fonts.h"

#include "font_assets.hh"   // VfeAssets: canvas AssetReader -> vfe::AssetReader
#include "raster_font.hh"   // RasterFont: the Sharp text path
#include "renderer.hh"
#include "text_atlas.hh"    // vce::uploadTextAtlas
#include "text_canvas.hh"   // TextCanvas::of

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace gui {

namespace {

RasterFont g_font;

constexpr const char * kFontRegular = "fonts/NewCM10-Book.otf";

} // namespace

bool init_fonts(AssetReader & assets)
{
    if (g_font.valid()) return true;

    // The font engine has its own asset seam; wrap the canvas reader in place.
    VfeAssets fontAssets(assets);
    if (!g_font.open(fontAssets, kFontRegular)) {
        std::fprintf(stderr, "[!] could not open font %s\n", kFontRegular);
        return false;
    }

    // Printable ASCII, Spanish letters and the punctuation the UI uses, at one
    // nominal size, so the atlas is non-empty before the first frame. Every
    // other size/glyph is baked by Renderer::draw() on demand.
    std::vector<uint32_t> cps;
    for (uint32_t c = 32; c < 127; ++c) cps.push_back(c);
    for (uint32_t c : {0xE1u, 0xE9u, 0xEDu, 0xF3u, 0xFAu, 0xFCu, 0xF1u,
                       0xC1u, 0xC9u, 0xCDu, 0xD3u, 0xDAu, 0xD1u, 0xBFu, 0xA1u,
                       0x2014u, 0x2026u})
        cps.push_back(c);
    (void) g_font.ensureGlyphs(cps, {16});
    return true;
}

void upload_text(Renderer & r)
{
    if (!g_font.valid()) return;
    // Non-const overload: draw() bakes any missing size/glyph by itself.
    vce::uploadTextAtlas(r, g_font);
}

Canvas make_canvas(std::vector<float> & curves, std::vector<float> & text_quads,
                   uint32_t w, uint32_t h)
{
    curves.clear();
    text_quads.clear();
    Canvas c(curves, w, h, 0, 0, 0, 0);
    if (g_font.valid()) TextCanvas::of(c).useTextAtlas(&g_font, &text_quads);
    return c;
}

} // namespace gui

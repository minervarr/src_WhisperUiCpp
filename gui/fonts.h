#pragma once
// Shared font setup for the GUI: open the Sharp RasterFont once, upload its
// atlas per-Renderer, and build a Canvas wired to it. Used by the live app
// (app.cpp) and the headless UI-capture tool, so the "which font, wired how"
// decision lives in exactly one place.
//
// Text path: Sharp (RasterFont, one bake per size). The UI never rotates or
// scales text, so MTSDF is not needed. Missing sizes/glyphs are baked by the
// Renderer itself on the next draw(); the host only has to draw one more
// frame when Renderer::takeTextAtlasBaked() says so.

#include <cstdint>
#include <vector>

#include "canvas.hh"

class AssetReader;
class Renderer;

namespace gui {

// Open the font and pre-bake printable ASCII + Spanish letters at a nominal
// size (CPU only, no GPU work). Returns false if the font could not be opened.
bool init_fonts(AssetReader & assets);

// Upload the font atlas into a Renderer. Call once per Renderer after
// init_fonts() (and again when the Renderer is recreated).
void upload_text(Renderer & r);

// Construct a Canvas over `curves`/`text_quads` (text_quads is cleared) at
// w x h, wired to the font if it loaded. The caller then draws and passes the
// buffers to Renderer::draw(curves, 0, {}, {}, text_quads).
Canvas make_canvas(std::vector<float> & curves, std::vector<float> & text_quads,
                   uint32_t w, uint32_t h);

} // namespace gui

#include "pch.h"
#include "DefinitiveTheme.h"
#include "TTextBox.h"
#include "control.h"
#include "fullscrn.h"
#include "loader.h"
#include "maths.h"
#include "pb.h"
#include "render.h"
#include "timer.h"
#include "translations.h"

// Stand in only for the table, bitmap and timer boundaries of the real TTextBox.
// The fixture populates a box without loading a DAT and checks the draw output from ImGui itself.
TPinballComponent::TPinballComponent(TPinballTable*, int, bool)
{
}
TPinballComponent::~TPinballComponent() = default;
int TPinballComponent::Message(MessageCode, float)
{
	std::abort();
}
void TPinballComponent::port_draw()
{
	std::abort();
}
vector2 TPinballComponent::get_coordinates()
{
	std::abort();
}
void TPinballComponent::KeepMessageFieldPerPlayer(MessageCode, float)
{
	std::abort();
}

bool pb::FullTiltMode;
int pb::time_ticks;
Tables pb::Table = Tables::SpaceCadet3DPB;
ImU32 pb::TextBoxColor = IM_COL32_WHITE;
gdrv_bitmap8 *render::vscreen = nullptr, *render::background_bitmap = nullptr;
score_msg_font_type *score::msg_fontp = nullptr, *score::msg_font2p = nullptr;

int16_t* loader::query_iattribute(int, int, int*)
{
	std::abort();
}
int fullscrn::GetResolution()
{
	std::abort();
}
SDL_Rect fullscrn::GetScreenRectFromPinballRect(SDL_Rect rect)
{
	return rect;
}
float fullscrn::GetScreenToPinballRatio()
{
	return 1;
}
int timer::kill(int)
{
	std::abort();
}
int timer::set(float, void*, void (*)(int, void*))
{
	std::abort();
}
void control::handler(MessageCode, TPinballComponent*)
{
	std::abort();
}
void gdrv::fill_bitmap(gdrv_bitmap8*, int, int, int, int, uint8_t)
{
	std::abort();
}
void gdrv::copy_bitmap(gdrv_bitmap8*, int, int, int, int, gdrv_bitmap8*, int, int)
{
	std::abort();
}
void gdrv::copy_bitmap_w_transparency(gdrv_bitmap8*, int, int, int, int, gdrv_bitmap8*, int, int)
{
	std::abort();
}

#ifdef _WIN32
#include <filesystem>
FILE* fopenu(const char* path, const char*)
{
	return _wfopen(std::filesystem::u8path(path).c_str(), L"rb");
}
#endif

namespace
{
	int Failures = 0;

	void Check(bool condition, const char* message)
	{
		if (!condition)
		{
			fprintf(stderr, "FAIL: %s\n", message);
			++Failures;
		}
	}

	struct Context
	{
		Context()
		{
			ImGui::CreateContext();
			ImGui::GetIO().IniFilename = nullptr;
			ImGui::GetIO().DisplaySize = {640, 480};
			ImGui::GetIO().BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
			ImGui::GetStyle().FontSizeBase = 13;
		}
		~Context()
		{
			ImGui::DestroyContext();
		}
	};

	ImVector<ImDrawVert> DrawBox(bool fullTilt, bool overlay, const char* text)
	{
		pb::FullTiltMode = fullTilt;
		TTextBox box(nullptr, 0);
		box.OffsetX = 40;
		box.OffsetY = 60;
		box.Width = 76;
		box.Height = 100;
		if (overlay)
			box.Overlay = text;
		else
			box.CurrentMessage = new TTextBoxMessage(text, -1, false);
		ImGui::NewFrame();
		box.DrawImGui();
		ImGui::Render();
		char name[64];
		snprintf(name, sizeof(name), "TTextBox_%p", static_cast<void*>(&box));
		auto window = ImGui::FindWindowByName(name);
		return window ? window->DrawList->VtxBuffer : ImVector<ImDrawVert>{};
	}

	void TestTextBoxes()
	{
		Context context;
		auto font = ImGui::GetIO().Fonts->AddFontDefaultBitmap();
		auto glyph = font->GetFontBaked(13)->FindGlyphNoFallback('M');
		Check(glyph && glyph->AdvanceX == 7, "expected the fixture's 7-pixel monospaced character");
		if (!glyph)
			return;
		const float x0 = glyph->X0, y0 = glyph->Y0;

		const char* text = "MMMM MM MMMM\r\n\nMM"; // Width 60 after padding; 7, 4, 0, 2 character columns
		for (bool overlay : {false, true})
		{
			auto vertices = DrawBox(true, overlay, text);
			Check(vertices.Size == 48, "Full Tilt renders all 12 glyphs, preserving wrap and explicit blank line");
			if (vertices.Size == 48)
			{
				Check(vertices[0].pos.x == 53 + x0 && vertices[0].pos.y == 68 + y0,
					  "Full Tilt horizontally centers the first line at the original top edge");
				Check(vertices[24].pos.x == 64 + x0 && vertices[24].pos.y == 81 + y0,
					  "Full Tilt horizontally centers the shorter wrapped line independently");
				Check(vertices[40].pos.x == 71 + x0 && vertices[40].pos.y == 107 + y0,
					  "Full Tilt preserves a blank line between non-empty rows");
			}
		}
		auto vertices = DrawBox(false, false, text);
		Check(vertices.Size == 48 && vertices[0].pos.x == 48 + x0 && vertices[0].pos.y == 68 + y0,
			  "3D Pinball keeps the original top-left padding");
	}

	void TestDefaultFonts(float dpiScale)
	{
		Context context;
		ImGui::GetStyle().FontScaleDpi = dpiScale;
		auto fontSize = 13 * dpiScale;
		auto atlas = ImGui::GetIO().Fonts;
		auto classic = atlas->AddFontDefault(); // Same setup as ApplyEditionLook, before the first frame.
		auto original = *classic->GetFontBaked(fontSize)->FindGlyphNoFallback('A');
		DefinitiveTheme::AddFonts(atlas, {});
		Check(ImGui::GetDefaultFont() == classic, "Classic still selects the original ImGui default font");
		auto baked = classic->GetFontBaked(fontSize);
		auto latin = baked->FindGlyphNoFallback('A');
		Check(latin && latin->SourceIdx == original.SourceIdx && latin->AdvanceX == original.AdvanceX &&
				  latin->X0 == original.X0 && latin->Y0 == original.Y0 && latin->X1 == original.X1 &&
				  latin->Y1 == original.Y1,
			  "Classic's existing Latin glyphs retain their original source and metrics");
		Check(baked->FindGlyphNoFallback(0x0416), "Classic resolves Cyrillic U+0416");
		Check(baked->FindGlyphNoFallback(0x03A9), "Classic resolves Greek U+03A9");
		Check(baked->FindGlyphNoFallback(0x05E9), "Classic resolves Hebrew U+05E9");
		Check(baked->FindGlyphNoFallback(0x0634), "Classic resolves Arabic U+0634");
		Check(DefinitiveTheme::TextFont() != classic &&
				  DefinitiveTheme::TextFont()->GetFontBaked(13)->FindGlyphNoFallback(0x03A9),
			  "Definitive still has its separate Greek-enabled text font");
	}

	void TestCustomFont(const char* path)
	{
		Context context;
		auto atlas = ImGui::GetIO().Fonts;
		auto custom = atlas->AddFontFromFileTTF(path, 13);
		Check(custom != nullptr, "test custom font loads");
		if (!custom)
			return;
		DefinitiveTheme::AddFonts(atlas, path);
		Check(ImGui::GetDefaultFont() == custom && custom->Sources.Size == 1 &&
				  !custom->GetFontBaked(13)->FindGlyphNoFallback(0x03A9),
			  "Classic's explicit font remains unmodified, even if it lacks a glyph");
	}

	void TestSystemFont(const char* language, ImWchar glyph)
	{
		Context context;
		translations::SetCurrentLanguage(language);
		auto atlas = ImGui::GetIO().Fonts;
		auto classic = atlas->AddFontDefault();
		DefinitiveTheme::AddFonts(atlas, {});
		Check(classic->GetFontBaked(13)->FindGlyphNoFallback(glyph), language);
	}
} // namespace

int main(int argc, char** argv)
{
	if (argc != 2 && (argc != 3 || strcmp(argv[2], "--system-cjk") != 0))
	{
		fprintf(stderr, "usage: text-harness path/to/Exo2-Regular.ttf [--system-cjk]\n");
		return 2;
	}
	TestTextBoxes();
	TestDefaultFonts(1);
	TestDefaultFonts(2); // AddFontDefault switches to the scalable face at higher DPI.
	TestCustomFont(argv[1]);
	if (argc == 3)
	{
		// Opt in on a host with these optional fonts; package-free builds need not have them.
		TestSystemFont("ja", 0x65E5);    // 日
		TestSystemFont("ko", 0xAC00);    // 가
		TestSystemFont("zh_CN", 0x6C49); // 汉
		TestSystemFont("zh_TW", 0x6F22); // 漢
	}
	if (!Failures)
		puts("Text box and font checks passed");
	return Failures ? 1 : 0;
}

#pragma once

// psure this includes imgui
#include "../../inc/link.h"

#include <cfloat>
#include <cmath>
#include <cstdio>

namespace ImGui
{
    inline constexpr float section_pad = 10.f;
    inline constexpr float section_header_h = 24.f;
    inline float ui_font_scale = 1.0f;
    inline float UiK() { return ui_font_scale / 0.85f; }

    inline float ClampF(float v, float lo, float hi)
    {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline ImVec4 LerpColor(const ImVec4& a, const ImVec4& b, float t)
    {
        return ImVec4(
            a.x + (b.x - a.x) * t,
            a.y + (b.y - a.y) * t,
            a.z + (b.z - a.z) * t,
            a.w + (b.w - a.w) * t);
    }

    inline ImVec2 CalcIconSize(const char* icon)
    {
        ImFont* icon_font = fonts::FONT_ICON;
        return icon_font->CalcTextSizeA(icon_font->FontSize, FLT_MAX, 0.f, icon);
    }

    inline ImVec2 CalcTabSize(const char* label, const char* icon, bool show_label, float height)
    {
        const float pad = height * 0.3f;
        const float gap = pad * 0.6f;

        float width = pad * 2.f + CalcIconSize(icon).x;
        if (show_label)
            width += gap + CalcTextSize(label).x;

        return ImVec2(width, height);
    }

    inline bool TabButton(const char* id, const char* label, const char* icon, bool selected, ImVec2 pos, ImVec2 size, bool show_label, const ImVec4& accent, bool line_on_top = false)
    {
        SetCursorScreenPos(pos);
        const bool pressed = InvisibleButton(id, size);
        const bool hovered = IsItemHovered();

        ImGuiStorage* storage = GetStateStorage();
        const ImGuiID gid = GetID(id);
        float& hover_t = *storage->GetFloatRef(gid, 0.f);
        float& select_t = *storage->GetFloatRef(gid + 1, 0.f);

        const float speed = ClampF(GetIO().DeltaTime * 14.f, 0.f, 1.f);
        hover_t += ((hovered ? 1.f : 0.f) - hover_t) * speed;
        select_t += ((selected ? 1.f : 0.f) - select_t) * speed;

        const ImVec4 idle(0.52f, 0.53f, 0.58f, 1.f);
        const ImVec4 hover(0.85f, 0.86f, 0.90f, 1.f);

        ImVec4 color_vec = LerpColor(idle, hover, hover_t);
        color_vec = LerpColor(color_vec, accent, select_t);
        const ImU32 color = ColorConvertFloat4ToU32(color_vec);

        ImDrawList* dl = GetWindowDrawList();
        ImFont* icon_font = fonts::FONT_ICON;

        const float pad = size.y * 0.3f;
        const float gap = pad * 0.6f;
        const ImVec2 icon_size = CalcIconSize(icon);
        const ImVec2 label_size = CalcTextSize(label);

        const float content_w = icon_size.x + (show_label ? gap + label_size.x : 0.f);
        const float start_x = pos.x + (size.x - content_w) * 0.5f;

        float x = start_x;
        dl->AddText(icon_font, icon_font->FontSize, ImVec2(floorf(x), floorf(pos.y + (size.y - icon_size.y) * 0.5f)), color, icon);

        if (show_label)
        {
            x += icon_size.x + gap;
            dl->AddText(ImVec2(floorf(x), floorf(pos.y + (size.y - label_size.y) * 0.5f)), color, label);
        }

        if (select_t > 0.01f)
        {
            ImVec4 line = accent;
            line.w *= select_t;
            dl->AddRectFilled(
                ImVec2(floorf(start_x), line_on_top ? pos.y : pos.y + size.y - 2.f),
                ImVec2(floorf(start_x + content_w), line_on_top ? pos.y + 2.f : pos.y + size.y),
                ColorConvertFloat4ToU32(line));
        }

        return pressed;
    }

    inline constexpr float section_fit = FLT_MAX;
    inline ImGuiID section_fit_key = 0;
    inline float section_fit_height = 0.f;

    inline void BeginSection(const char* label, ImVec2 size, const ImVec4& accent)
    {
        const ImVec2 pos = GetCursorScreenPos();
        const ImVec2 avail = GetContentRegionAvail();

        if (size.x <= 0.f)
            size.x = avail.x + size.x;

        section_fit_key = 0;
        if (size.y == section_fit)
        {
            section_fit_key = GetID(label) + 7;
            size.y = GetStateStorage()->GetFloat(section_fit_key, section_header_h + section_pad * 2.f);
        }
        else if (size.y <= 0.f)
            size.y = avail.y + size.y;

        const ImVec2 rect_min(floorf(pos.x), floorf(pos.y));
        const ImVec2 rect_max(rect_min.x + size.x, rect_min.y + size.y);

        ImDrawList* dl = GetWindowDrawList();
        dl->AddRectFilled(rect_min, rect_max, IM_COL32(255, 255, 255, 5));
        dl->AddRectFilled(rect_min, ImVec2(rect_max.x, rect_min.y + section_header_h), IM_COL32(255, 255, 255, 5));
        dl->AddRect(rect_min, rect_max, IM_COL32(255, 255, 255, 16));
        dl->AddLine(ImVec2(rect_min.x, rect_min.y + section_header_h), ImVec2(rect_max.x, rect_min.y + section_header_h), IM_COL32(255, 255, 255, 16));

        const ImVec2 text_size = CalcTextSize(label);
        const float text_x = floorf(rect_min.x + section_pad);

        dl->AddText(
            ImVec2(text_x, floorf(rect_min.y + (section_header_h - text_size.y) * 0.5f)),
            IM_COL32(225, 227, 235, 255), label);

        dl->AddRectFilled(
            ImVec2(text_x, rect_min.y + section_header_h - 1.f),
            ImVec2(floorf(text_x + text_size.x), rect_min.y + section_header_h + 1.f),
            ColorConvertFloat4ToU32(accent));

        PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.f, 0.f, 0.f, 0.f));
        PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.f);
        PushStyleVar(ImGuiStyleVar_ChildRounding, 0.f);
        BeginChild(label, size, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground);
        PopStyleVar(2);
        PopStyleColor();
        SetWindowFontScale(ui_font_scale);

        PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.f, 8.f));
        Indent(section_pad);
        SetCursorPosY(section_header_h + section_pad);
    }

    inline void EndSection()
    {
        section_fit_height = ceilf(GetCursorPosY() - GetStyle().ItemSpacing.y + section_pad);
        Unindent(section_pad);
        PopStyleVar();
        EndChild();

        if (section_fit_key != 0)
            GetStateStorage()->SetFloat(section_fit_key, section_fit_height);
    }

    inline bool FlatCheckbox(const char* label, bool* v, const ImVec4& accent)
    {
        const float width = GetContentRegionAvail().x - section_pad;
        const float box = 10.f * UiK();
        const float row_h = 16.f * UiK();
        const ImVec2 pos = GetCursorScreenPos();

        const bool pressed = InvisibleButton(label, ImVec2(width, row_h));
        const bool hovered = IsItemHovered();
        if (pressed)
            *v = !*v;

        ImGuiStorage* storage = GetStateStorage();
        const ImGuiID gid = GetID(label);
        float& hover_t = *storage->GetFloatRef(gid, 0.f);
        float& check_t = *storage->GetFloatRef(gid + 1, 0.f);

        const float speed = ClampF(GetIO().DeltaTime * 14.f, 0.f, 1.f);
        hover_t += ((hovered ? 1.f : 0.f) - hover_t) * speed;
        check_t += ((*v ? 1.f : 0.f) - check_t) * speed;

        ImDrawList* dl = GetWindowDrawList();

        const ImVec2 box_min(floorf(pos.x), floorf(pos.y + (row_h - box) * 0.5f));
        const ImVec2 box_max(box_min.x + box, box_min.y + box);

        const ImVec4 fill_idle = LerpColor(ImVec4(1.f, 1.f, 1.f, 0.09f), ImVec4(1.f, 1.f, 1.f, 0.18f), hover_t);
        const ImVec4 fill = LerpColor(fill_idle, accent, check_t);

        dl->AddRectFilled(box_min, box_max, ColorConvertFloat4ToU32(fill));

        const ImVec4 text_idle(0.62f, 0.63f, 0.68f, 1.f);
        const ImVec4 text_hover(0.92f, 0.93f, 0.96f, 1.f);
        ImVec4 text_color = LerpColor(text_idle, text_hover, hover_t);
        text_color = LerpColor(text_color, text_hover, check_t);

        const ImVec2 text_size = CalcTextSize(label);
        dl->AddText(ImVec2(floorf(pos.x + box + 8.f), floorf(pos.y + (row_h - text_size.y) * 0.5f)), ColorConvertFloat4ToU32(text_color), label);

        return pressed;
    }

    inline bool FlatSliderImpl(const char* label, float* v, float vmin, float vmax, bool integer, const char* fmt, const ImVec4& accent)
    {
        const float width = GetContentRegionAvail().x - section_pad;
        const float text_h = GetTextLineHeight();
        const float bar_h = 3.f;
        const float bar_offset = text_h + 6.f;
        const float total_h = bar_offset + bar_h + 3.f;
        const ImVec2 pos = GetCursorScreenPos();

        InvisibleButton(label, ImVec2(width, total_h));
        const bool hovered = IsItemHovered();
        const bool active = IsItemActive();

        bool changed = false;
        if (active && vmax > vmin)
        {
            const float t = ClampF((GetIO().MousePos.x - pos.x) / width, 0.f, 1.f);
            float nv = vmin + t * (vmax - vmin);
            if (integer)
                nv = roundf(nv);

            if (nv != *v)
            {
                *v = nv;
                changed = true;
            }
        }

        ImGuiStorage* storage = GetStateStorage();
        const ImGuiID gid = GetID(label);
        float& hover_t = *storage->GetFloatRef(gid, 0.f);

        const float speed = ClampF(GetIO().DeltaTime * 14.f, 0.f, 1.f);
        hover_t += (((hovered || active) ? 1.f : 0.f) - hover_t) * speed;

        ImDrawList* dl = GetWindowDrawList();

        const ImVec4 text_idle(0.62f, 0.63f, 0.68f, 1.f);
        const ImVec4 text_hover(0.92f, 0.93f, 0.96f, 1.f);
        const ImU32 text_color = ColorConvertFloat4ToU32(LerpColor(text_idle, text_hover, hover_t));

        char buf[48];
        if (integer)
            snprintf(buf, sizeof(buf), fmt, static_cast<int>(*v));
        else
            snprintf(buf, sizeof(buf), fmt, *v);

        const ImVec2 value_size = CalcTextSize(buf);
        dl->AddText(ImVec2(floorf(pos.x), floorf(pos.y)), text_color, label);
        dl->AddText(ImVec2(floorf(pos.x + width - value_size.x), floorf(pos.y)), ColorConvertFloat4ToU32(LerpColor(text_idle, text_hover, hover_t)), buf);

        const float frac = vmax > vmin ? ClampF((*v - vmin) / (vmax - vmin), 0.f, 1.f) : 0.f;
        const ImVec2 bar_min(floorf(pos.x), floorf(pos.y + bar_offset));
        const ImVec2 bar_max(bar_min.x + width, bar_min.y + bar_h);
        const float fill_x = floorf(bar_min.x + width * frac);

        dl->AddRectFilled(bar_min, bar_max, IM_COL32(255, 255, 255, 14));
        if (fill_x > bar_min.x)
            dl->AddRectFilled(bar_min, ImVec2(fill_x, bar_max.y), ColorConvertFloat4ToU32(accent));

        if (hover_t > 0.01f)
        {
            const float knob_w = 3.f;
            const float knob_h = bar_h + 5.f;
            const float knob_x = ClampF(fill_x - knob_w * 0.5f, bar_min.x, bar_max.x - knob_w);
            const float knob_y = bar_min.y + (bar_h - knob_h) * 0.5f;

            ImVec4 knob = ImVec4(0.95f, 0.96f, 0.98f, hover_t);
            dl->AddRectFilled(ImVec2(knob_x, knob_y), ImVec2(knob_x + knob_w, knob_y + knob_h), ColorConvertFloat4ToU32(knob));
        }

        return changed;
    }

    inline bool FlatSliderFloat(const char* label, float* v, float vmin, float vmax, const char* fmt, const ImVec4& accent)
    {
        return FlatSliderImpl(label, v, vmin, vmax, false, fmt, accent);
    }

    inline bool FlatSliderInt(const char* label, int* v, int vmin, int vmax, const char* fmt, const ImVec4& accent)
    {
        float tmp = static_cast<float>(*v);
        const bool changed = FlatSliderImpl(label, &tmp, static_cast<float>(vmin), static_cast<float>(vmax), true, fmt, accent);
        if (changed)
            *v = static_cast<int>(tmp);
        return changed;
    }

    inline float AnimateTo(ImGuiStorage* storage, ImGuiID id, float target)
    {
        float value = storage->GetFloat(id, 0.f);
        value += (target - value) * ClampF(GetIO().DeltaTime * 14.f, 0.f, 1.f);
        storage->SetFloat(id, value);
        return value;
    }

    struct combo_item_t
    {
        const char* label;
        bool* value;
    };

    inline bool FlatColorEdit(const char* label, ImVec4* col, const ImVec4& accent)
    {
        PushID(label);

        const float width = GetContentRegionAvail().x - section_pad;
        const float row_h = 16.f * UiK();
        const ImVec2 pos = GetCursorScreenPos();

        const bool pressed = InvisibleButton("btn", ImVec2(width, row_h));
        const bool hovered = IsItemHovered();

        ImGuiStorage* storage = GetStateStorage();
        const ImGuiID id_hover = GetID("hover");
        const ImGuiID id_h = GetID("h");
        const ImGuiID id_s = GetID("s");
        const ImGuiID id_v = GetID("v");

        if (pressed)
        {
            float h, s, v;
            ColorConvertRGBtoHSV(col->x, col->y, col->z, h, s, v);
            storage->SetFloat(id_h, h);
            storage->SetFloat(id_s, s);
            storage->SetFloat(id_v, v);
            OpenPopup("picker");
        }

        const bool open = IsPopupOpen("picker");
        const float hover_t = AnimateTo(storage, id_hover, (hovered || open) ? 1.f : 0.f);

        const ImVec4 text_idle(0.62f, 0.63f, 0.68f, 1.f);
        const ImVec4 text_hover(0.92f, 0.93f, 0.96f, 1.f);

        ImDrawList* dl = GetWindowDrawList();
        const ImVec2 text_size = CalcTextSize(label);
        dl->AddText(ImVec2(floorf(pos.x), floorf(pos.y + (row_h - text_size.y) * 0.5f)), ColorConvertFloat4ToU32(LerpColor(text_idle, text_hover, hover_t)), label);

        const ImVec2 sw_min(floorf(pos.x + width - 26.f), floorf(pos.y + (row_h - 10.f) * 0.5f));
        const ImVec2 sw_max(sw_min.x + 26.f, sw_min.y + 10.f);
        dl->AddRectFilled(sw_min, sw_max, ColorConvertFloat4ToU32(ImVec4(col->x, col->y, col->z, 1.f)));
        dl->AddRect(sw_min, sw_max, ColorConvertFloat4ToU32(LerpColor(ImVec4(1.f, 1.f, 1.f, 0.14f), ImVec4(1.f, 1.f, 1.f, 0.40f), hover_t)));

        const float pad = 10.f;
        const float sv_w = 150.f;
        const float sv_h = 110.f;
        const float bar_h = 10.f;
        const float gap = 8.f;

        bool changed = false;

        SetNextWindowPos(ImVec2(sw_max.x - (sv_w + pad * 2.f), sw_max.y + 6.f));
        PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(pad, pad));
        PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.f);
        PushStyleVar(ImGuiStyleVar_PopupRounding, 0.f);
        PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.085f, 0.087f, 0.105f, 1.f));
        PushStyleColor(ImGuiCol_Border, ImVec4(1.f, 1.f, 1.f, 0.14f));
        const bool visible = BeginPopup("picker");
        PopStyleVar(4);
        PopStyleColor(2);

        if (visible)
        {
            ImDrawList* pdl = GetWindowDrawList();

            float h = storage->GetFloat(id_h, 0.f);
            float s = storage->GetFloat(id_s, 0.f);
            float v = storage->GetFloat(id_v, 0.f);

            const ImVec2 sv_min = GetCursorScreenPos();
            InvisibleButton("sv", ImVec2(sv_w, sv_h));
            if (IsItemActive())
            {
                const ImVec2 mouse = GetIO().MousePos;
                s = ClampF((mouse.x - sv_min.x) / sv_w, 0.f, 1.f);
                v = 1.f - ClampF((mouse.y - sv_min.y) / sv_h, 0.f, 1.f);
                changed = true;
            }

            const ImVec2 hue_min(sv_min.x, sv_min.y + sv_h + gap);
            SetCursorScreenPos(hue_min);
            InvisibleButton("hue", ImVec2(sv_w, bar_h));
            if (IsItemActive())
            {
                h = ClampF((GetIO().MousePos.x - hue_min.x) / sv_w, 0.f, 1.f);
                changed = true;
            }

            float hr, hg, hb;
            ColorConvertHSVtoRGB(h, 1.f, 1.f, hr, hg, hb);
            const ImU32 hue_col = ColorConvertFloat4ToU32(ImVec4(hr, hg, hb, 1.f));
            const ImVec2 sv_max(sv_min.x + sv_w, sv_min.y + sv_h);

            pdl->AddRectFilledMultiColor(sv_min, sv_max, IM_COL32_WHITE, hue_col, hue_col, IM_COL32_WHITE);
            pdl->AddRectFilledMultiColor(sv_min, sv_max, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), IM_COL32_BLACK, IM_COL32_BLACK);

            for (int k = 0; k < 6; ++k)
            {
                float r0, g0, b0, r1, g1, b1;
                ColorConvertHSVtoRGB(k / 6.f, 1.f, 1.f, r0, g0, b0);
                ColorConvertHSVtoRGB((k + 1) / 6.f, 1.f, 1.f, r1, g1, b1);
                const ImU32 c0 = ColorConvertFloat4ToU32(ImVec4(r0, g0, b0, 1.f));
                const ImU32 c1 = ColorConvertFloat4ToU32(ImVec4(r1, g1, b1, 1.f));
                const float x0 = floorf(hue_min.x + sv_w * k / 6.f);
                const float x1 = floorf(hue_min.x + sv_w * (k + 1) / 6.f);
                pdl->AddRectFilledMultiColor(ImVec2(x0, hue_min.y), ImVec2(x1, hue_min.y + bar_h), c0, c1, c1, c0);
            }

            const ImVec2 c(floorf(sv_min.x + s * sv_w), floorf(sv_min.y + (1.f - v) * sv_h));
            pdl->AddRect(ImVec2(c.x - 4.f, c.y - 4.f), ImVec2(c.x + 4.f, c.y + 4.f), IM_COL32_BLACK);
            pdl->AddRect(ImVec2(c.x - 3.f, c.y - 3.f), ImVec2(c.x + 3.f, c.y + 3.f), IM_COL32_WHITE);

            const float hx = floorf(hue_min.x + h * sv_w);
            pdl->AddRectFilled(ImVec2(hx - 2.f, hue_min.y - 2.f), ImVec2(hx + 2.f, hue_min.y + bar_h + 2.f), IM_COL32_BLACK);
            pdl->AddRectFilled(ImVec2(hx - 1.f, hue_min.y - 2.f), ImVec2(hx + 1.f, hue_min.y + bar_h + 2.f), IM_COL32_WHITE);

            storage->SetFloat(id_h, h);
            storage->SetFloat(id_s, s);
            storage->SetFloat(id_v, v);

            if (changed)
            {
                float r, g, b;
                ColorConvertHSVtoRGB(h, s, v, r, g, b);
                col->x = r;
                col->y = g;
                col->z = b;
            }

            EndPopup();
        }

        PopID();
        return changed;
    }

    inline bool BeginFlatCombo(const char* label, const char* preview, const ImVec4& accent)
    {
        PushID(label);

        const float width = GetContentRegionAvail().x - section_pad;
        const float text_h = GetTextLineHeight();
        const float box_h = 20.f * UiK();
        const ImVec2 pos = GetCursorScreenPos();
        const ImVec2 box_min(floorf(pos.x), floorf(pos.y + text_h + 3.f));
        const ImVec2 box_max(box_min.x + width, box_min.y + box_h);

        SetCursorScreenPos(box_min);
        const bool pressed = InvisibleButton("btn", ImVec2(width, box_h));
        const bool hovered = IsItemHovered();
        if (pressed)
            OpenPopup("list");
        const bool open = IsPopupOpen("list");

        ImGuiStorage* storage = GetStateStorage();
        const float hover_t = AnimateTo(storage, GetID("hover"), (hovered || open) ? 1.f : 0.f);
        const float open_t = AnimateTo(storage, GetID("open"), open ? 1.f : 0.f);

        const ImVec4 text_idle(0.62f, 0.63f, 0.68f, 1.f);
        const ImVec4 text_hover(0.92f, 0.93f, 0.96f, 1.f);
        const ImU32 text_col = ColorConvertFloat4ToU32(LerpColor(text_idle, text_hover, hover_t));

        ImDrawList* dl = GetWindowDrawList();
        dl->AddText(ImVec2(floorf(pos.x), floorf(pos.y)), text_col, label);

        dl->AddRectFilled(box_min, box_max, ColorConvertFloat4ToU32(LerpColor(ImVec4(1.f, 1.f, 1.f, 0.06f), ImVec4(1.f, 1.f, 1.f, 0.10f), hover_t)));
        const ImVec4 border = LerpColor(LerpColor(ImVec4(1.f, 1.f, 1.f, 0.12f), ImVec4(1.f, 1.f, 1.f, 0.24f), hover_t), accent, open_t);
        dl->AddRect(box_min, box_max, ColorConvertFloat4ToU32(border));

        const ImVec2 preview_size = CalcTextSize(preview);
        dl->PushClipRect(ImVec2(box_min.x + 10.f, box_min.y), ImVec2(box_max.x - 26.f, box_max.y), true);
        dl->AddText(ImVec2(floorf(box_min.x + 10.f), floorf(box_min.y + (box_h - preview_size.y) * 0.5f)), text_col, preview);
        dl->PopClipRect();

        const float cx = floorf(box_max.x - 13.f);
        const float cy = floorf(box_min.y + box_h * 0.5f);
        if (open)
            dl->AddTriangleFilled(ImVec2(cx - 4.f, cy + 2.f), ImVec2(cx + 4.f, cy + 2.f), ImVec2(cx, cy - 2.f), text_col);
        else
            dl->AddTriangleFilled(ImVec2(cx - 4.f, cy - 2.f), ImVec2(cx + 4.f, cy - 2.f), ImVec2(cx, cy + 2.f), text_col);

        SetNextWindowPos(ImVec2(box_min.x, box_max.y + 2.f));
        SetNextWindowSizeConstraints(ImVec2(width, 0.f), ImVec2(width, FLT_MAX));
        PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
        PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.f);
        PushStyleVar(ImGuiStyleVar_PopupRounding, 0.f);
        PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.085f, 0.087f, 0.105f, 1.f));
        PushStyleColor(ImGuiCol_Border, ImVec4(1.f, 1.f, 1.f, 0.14f));
        const bool visible = BeginPopup("list");
        PopStyleVar(4);
        PopStyleColor(2);

        if (visible)
        {
            SetWindowFontScale(ui_font_scale);
            PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.f, 0.f));
        }

        return visible;
    }

    inline void EndFlatCombo(bool visible)
    {
        if (visible)
        {
            PopStyleVar();
            EndPopup();
        }
        PopID();
    }

    inline bool FlatComboRow(int idx, const char* label, bool selected, bool multi, const ImVec4& accent)
    {
        const float width = GetContentRegionAvail().x;
        const float row_h = 20.f * UiK();
        const ImVec2 pos = GetCursorScreenPos();

        PushID(idx);
        const bool pressed = InvisibleButton("row", ImVec2(width, row_h));
        const bool hovered = IsItemHovered();
        PopID();

        const ImVec4 text_idle(0.62f, 0.63f, 0.68f, 1.f);
        const ImVec4 text_hover(0.92f, 0.93f, 0.96f, 1.f);

        ImDrawList* dl = GetWindowDrawList();
        if (hovered)
            dl->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + row_h), IM_COL32(255, 255, 255, 14));

        const ImVec2 text_size = CalcTextSize(label);
        const float text_y = floorf(pos.y + (row_h - text_size.y) * 0.5f);

        if (multi)
        {
            const float box = 7.f;
            const ImVec2 box_min(floorf(pos.x + 10.f), floorf(pos.y + (row_h - box) * 0.5f));
            dl->AddRectFilled(box_min, ImVec2(box_min.x + box, box_min.y + box), selected ? ColorConvertFloat4ToU32(accent) : IM_COL32(255, 255, 255, 30));
            dl->AddText(ImVec2(floorf(pos.x + 22.f), text_y), ColorConvertFloat4ToU32((selected || hovered) ? text_hover : text_idle), label);
        }
        else
        {
            if (selected)
                dl->AddRectFilled(pos, ImVec2(pos.x + 2.f, pos.y + row_h), ColorConvertFloat4ToU32(accent));
            dl->AddText(ImVec2(floorf(pos.x + 8.f), text_y), ColorConvertFloat4ToU32(selected ? accent : (hovered ? text_hover : text_idle)), label);
        }

        return pressed;
    }

    inline bool FlatCombo(const char* label, int* current, const char* const* items, int count, const ImVec4& accent)
    {
        if (*current < 0 || *current >= count)
            *current = 0;

        bool changed = false;
        const bool visible = BeginFlatCombo(label, items[*current], accent);
        if (visible)
        {
            for (int i = 0; i < count; ++i)
            {
                if (FlatComboRow(i, items[i], *current == i, false, accent))
                {
                    *current = i;
                    changed = true;
                    CloseCurrentPopup();
                }
            }
        }
        EndFlatCombo(visible);
        return changed;
    }

    inline bool FlatMultiCombo(const char* label, const combo_item_t* items, int count, const ImVec4& accent)
    {
        char preview[256] = {};
        size_t len = 0;
        int selected = 0;
        for (int i = 0; i < count; ++i)
        {
            if (!*items[i].value)
                continue;

            const int w = snprintf(preview + len, sizeof(preview) - len, "%s%s", selected > 0 ? ", " : "", items[i].label);
            if (w > 0)
                len += static_cast<size_t>(w);
            if (len >= sizeof(preview))
                len = sizeof(preview) - 1;
            ++selected;
        }

        const float max_w = GetContentRegionAvail().x - section_pad - 36.f;
        if (selected == 0)
            snprintf(preview, sizeof(preview), "none");
        else if (CalcTextSize(preview).x > max_w)
            snprintf(preview, sizeof(preview), "%d selected", selected);

        bool changed = false;
        const bool visible = BeginFlatCombo(label, preview, accent);
        if (visible)
        {
            for (int i = 0; i < count; ++i)
            {
                if (FlatComboRow(i, items[i].label, *items[i].value, true, accent))
                {
                    *items[i].value = !*items[i].value;
                    changed = true;
                }
            }
        }
        EndFlatCombo(visible);
        return changed;
    }

    inline void VkName(int vk, char* out, size_t out_size)
    {
        switch (vk)
        {
        case 0: snprintf(out, out_size, "none"); return;
        case VK_LBUTTON: snprintf(out, out_size, "mouse1"); return;
        case VK_RBUTTON: snprintf(out, out_size, "mouse2"); return;
        case VK_MBUTTON: snprintf(out, out_size, "mouse3"); return;
        case VK_XBUTTON1: snprintf(out, out_size, "mouse4"); return;
        case VK_XBUTTON2: snprintf(out, out_size, "mouse5"); return;
        default: break;
        }

        bool extended = false;
        switch (vk)
        {
        case VK_LEFT: case VK_UP: case VK_RIGHT: case VK_DOWN:
        case VK_PRIOR: case VK_NEXT: case VK_END: case VK_HOME:
        case VK_INSERT: case VK_DELETE: case VK_NUMLOCK: case VK_DIVIDE:
        case VK_RCONTROL: case VK_RMENU:
            extended = true;
            break;
        default: break;
        }

        const UINT scan = MapVirtualKeyA(static_cast<UINT>(vk), MAPVK_VK_TO_VSC);
        const LONG param = static_cast<LONG>((scan << 16) | (extended ? (1u << 24) : 0u));

        if (scan == 0 || GetKeyNameTextA(param, out, static_cast<int>(out_size)) <= 0)
        {
            snprintf(out, out_size, "key %d", vk);
            return;
        }

        for (char* c = out; *c; ++c)
        {
            if (*c >= 'A' && *c <= 'Z')
                *c = static_cast<char>(*c + 32);
        }
    }

    inline bool FlatKeybind(const char* label, int* key, const ImVec4& accent)
    {
        PushID(label);

        const float width = GetContentRegionAvail().x - section_pad;
        const float row_h = 16.f * UiK();
        const ImVec2 pos = GetCursorScreenPos();

        InvisibleButton("btn", ImVec2(width, row_h));
        const bool hovered = IsItemHovered();
        const bool clicked = IsItemClicked(0);

        ImGuiStorage* storage = GetStateStorage();
        const ImGuiID id_listen = GetID("listen");
        const ImGuiID id_armed = GetID("armed");

        const bool was_listening = storage->GetBool(id_listen, false);
        bool listening = was_listening;
        bool changed = false;

        if (was_listening)
        {
            static const int mouse_vk[5] = { VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2 };

            for (int b = 0; b < 5 && listening; ++b)
            {
                if (IsMouseClicked(b))
                {
                    *key = mouse_vk[b];
                    listening = false;
                    changed = true;
                }
            }

            if (listening)
            {
                const bool armed = storage->GetBool(id_armed, false);
                bool any_down = false;
                int hit = 0;

                for (int vk = 8; vk < 255; ++vk)
                {
                    if (vk >= VK_SHIFT && vk <= VK_MENU)
                        continue;

                    if (!(GetAsyncKeyState(vk) & 0x8000))
                        continue;

                    any_down = true;
                    if (hit == 0)
                        hit = vk;
                }

                if (!armed)
                {
                    if (!any_down)
                        storage->SetBool(id_armed, true);
                }
                else if (hit != 0)
                {
                    *key = hit == VK_ESCAPE ? 0 : hit;
                    listening = false;
                    changed = true;
                }
            }
        }
        else if (clicked)
        {
            listening = true;
            storage->SetBool(id_armed, false);
        }

        storage->SetBool(id_listen, listening);

        const float hover_t = AnimateTo(storage, GetID("hover"), (hovered || listening) ? 1.f : 0.f);
        const float listen_t = AnimateTo(storage, GetID("listen_t"), listening ? 1.f : 0.f);

        const ImVec4 text_idle(0.62f, 0.63f, 0.68f, 1.f);
        const ImVec4 text_hover(0.92f, 0.93f, 0.96f, 1.f);

        ImDrawList* dl = GetWindowDrawList();

        const ImVec2 label_size = CalcTextSize(label);
        dl->AddText(ImVec2(floorf(pos.x), floorf(pos.y + (row_h - label_size.y) * 0.5f)), ColorConvertFloat4ToU32(LerpColor(text_idle, text_hover, hover_t)), label);

        const float box_w = 64.f;
        const ImVec2 box_min(floorf(pos.x + width - box_w), floorf(pos.y + 1.f));
        const ImVec2 box_max(box_min.x + box_w, floorf(pos.y + row_h - 1.f));

        dl->AddRectFilled(box_min, box_max, ColorConvertFloat4ToU32(LerpColor(ImVec4(1.f, 1.f, 1.f, 0.06f), ImVec4(1.f, 1.f, 1.f, 0.10f), hover_t)));
        const ImVec4 border = LerpColor(LerpColor(ImVec4(1.f, 1.f, 1.f, 0.12f), ImVec4(1.f, 1.f, 1.f, 0.24f), hover_t), accent, listen_t);
        dl->AddRect(box_min, box_max, ColorConvertFloat4ToU32(border));

        char name[32];
        if (listening)
            snprintf(name, sizeof(name), "...");
        else
            VkName(*key, name, sizeof(name));

        const ImVec2 name_size = CalcTextSize(name);
        const ImVec4 name_color = LerpColor(LerpColor(text_idle, text_hover, hover_t), accent, listen_t);

        dl->PushClipRect(box_min, box_max, true);
        dl->AddText(ImVec2(floorf(box_min.x + (box_w - name_size.x) * 0.5f), floorf(box_min.y + (box_max.y - box_min.y - name_size.y) * 0.5f)), ColorConvertFloat4ToU32(name_color), name);
        dl->PopClipRect();

        PopID();
        return changed;
    }

    inline bool FlatButtonEx(const char* label, float width, const ImVec4& accent, bool primary)
    {
        const float row_h = 20.f * UiK();
        const ImVec2 pos = GetCursorScreenPos();

        PushID(label);
        const bool pressed = InvisibleButton("btn", ImVec2(width, row_h));
        const bool hovered = IsItemHovered();
        const bool active = IsItemActive();
        PopID();

        ImGuiStorage* storage = GetStateStorage();
        const float hover_t = AnimateTo(storage, GetID(label), (hovered || active) ? 1.f : 0.f);

        ImDrawList* dl = GetWindowDrawList();
        const ImVec2 box_min(floorf(pos.x), floorf(pos.y));
        const ImVec2 box_max(box_min.x + width, box_min.y + row_h);

        const ImVec4 fill_idle = primary ? ImVec4(accent.x, accent.y, accent.z, 0.30f) : ImVec4(1.f, 1.f, 1.f, 0.06f);
        const ImVec4 fill_hover = primary ? ImVec4(accent.x, accent.y, accent.z, 0.55f) : ImVec4(1.f, 1.f, 1.f, 0.12f);
        dl->AddRectFilled(box_min, box_max, ColorConvertFloat4ToU32(LerpColor(fill_idle, fill_hover, hover_t)));

        const ImVec4 border_idle = primary ? ImVec4(accent.x, accent.y, accent.z, 0.6f) : ImVec4(1.f, 1.f, 1.f, 0.12f);
        const ImVec4 border_hover = primary ? accent : ImVec4(1.f, 1.f, 1.f, 0.3f);
        dl->AddRect(box_min, box_max, ColorConvertFloat4ToU32(LerpColor(border_idle, border_hover, hover_t)));

        const ImVec2 text_size = CalcTextSize(label);
        const ImVec4 text_idle(0.72f, 0.73f, 0.78f, 1.f);
        const ImVec4 text_hover(0.95f, 0.96f, 0.98f, 1.f);
        const ImVec4 text_color = primary
            ? LerpColor(ImVec4(0.9f, 0.95f, 1.f, 1.f), ImVec4(1.f, 1.f, 1.f, 1.f), hover_t)
            : LerpColor(text_idle, text_hover, hover_t);

        dl->AddText(ImVec2(floorf(box_min.x + (width - text_size.x) * 0.5f), floorf(box_min.y + (row_h - text_size.y) * 0.5f)), ColorConvertFloat4ToU32(text_color), label);

        return pressed;
    }

    inline bool FlatButton(const char* label, const ImVec4& accent, bool primary = false)
    {
        return FlatButtonEx(label, GetContentRegionAvail().x - section_pad, accent, primary);
    }

    inline bool FlatInputText(const char* label, char* buf, size_t buf_size, const char* hint, const ImVec4& accent)
    {
        PushID(label);

        const float width = GetContentRegionAvail().x - section_pad;
        const float text_h = GetTextLineHeight();
        const float box_h = 20.f * UiK();
        const ImVec2 pos = GetCursorScreenPos();

        const ImVec4 text_idle(0.62f, 0.63f, 0.68f, 1.f);

        if (label && *label)
            GetWindowDrawList()->AddText(ImVec2(floorf(pos.x), floorf(pos.y)), ColorConvertFloat4ToU32(text_idle), label);

        SetCursorScreenPos(ImVec2(pos.x, label && *label ? pos.y + text_h + 3.f : pos.y));

        PushStyleColor(ImGuiCol_FrameBg, ImVec4(1.f, 1.f, 1.f, 0.06f));
        PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(1.f, 1.f, 1.f, 0.10f));
        PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(accent.x, accent.y, accent.z, 0.18f));
        PushStyleColor(ImGuiCol_Border, ImVec4(1.f, 1.f, 1.f, 0.14f));
        PushStyleColor(ImGuiCol_Text, ImVec4(0.92f, 0.93f, 0.96f, 1.f));
        PushStyleVar(ImGuiStyleVar_FrameRounding, 0.f);
        PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.f);
        PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.f, (box_h - text_h) * 0.5f));

        SetNextItemWidth(width);
        const bool changed = InputTextWithHint("##input", hint, buf, buf_size);

        PopStyleVar(3);
        PopStyleColor(5);

        PopID();
        return changed;
    }
}
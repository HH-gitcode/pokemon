#include "global.h"
#include "galar_menu.h"
#include "chinese_text.h"
#include "decompress.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/party_menu.h"

static const u32 sField[] = INCGFX_U32("graphics/interface/galar/field.png", ".4bpp.smol");
static const u32 sParty[] = INCGFX_U32("graphics/interface/galar/party.png", ".4bpp.smol");
static const u32 sBag[] = INCGFX_U32("graphics/interface/galar/bag.png", ".4bpp.smol");
static const u32 sSkills[] = INCGFX_U32("graphics/interface/galar/skills.png", ".4bpp.smol");
static const u32 sDetail[] = INCGFX_U32("graphics/interface/galar/detail.png", ".4bpp.smol");
static const u16 sPalette[] = INCGFX_U16("graphics/interface/galar/field.png", ".gbapal");
static const u32 sFieldCells[] = INCGFX_U32("graphics/interface/galar/field_cells.png", ".4bpp");
static const u8 sIcons[] = INCGFX_U8("graphics/interface/galar/icons.png", ".4bpp");
static const u8 sDigits[] = INCGFX_U8("graphics/interface/galar/digits.png", ".4bpp");

void GalarLoadPalette(u8 bank)
{
    LoadPalette(sPalette, BG_PLTT_ID(bank), PLTT_SIZE_4BPP);
}

void GalarStylePopups(u8 frameBank, u8 messageBank)
{
    // Keep the native action menus and honor the player's alternative window frames.
    if (gSaveBlock2Ptr->optionsWindowFrameType == 0)
    {
        const u16 border[] = {sPalette[GA_INK], sPalette[GA_INK], sPalette[GA_ROSE], sPalette[GA_WINE],
                              sPalette[GA_ROSE], sPalette[GA_ROSE], sPalette[GA_PINK], sPalette[GA_PAPER]};
        const u16 corners[] = {sPalette[GA_PAPER], sPalette[GA_INK]};
        LoadPalette(border, BG_PLTT_ID(frameBank) + 1, sizeof(border));
        LoadPalette(corners, BG_PLTT_ID(frameBank) + 14, sizeof(corners));
    }
    const u16 messageEdge[] = {sPalette[GA_PINK], sPalette[GA_PAPER], sPalette[GA_ROSE], sPalette[GA_INK]};
    LoadPalette(messageEdge, BG_PLTT_ID(messageBank) + 11, sizeof(messageEdge));
    const u16 text[] = {sPalette[GA_PAPER], sPalette[GA_INK], sPalette[GA_PAPER]};
    LoadPalette(text, BG_PLTT_ID(15) + TEXT_COLOR_WHITE, sizeof(text));
}

void GalarBackground(u8 win, enum GalarArt art)
{
    static const u32 *const backgrounds[] = {sField, sParty, sBag, sSkills, sDetail};
    DecompressDataWithHeaderWram(backgrounds[art], gWindows[win].tileData);
}

void GalarText(u8 win, u8 font, const u8 *text, int x, int y, u8 color)
{
    // A bag or party message may still be printing when the selection underneath updates.
    union TextColor previous = SaveTextColors();
    const u8 colors[] = {0, color, 0};
    AddTextPrinterParameterized3(win, font, max(0, x), max(0, y), colors, TEXT_SKIP_DRAW, text);
    RestoreTextColors(previous);
}

void GalarRight(u8 win, u8 font, const u8 *text, int right, int y, u8 color)
{
    GalarText(win, font, text, right - GetStringWidth(font, text, 0), y, color);
}

void GalarNumber(u8 win, u32 value, int right, int y, u8 color)
{
    u8 text[12];
    ConvertIntToDecimalStringN(text, value, STR_CONV_MODE_LEFT_ALIGN, 9);
    GalarRight(win, FONT_NORMAL, text, right, y, color);
}

void GalarLargeNumber(u8 win, u32 value, int right, int y)
{
    do
    {
        BlitBitmapRectToWindow(win, sDigits, 0, (value % 10) * 16, 16, 160, right - 8, y, 9, 16);
        value /= 10;
        right -= 11;
    } while (value);
}

void GalarCard(u8 win, u8 icon, u8 index, bool32 active, const u8 *label)
{
    static const u8 columnEdges[] = {0, 8, 15, 22, 30};
    int col = index % 4;
    int left = columnEdges[col], width = columnEdges[col + 1] - left;
    int top = index < 4 ? 3 : 10, height = index < 4 ? 7 : 8;
    int x = 32 + col * 58, y = index < 4 ? 46 : 103;
    int frame = (index * 2 + (active != FALSE)) * 8 + icon;
    const u32 *src = &sFieldCells[frame * 64 * TILE_SIZE_4BPP / sizeof(u32)];
    u8 *dst = &gWindows[win].tileData[(top * 30 + left) * TILE_SIZE_4BPP];
    for (int row = 0; row < height; row++)
    {
        CpuCopy32(src, dst, width * TILE_SIZE_4BPP);
        src += 8 * TILE_SIZE_4BPP / sizeof(u32);
        dst += 30 * TILE_SIZE_4BPP;
    }
    u8 font = GetFontIdToFit(label, FONT_NORMAL, 0, 52);
    GalarText(win, font, label, x - GetStringWidth(font, label, 0) / 2, y + 18, active ? GA_WHITE : GA_INK);
}

void GalarBadge(u8 win, u8 x, u8 y)
{
    BlitBitmapRectToWindow(win, sIcons, 0, 8 * 24, 24, 216, x, y, 14, 14);
}

void GalarSlant(u8 win, int x, int y, int width, int height, int lean, u8 color)
{
    for (int row = 0; row < height; row++)
        FillWindowPixelRect(win, color, x + lean - row * lean / height, y + row, width, 1);
}

static void Pixel(u8 win, int x, int y, u8 color)
{
    u8 *byte = &gWindows[win].tileData[((y / 8) * 30 + x / 8) * 32 + (y % 8) * 4 + (x % 8) / 2];
    if (x & 1)
        *byte = (*byte & 15) | (color << 4);
    else
        *byte = (*byte & 0xF0) | color;
}

void GalarLine(u8 win, int x, int y, int endX, int endY, u8 color)
{
    int dx = abs(endX - x), dy = -abs(endY - y), sx = x < endX ? 1 : -1, sy = y < endY ? 1 : -1;
    int err = dx + dy;
    for (;;)
    {
        Pixel(win, x, y, color);
        if (x == endX && y == endY)
            break;
        int twice = 2 * err;
        if (twice >= dy) { err += dy; x += sx; }
        if (twice <= dx) { err += dx; y += sy; }
    }
}

void GalarRadar(u8 win, const u16 values[6], u16 limit, u8 fill, u8 edge)
{
    // Clockwise from HP. The list keeps the traditional HP/Atk/Def/SpA/SpD/Spe order.
    static const s8 directions[6][2] = {{0,-32}, {28,-16}, {28,16}, {0,32}, {-28,16}, {-28,-16}};
    static const u8 order[] = {0, 1, 2, 5, 4, 3};
    int px[6], py[6];
    for (u32 i = 0; i < 6; i++)
    {
        int v = min(values[order[i]], limit);
        px[i] = 61 + directions[i][0] * v / limit;
        py[i] = 94 + directions[i][1] * v / limit;
    }
    for (int y = 62; y <= 126; y++)
    {
        int cuts[6], n = 0;
        for (int i = 0, j = 5; i < 6; j = i++)
            if ((py[i] <= y && py[j] > y) || (py[j] <= y && py[i] > y))
                cuts[n++] = px[i] + (y - py[i]) * (px[j] - px[i]) / (py[j] - py[i]);
        for (int i = 1; i < n; i++)
        {
            int x = cuts[i], j = i;
            while (j && cuts[j - 1] > x) { cuts[j] = cuts[j - 1]; j--; }
            cuts[j] = x;
        }
        for (int i = 1; i < n; i += 2)
            FillWindowPixelRect(win, fill, cuts[i-1], y, cuts[i] - cuts[i-1] + 1, 1);
    }
    for (int i = 0, j = 5; i < 6; j = i++)
        GalarLine(win, px[i], py[i], px[j], py[j], edge);
    for (u32 i = 0; i < 6; i++)
        if (values[order[i]] == limit)
        {
            for (int r = -2; r <= 2; r++)
                FillWindowPixelRect(win, GA_INK, px[i]-2+abs(r), py[i]+r, 5-2*abs(r), 1);
            Pixel(win, px[i], py[i], fill);
        }
}

void GalarParagraph(u8 win, const u8 *text, int x, int y, int width, int height, u8 color)
{
    u8 line[160], *end = line;
    int bottom = y + height, used = 0;
    while (*text != EOS && y + 12 <= bottom)
    {
        if (*text == CHAR_NEWLINE) { text++; continue; } // The original bag wraps at half-screen width.
        int length = IsChineseChar(text[0], text[1], FONT_SMALL, FALSE) ? 2 : 1;
        if (*text == EXT_CTRL_CODE_BEGIN)
            length = 1 + GetExtCtrlCodeLength(text[1]);
        u8 glyph[24];
        memcpy(glyph, text, length);
        glyph[length] = EOS;
        int advance = GetStringWidth(FONT_SMALL, glyph, 0);
        if (end != line && (used + advance > width || end + length >= line + sizeof(line)))
        {
            *end = EOS;
            GalarText(win, FONT_SMALL, line, x, y, color);
            y += 13; end = line; used = 0;
            continue;
        }
        memcpy(end, text, length);
        end += length; used += advance; text += length;
    }
    if (end != line && y + 12 <= bottom)
    {
        *end = EOS;
        GalarText(win, FONT_SMALL, line, x, y, color);
    }
}

#define PORTRAIT_TAG 0x73D0
static const struct OamData sPortraitOam = {
    .shape = SPRITE_SHAPE(64x64), .size = SPRITE_SIZE(64x64), .priority = 0,
};
static const struct SpriteTemplate sPortrait = {
    .tileTag = PORTRAIT_TAG, .paletteTag = PORTRAIT_TAG, .oam = &sPortraitOam,
    .anims = gDummySpriteAnimTable, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
};

static int PicOffset(int x, int y) { return (y / 8 * 8 + x / 8) * 32 + (y % 8) * 4 + (x % 8) / 2; }
static u8 PicPixel(const u8 *pic, int x, int y) { return (pic[PicOffset(x, y)] >> ((x & 1) * 4)) & 15; }

u8 GalarPortrait(struct Pokemon *mon, u8 limit, int x, int y)
{
    u8 *pics = AllocZeroed(MON_PIC_SIZE * (MAX_MON_PIC_FRAMES + 1));
    if (pics == NULL)
        return SPRITE_NONE;
    u8 *dest = pics + MON_PIC_SIZE * MAX_MON_PIC_FRAMES;
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 pid = GetMonData(mon, MON_DATA_PERSONALITY);
    bool32 egg = GetMonData(mon, MON_DATA_IS_EGG);
    HandleLoadSpecialPokePicIsEgg(TRUE, pics, species, pid, egg);
    int left = 64, top = 64, right = 0, bottom = 0;
    for (int sy = 0; sy < 64; sy++)
        for (int sx = 0; sx < 64; sx++)
            if (PicPixel(pics, sx, sy))
            {
                left = min(left, sx); right = max(right, sx);
                top = min(top, sy); bottom = max(bottom, sy);
            }
    int w = max(1, right-left+1), h = max(1, bottom-top+1), longest = max(max(w,h), limit);
    int dw = max(1, w * limit / longest), dh = max(1, h * limit / longest);
    bool32 flip = !IsMonSpriteNotFlipped(species);
    for (int dy = 0; dy < dh && top < 64; dy++)
        for (int dx = 0; dx < dw; dx++)
        {
            int sx = flip ? right - dx*w/dw : left + dx*w/dw;
            int ox = (64-dw)/2+dx, oy = (64-dh)/2+dy;
            dest[PicOffset(ox,oy)] |= PicPixel(pics,sx,top+dy*h/dh) << ((ox & 1)*4);
        }
    struct SpriteSheet sheet = {dest, MON_PIC_SIZE, PORTRAIT_TAG};
    struct SpritePalette palette = {GetMonSpritePalFromSpeciesAndPersonalityIsEgg(species, GetMonData(mon, MON_DATA_IS_SHINY), pid, egg), PORTRAIT_TAG};
    LoadSpriteSheet(&sheet);
    Free(pics);
    if (GetSpriteTileStartByTag(PORTRAIT_TAG) == TAG_NONE)
        return SPRITE_NONE;
    if (LoadSpritePalette(&palette) != 0xFF)
    {
        u8 id = CreateSprite(&sPortrait, x, y, 0);
        if (id < MAX_SPRITES)
            return id;
        FreeSpritePaletteByTag(PORTRAIT_TAG);
    }
    FreeSpriteTilesByTag(PORTRAIT_TAG);
    return SPRITE_NONE;
}

void GalarFreePortrait(u8 *id)
{
    if (*id < MAX_SPRITES)
        DestroySpriteAndFreeResources(&gSprites[*id]);
    *id = SPRITE_NONE;
}

void GalarBuildOam(u8 first, u8 second)
{
    // Only filter the submitted frame. Original icon animations and popup callbacks keep their state.
    bool8 hidden[MAX_SPRITES];
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        hidden[i] = gSprites[i].invisible;
        if (i != first && i != second)
            gSprites[i].invisible = TRUE;
    }
    BuildOamBuffer();
    for (u32 i = 0; i < MAX_SPRITES; i++)
        gSprites[i].invisible = hidden[i];
}

const u8 *GalarStatus(struct Pokemon *mon)
{
    static const u8 *const names[] = {
        COMPOUND_STRING(""), COMPOUND_STRING("中毒"), COMPOUND_STRING("麻痹"), COMPOUND_STRING("睡眠"),
        COMPOUND_STRING("冰冻"), COMPOUND_STRING("灼伤"), COMPOUND_STRING("病毒"), COMPOUND_STRING("濒死"),
        COMPOUND_STRING("冻伤"),
    };
    u32 ailment = GetMonAilment(mon);
    return names[ailment < ARRAY_COUNT(names) ? ailment : 0];
}

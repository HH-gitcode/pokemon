#ifndef GUARD_GALAR_MENU_H
#define GUARD_GALAR_MENU_H

struct Pokemon;
enum GalarColor { GA_CLEAR, GA_INK, GA_PAPER, GA_WHITE, GA_ROSE, GA_PINK, GA_RED, GA_WINE, GA_GOLD, GA_AMBER, GA_CREAM, GA_MINT, GA_BLUE, GA_RULE, GA_GRID, GA_SLATE };
enum GalarArt { GA_FIELD, GA_PARTY, GA_BAG, GA_SKILLS, GA_DETAIL };
void GalarLoadPalette(u8 bank);
void GalarStylePopups(u8 frameBank, u8 messageBank);
void GalarBackground(u8 win, enum GalarArt art);
void GalarCard(u8 win, u8 icon, u8 index, bool32 active, const u8 *label);
void GalarBadge(u8 win, u8 x, u8 y);
void GalarText(u8 win, u8 font, const u8 *text, int x, int y, u8 color);
void GalarRight(u8 win, u8 font, const u8 *text, int right, int y, u8 color);
void GalarNumber(u8 win, u32 value, int right, int y, u8 color);
void GalarLargeNumber(u8 win, u32 value, int right, int y);
void GalarSlant(u8 win, int x, int y, int width, int height, int lean, u8 color);
void GalarLine(u8 win, int x0, int y0, int x1, int y1, u8 color);
void GalarRadar(u8 win, const u16 values[6], u16 limit, u8 fill, u8 edge);
void GalarParagraph(u8 win, const u8 *text, int x, int y, int width, int height, u8 color);
u8 GalarPortrait(struct Pokemon *mon, u8 limit, int x, int y);
void GalarFreePortrait(u8 *sprite);
void GalarBuildOam(u8 first, u8 second);
const u8 *GalarStatus(struct Pokemon *mon);

#endif

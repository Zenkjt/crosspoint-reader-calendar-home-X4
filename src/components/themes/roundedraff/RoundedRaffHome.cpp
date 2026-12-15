#include "RoundedRaffTheme.h"

#include <Bitmap.h>
#include <GfxRenderer.h>
#include <HalGPIO.h>
#include <HalStorage.h>
#include <I18n.h>
#include <algorithm>
#include <string>
#include <vector>
#include "RecentBooksStore.h"
#include "services/calendar/CalendarData.h"
#include "components/UITheme.h"
#include "components/icons/cover.h"
#include "fontIds.h"
#include "calendarDigits_RoundedRaff_Inter95_Logical.h"
#include <cstdlib>
#include "calendarDigits_RoundedRaff_Inter95_Logical.h"

namespace {
constexpr int kCalendarRadius = 16;
constexpr int kCardRadius = 18;
constexpr int kMenuRadius = 12;
// CrossPoint font hierarchy: use UI_12 only for section headings.
// Dense Home content uses SMALL_FONT_ID so every string can be measured
// against its actual rendered width before drawing.
constexpr int kHeadingFont = UI_12_FONT_ID;
constexpr int kInfoFont = SMALL_FONT_ID;
constexpr int kSmallFont = SMALL_FONT_ID;
constexpr int kGuideFontId = SMALL_FONT_ID;

// BookBitmap: 40x40 monochrome bitmap derived from the approved RoundedRaff icon reference.
// Stored in the inverse orientation required by GfxRenderer::drawIcon().
static const uint8_t BookBitmap[200] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xF8, 0x00, 0x00, 0x00, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x00, 0xFF,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFF, 0x00, 0x00, 0x00, 0x3F,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0x00, 0x00, 0x00, 0x3F,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xF8, 0x00, 0x00, 0x00, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x01, 0xFF,
  0xF8, 0x00, 0x00, 0x00, 0xFF,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xFC, 0x00, 0x00, 0x00, 0xFF,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFE, 0x00, 0x00, 0x00, 0x7F,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};


// BookStackBitmap: compact stacked-books symbol for the Library menu entry.
static const uint8_t BookStackBitmap[200] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xFB, 0xDF, 0xFF, 0xFF, 0xBF, 0xFB, 0xDF, 0xFF, 0xFF, 0xBF,
  0xFB, 0xDF, 0xFF, 0xFF, 0xBF, 0xFB, 0xDF, 0xFF, 0xFF, 0xBF,
  0xFB, 0xDF, 0xFF, 0xFF, 0xBF, 0xFB, 0xDF, 0xFF, 0xFF, 0xBF,
  0xF8, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFE, 0x00, 0x00, 0x00, 0x1F, 0xFE, 0xF7, 0xFF, 0xFF, 0xDF,
  0xFE, 0xF7, 0xFF, 0xFF, 0xDF, 0xFE, 0xF7, 0xFF, 0xFF, 0xDF,
  0xFE, 0xF7, 0xFF, 0xFF, 0xDF, 0xFE, 0xF7, 0xFF, 0xFF, 0xDF,
  0xFE, 0xF7, 0xFF, 0xFF, 0xDF, 0xFE, 0x00, 0x00, 0x00, 0x1F,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x1F,
  0xF7, 0xBF, 0xFF, 0xFF, 0xDF, 0xF7, 0xBF, 0xFF, 0xFF, 0xDF,
  0xF7, 0xBF, 0xFF, 0xFF, 0xDF, 0xF7, 0xBF, 0xFF, 0xFF, 0xDF,
  0xF7, 0xBF, 0xFF, 0xFF, 0xDF, 0xF7, 0xBF, 0xFF, 0xFF, 0xDF,
  0xF0, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

// FolderBitmap: 40x40 monochrome bitmap derived from the approved RoundedRaff icon reference.
// Stored in the inverse orientation required by GfxRenderer::drawIcon().
static const uint8_t FolderBitmap[200] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xF0, 0x00, 0x00, 0xFF,
  0xFF, 0xE0, 0x00, 0x00, 0x7F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0xC0, 0x00, 0x00, 0x3F,
  0xFF, 0x80, 0x00, 0x00, 0x3F,
  0xFE, 0x00, 0x00, 0x00, 0x3F,
  0xFC, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xF8, 0x00, 0x00, 0x00, 0x3F,
  0xFC, 0x00, 0x00, 0x00, 0x7F,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};


// RecentBitmap: 40x40 monochrome bitmap derived from the approved RoundedRaff icon reference.
// Stored in the inverse orientation required by GfxRenderer::drawIcon().
static const uint8_t RecentBitmap[200] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFE, 0x79, 0xF3, 0xC7, 0xFF,
  0xFC, 0x78, 0xE3, 0xC7, 0xFF,
  0xFC, 0x38, 0xE1, 0xC3, 0xFF,
  0xF8, 0x38, 0x70, 0xE3, 0xFF,
  0xF8, 0x1C, 0x70, 0xE1, 0xFF,
  0xF8, 0x1C, 0x38, 0xF1, 0xFF,
  0xF0, 0x0E, 0x38, 0x70, 0xFF,
  0xF0, 0x0E, 0x1C, 0x78, 0xFF,
  0xF0, 0x07, 0x1C, 0x38, 0x7F,
  0xF0, 0x07, 0x0E, 0x3C, 0x7F,
  0xE0, 0x03, 0x8F, 0x1C, 0x3F,
  0xE0, 0x03, 0x87, 0x1E, 0x3F,
  0xE0, 0x01, 0xC7, 0x8E, 0x1F,
  0xC0, 0x01, 0xC3, 0x8F, 0x1F,
  0xC0, 0x00, 0xE3, 0xC7, 0x0F,
  0xC0, 0x00, 0xE1, 0xC7, 0x8F,
  0xC0, 0x00, 0x71, 0xE3, 0x87,
  0xC0, 0x00, 0x70, 0xE3, 0xC7,
  0xC0, 0x00, 0x70, 0xE3, 0xC7,
  0xE0, 0x00, 0x70, 0xE3, 0xC7,
  0xE0, 0x00, 0x71, 0xE3, 0xC7,
  0xF0, 0x00, 0xF1, 0xE3, 0x8F,
  0xF0, 0x00, 0xF1, 0xC7, 0x8F,
  0xF8, 0x00, 0xE3, 0xC7, 0x8F,
  0xF8, 0x01, 0xE3, 0xC7, 0x1F,
  0xFC, 0x01, 0xE3, 0x8F, 0x1F,
  0xFC, 0x01, 0xC7, 0x8F, 0x1F,
  0xFE, 0x03, 0xC7, 0x8E, 0x3F,
  0xFE, 0x03, 0xC7, 0x1E, 0x3F,
  0xFF, 0x03, 0x8F, 0x1E, 0x3F,
  0xFF, 0x07, 0x8F, 0x1C, 0x7F,
  0xFF, 0x87, 0x8E, 0x3C, 0x7F,
  0xFF, 0x87, 0x1E, 0x3C, 0x7F,
  0xFF, 0xC6, 0x0C, 0x18, 0xFF,
  0xFF, 0xC0, 0x00, 0x00, 0xFF,
  0xFF, 0xF0, 0xE1, 0xC1, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};


// LibraryBitmap: 40x40 monochrome bitmap derived from the approved RoundedRaff icon reference.
// Stored in the inverse orientation required by GfxRenderer::drawIcon().
static const uint8_t LibraryBitmap[200] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFE, 0x00, 0x7F, 0xFF,
  0xFF, 0xF8, 0x00, 0x1F, 0xFF,
  0xFF, 0xE0, 0x00, 0x07, 0xFF,
  0xFF, 0x81, 0xE7, 0x81, 0xFF,
  0xFF, 0x07, 0xE7, 0xE0, 0xFF,
  0xFE, 0x07, 0xE7, 0xE0, 0x7F,
  0xFC, 0x27, 0xE7, 0xE4, 0x3F,
  0xF8, 0x67, 0xE7, 0xE6, 0x1F,
  0xF8, 0xE0, 0x00, 0x47, 0x1F,
  0xF1, 0xE0, 0x00, 0x07, 0x8F,
  0xF1, 0x80, 0x40, 0x01, 0x8F,
  0xE2, 0x03, 0xE7, 0xC0, 0x47,
  0xE0, 0x23, 0xE7, 0xE4, 0x07,
  0xC0, 0xE3, 0xE7, 0xC7, 0x03,
  0xC1, 0xE3, 0xE7, 0xC7, 0x83,
  0xC3, 0xE3, 0xE7, 0xC7, 0xC3,
  0xC2, 0x20, 0x42, 0x00, 0x43,
  0xC0, 0x00, 0x00, 0x00, 0x03,
  0xC0, 0x00, 0x00, 0x00, 0x03,
  0xC7, 0xE3, 0xE3, 0xC7, 0xE3,
  0xC3, 0xE3, 0xE7, 0xC7, 0xC3,
  0xC1, 0xE3, 0xE7, 0xC7, 0x83,
  0xC0, 0x63, 0xE7, 0xC6, 0x07,
  0xE0, 0x03, 0xE7, 0xC0, 0x07,
  0xE2, 0x03, 0xE7, 0xC0, 0x47,
  0xF1, 0x80, 0x00, 0x01, 0x8F,
  0xF1, 0xE0, 0x00, 0x07, 0x0F,
  0xF8, 0xE3, 0x81, 0xC7, 0x1F,
  0xFC, 0x67, 0xE7, 0xE6, 0x1F,
  0xFC, 0x27, 0xE7, 0xE0, 0x3F,
  0xFE, 0x07, 0xE7, 0xE0, 0x7F,
  0xFF, 0x03, 0xE7, 0xE0, 0xFF,
  0xFF, 0x80, 0xE7, 0x01, 0xFF,
  0xFF, 0xE0, 0x00, 0x07, 0xFF,
  0xFF, 0xF8, 0x00, 0x1F, 0xFF,
  0xFF, 0xFF, 0x00, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};


// TransferBitmap: 40x40 monochrome bitmap derived from the approved RoundedRaff icon reference.
// Stored in the inverse orientation required by GfxRenderer::drawIcon().
static const uint8_t TransferBitmap[200] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xCF, 0xFF, 0xFF, 0xFF,
  0xFF, 0x87, 0xFF, 0xFF, 0xFF,
  0xFF, 0x03, 0xFF, 0xFF, 0xFF,
  0xFE, 0x01, 0xFF, 0xFF, 0xFF,
  0xFC, 0x00, 0xFF, 0xFF, 0xFF,
  0xF8, 0x00, 0xFF, 0xFF, 0xFF,
  0xF8, 0x00, 0x7F, 0x00, 0xFF,
  0xF0, 0x00, 0x3F, 0x00, 0xFF,
  0xE0, 0x00, 0x1F, 0x00, 0xFF,
  0xC0, 0x00, 0x0F, 0x00, 0xFF,
  0xC0, 0x00, 0x0F, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xFF, 0x00, 0xFF,
  0xFE, 0x01, 0xE0, 0x00, 0x07,
  0xFE, 0x01, 0xE0, 0x00, 0x07,
  0xFE, 0x01, 0xF0, 0x00, 0x0F,
  0xFE, 0x01, 0xF8, 0x00, 0x1F,
  0xFE, 0x01, 0xFC, 0x00, 0x3F,
  0xFF, 0xFF, 0xFE, 0x00, 0x7F,
  0xFF, 0xFF, 0xFF, 0x00, 0xFF,
  0xFF, 0xFF, 0xFF, 0x80, 0xFF,
  0xFF, 0xFF, 0xFF, 0xC1, 0xFF,
  0xFF, 0xFF, 0xFF, 0xE3, 0xFF,
  0xFF, 0xFF, 0xFF, 0xE7, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};


// SettingsBitmap: 40x40 monochrome bitmap derived from the approved RoundedRaff icon reference.
// Stored in the inverse orientation required by GfxRenderer::drawIcon().
static const uint8_t SettingsBitmap[200] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xF0, 0x3F, 0xFF,
  0xFF, 0xFF, 0xF0, 0x1F, 0xFF,
  0xFF, 0xCF, 0xE0, 0x1F, 0xFF,
  0xFF, 0x87, 0xE0, 0x1F, 0xFF,
  0xFF, 0x03, 0x80, 0x1F, 0xFF,
  0xFE, 0x00, 0x00, 0x1F, 0xFF,
  0xFC, 0x00, 0x00, 0x07, 0xFF,
  0xFE, 0x00, 0x00, 0x03, 0x0F,
  0xFE, 0x00, 0x00, 0x00, 0x0F,
  0xFF, 0x00, 0x00, 0x00, 0x07,
  0xFF, 0x80, 0x00, 0x00, 0x07,
  0xFF, 0x00, 0x7F, 0x00, 0x03,
  0xFF, 0x00, 0xFF, 0xC0, 0x03,
  0xFE, 0x01, 0xFF, 0xC0, 0x03,
  0xE0, 0x03, 0xFF, 0xE0, 0x0F,
  0xC0, 0x03, 0xFF, 0xF0, 0x1F,
  0xC0, 0x07, 0xFF, 0xF0, 0x1F,
  0xC0, 0x07, 0xFF, 0xF0, 0x1F,
  0xC0, 0x07, 0xFF, 0xF0, 0x1F,
  0xC0, 0x07, 0xFF, 0xF0, 0x1F,
  0xC0, 0x03, 0xFF, 0xF0, 0x1F,
  0xE0, 0x03, 0xFF, 0xE0, 0x07,
  0xFE, 0x01, 0xFF, 0xC0, 0x03,
  0xFF, 0x00, 0xFF, 0x80, 0x03,
  0xFF, 0x00, 0x7F, 0x00, 0x03,
  0xFF, 0x00, 0x00, 0x00, 0x07,
  0xFF, 0x00, 0x00, 0x00, 0x07,
  0xFE, 0x00, 0x00, 0x00, 0x0F,
  0xFE, 0x00, 0x00, 0x03, 0xCF,
  0xFC, 0x00, 0x00, 0x0F, 0xFF,
  0xFE, 0x00, 0x00, 0x1F, 0xFF,
  0xFF, 0x03, 0xC0, 0x1F, 0xFF,
  0xFF, 0x87, 0xE0, 0x1F, 0xFF,
  0xFF, 0xEF, 0xE0, 0x1F, 0xFF,
  0xFF, 0xFF, 0xF0, 0x1F, 0xFF,
  0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};


// Draw text centered inside an explicit logical rectangle.
// Keep all panel-local text constrained to its own box.
void drawCenteredInBox(GfxRenderer& r, int fontId, int x, int width, int y,
                      const char* text, bool bold = false) {
  if (!text || !*text || width <= 0) return;
  const auto style = bold ? EpdFontFamily::BOLD : EpdFontFamily::REGULAR;
  const std::string safe = r.truncatedText(fontId, text, width, style);
  const int textWidth = r.getTextWidth(fontId, safe.c_str(), style);
  const int drawX = x + std::max(0, (width - textWidth) / 2);
  r.drawText(fontId, drawX, y, safe.c_str(), true, style);
}

void drawCalendar(GfxRenderer& r, const HomeRenderContext& h) {
  const int x = 20;
  const int y = 10;
  const int w = r.getScreenWidth() - 40;
  // Taller calendar reserves a top information lane for weather and countdown.
  const int height = 350;

  r.fillRoundedRect(x, y, w, height, kCalendarRadius, Color::White);
  r.drawRoundedRect(x, y, w, height, 2, kCalendarRadius, true);

  // Two-line status header, populated from the last validated calendar snapshot.
  const CalendarData* data = h.calendar;
  const std::string weatherLine1 = data && data->weatherValid
      ? data->city + ", " + std::to_string(data->temperatureC) + "°C (" +
            std::to_string(data->feelsLikeC) + "°C)"
      : "HÀ NỘI, --°C (--°C)";
  const std::string weatherLine2 = data && data->weatherValid
      ? std::to_string(data->minimumC) + "–" + std::to_string(data->maximumC) + "°C · " +
            std::to_string(data->humidityPercent) + "%"
      : "--–--°C · --%";
  const std::string countdownLine1 = data && data->countdownValid
      ? std::to_string(data->countdownDays) + " ngày" : "-- ngày";
  const std::string countdownLine2 = data && data->countdownValid
      ? data->countdownLabel : "đến Tết Âm lịch";

  const int statusHalfWidth = w / 2 - 18;
  const std::string safeWeather1 =
      r.truncatedText(kSmallFont, weatherLine1.c_str(), statusHalfWidth, EpdFontFamily::BOLD);
  const std::string safeWeather2 =
      r.truncatedText(kSmallFont, weatherLine2.c_str(), statusHalfWidth, EpdFontFamily::REGULAR);
  const std::string safeCountdown1 =
      r.truncatedText(kSmallFont, countdownLine1.c_str(), statusHalfWidth, EpdFontFamily::BOLD);
  const std::string safeCountdown2 =
      r.truncatedText(kSmallFont, countdownLine2.c_str(), statusHalfWidth, EpdFontFamily::BOLD);
  r.drawText(kSmallFont, x + 12, y + 25, safeWeather1.c_str(), true, EpdFontFamily::BOLD);
  r.drawText(kSmallFont, x + 12, y + 50, safeWeather2.c_str(), true, EpdFontFamily::REGULAR);

  const int countdownWidth1 =
      r.getTextWidth(kSmallFont, safeCountdown1.c_str(), EpdFontFamily::BOLD);
  const int countdownWidth2 =
      r.getTextWidth(kSmallFont, safeCountdown2.c_str(), EpdFontFamily::BOLD);
  r.drawText(kSmallFont, x + w - 12 - countdownWidth1, y + 25, safeCountdown1.c_str(), true,
             EpdFontFamily::BOLD);
  r.drawText(kSmallFont, x + w - 12 - countdownWidth2, y + 50, safeCountdown2.c_str(), true,
             EpdFontFamily::BOLD);

  const std::string monthText = data && data->valid
      ? "THÁNG " + std::to_string(data->month) : "THÁNG --";
  drawCenteredInBox(r, UI_12_FONT_ID, x + 8, w - 16, y + 88, monthText.c_str(), true);

  // Solar day: keep the bitmap in LOGICAL PORTRAIT orientation.
  // drawPixel() keeps the bitmap independent of the panel driver's raw layout.
  int dayValue = data && data->valid ? data->day : 1;
  dayValue = std::clamp(dayValue, 1, 31);

  const int tens = dayValue / 10;
  const int ones = dayValue % 10;
  constexpr int digitW = CalendarDayDigitWidth;
  constexpr int digitGap = 4;

  const int digitCount = dayValue >= 10 ? 2 : 1;
  const int groupW = digitCount * digitW + (digitCount - 1) * digitGap;
  const int groupX = x + (w - groupW) / 2;
  const int dayY = y + 125;

  const auto digitBitmap = [](int digit) -> const uint8_t* {
    static const uint8_t* const digits[] = {
        CalendarDayDigit0, CalendarDayDigit1, CalendarDayDigit2,
        CalendarDayDigit3, CalendarDayDigit4, CalendarDayDigit5,
        CalendarDayDigit6, CalendarDayDigit7, CalendarDayDigit8,
        CalendarDayDigit9};
    return digits[std::clamp(digit, 0, 9)];
  };

  const auto drawLogicalDigit =
      [&r](const uint8_t* bitmap, int px, int py) {
        constexpr int bytesPerRow = (CalendarDayDigitWidth + 7) / 8;
        for (int yy = 0; yy < CalendarDayDigitHeight; ++yy) {
          const uint8_t* row = bitmap + yy * bytesPerRow;
          for (int xx = 0; xx < CalendarDayDigitWidth; ++xx) {
            const uint8_t byte = row[xx >> 3];
            const uint8_t mask = static_cast<uint8_t>(0x80u >> (xx & 7));
            if (byte & mask) r.drawPixel(px + xx, py + yy, true);
          }
        }
      };

  if (digitCount == 1) {
    drawLogicalDigit(digitBitmap(ones), groupX, dayY);
  } else {
    drawLogicalDigit(digitBitmap(tens), groupX, dayY);
    drawLogicalDigit(digitBitmap(ones), groupX + digitW + digitGap, dayY);
  }

  const std::string weekdayText = data && data->valid ? data->weekdayText : "ĐANG CẬP NHẬT";
  const std::string lunarText = data && data->valid
      ? "Âm lịch: " + std::to_string(data->lunarDay) + " tháng " + std::to_string(data->lunarMonth)
      : "Âm lịch: --";
  drawCenteredInBox(r, UI_12_FONT_ID, x + 8, w - 16, y + 258, weekdayText.c_str(), true);
  drawCenteredInBox(r, UI_10_FONT_ID, x + 8, w - 16, y + 292, lunarText.c_str());
}

void drawOwner(GfxRenderer& r, int x, int y, int width,
                const HomeRenderContext& h) {
  const CalendarData* data = h.calendar;
  const char* kName = data && data->valid ? data->ownerName.c_str() : "Máy đọc sách này";
  const char* kPhone = data && data->valid ? data->ownerPhone.c_str() : "";
  const char* kEmail = data && data->valid ? data->ownerEmail.c_str() : "";

  // Owner is deliberately quiet: one size smaller than UI_10,
  // regular text, not bold.
  constexpr int ownerFont = SMALL_FONT_ID;
  constexpr int ownerLineGap = 18;

  const std::string name =
      r.truncatedText(ownerFont, kName, width, EpdFontFamily::REGULAR);
  const std::string phone =
      r.truncatedText(ownerFont, kPhone, width, EpdFontFamily::REGULAR);
  const std::string email =
      r.truncatedText(ownerFont, kEmail, width, EpdFontFamily::REGULAR);

  r.drawText(ownerFont, x, y, name.c_str(), true, EpdFontFamily::REGULAR);
  r.drawText(ownerFont, x, y + ownerLineGap, phone.c_str(), true,
             EpdFontFamily::REGULAR);
  r.drawText(ownerFont, x, y + ownerLineGap * 2, email.c_str(), true,
             EpdFontFamily::REGULAR);
}

void drawDemoCover(GfxRenderer& r, int x, int y, int w, int h) {
  // Minimal fallback cover: strong title area, simple geometry, quiet footer.
  r.fillRoundedRect(x, y, w, h, 5, Color::White);
  r.drawRoundedRect(x, y, w, h, 2, 5, true);

  const int titleH = h * 42 / 100;
  r.fillRoundedRect(x + 2, y + 2, w - 4, titleH, 3, Color::Black);
  r.fillRoundedRect(x + 2, y + titleH / 2, w - 4, titleH / 2, 0, Color::Black);

  const char* title1 = "BOOK";
  const char* title2 = "COVER";
  const int title1W = r.getTextWidth(kInfoFont, title1, EpdFontFamily::BOLD);
  const int title2W = r.getTextWidth(kInfoFont, title2, EpdFontFamily::BOLD);
  r.drawText(kInfoFont, x + (w - title1W) / 2, y + 34,
             title1, false, EpdFontFamily::BOLD);
  r.drawText(kInfoFont, x + (w - title2W) / 2, y + 54,
             title2, false, EpdFontFamily::BOLD);

  const int midY = y + titleH + (h - titleH) / 2;
  r.drawLine(x + 2, y + titleH, x + w / 2, midY, 2, true);
  r.drawLine(x + w / 2, midY, x + w - 2, y + titleH, 2, true);
  r.drawLine(x + 2, y + h - 42, x + w - 2, y + h - 42, 1, true);
  drawCenteredInBox(r, kSmallFont, x + 4, w - 8, y + h - 20,
                    "TANG THU  •  LIBRARY");
}
void drawBookInfo(GfxRenderer& r, int infoX, int infoY, int infoW,
                  const char* title, const char* author,
                  bool progressValid, int percentage,
                  int currentPage, int totalPages) {
  // Book title: bold, same body font size, up to six visual lines.
  // Each line is width-safe and truncated if necessary.
  constexpr int kTitleLines = 3;
  constexpr int kTitleLineGap = 20;
  constexpr int kAuthorGap = 8;
  constexpr int kProgressGap = 5;
  const auto titleLines = r.wrappedText(
      kInfoFont, title ? title : "", infoW, kTitleLines, EpdFontFamily::BOLD);

  int cursorY = infoY;
  for (const auto& line : titleLines) {
    const std::string safe =
        r.truncatedText(kInfoFont, line.c_str(), infoW, EpdFontFamily::BOLD);
    r.drawText(kInfoFont, infoX, cursorY, safe.c_str(), true,
               EpdFontFamily::BOLD);
    cursorY += kTitleLineGap;
  }
  if (author && *author) {
    cursorY += kAuthorGap;
    const std::string safeAuthor =
        r.truncatedText(kInfoFont, author, infoW, EpdFontFamily::REGULAR);
    r.drawText(kInfoFont, infoX, cursorY, safeAuthor.c_str(), true,
               EpdFontFamily::REGULAR);
  }

  // Keep progress close to the title/author block and reserve the lower
  // portion of the card for the owner details.
  const int progressY = infoY + 106;
  r.drawText(kInfoFont, infoX, progressY, "Tiến trình đọc", true,
             EpdFontFamily::BOLD);

  if (!progressValid) return;
  const int pct = std::clamp(percentage, 0, 100);
  const int barY = progressY + kProgressGap;
  const int barW = infoW;
  const int barH = 8;
  r.drawRoundedRect(infoX, barY, barW, barH, 1, 4, true);
  const int fillW = std::max(1, (barW - 2) * pct / 100);
  r.fillRoundedRect(infoX + 1, barY + 1, fillW, barH - 2, 1, Color::Black);
  const std::string pctText = std::to_string(pct) + "%";
  const int pctWidth =
      r.getTextWidth(kInfoFont, pctText.c_str(), EpdFontFamily::BOLD);
  const int metricsY = barY + 10;
  r.drawText(kInfoFont, infoX, metricsY, pctText.c_str(), true,
             EpdFontFamily::BOLD);

  // HomeRenderContext currently exposes only a percentage, not page counters.
  // Draw the page count only when a caller actually supplies valid values.
  if (currentPage <= 0 || totalPages <= 0) return;

  const std::string pages =
      std::to_string(currentPage) + " / " + std::to_string(totalPages) + " trang";
  const int pageWidth =
      r.getTextWidth(kInfoFont, pages.c_str(), EpdFontFamily::BOLD);
  const int pageX = infoX + infoW - pageWidth;
  const int minGap = 8;
  if (pageWidth + pctWidth + minGap <= infoW) {
    r.drawText(kInfoFont, pageX, metricsY, pages.c_str(), true,
               EpdFontFamily::BOLD);
  } else {
    const int remainingWidth = std::max(1, infoW - pctWidth - minGap);
    const std::string safePages =
        r.truncatedText(kInfoFont, pages.c_str(), remainingWidth,
                        EpdFontFamily::BOLD);
    const int safePageWidth =
        r.getTextWidth(kInfoFont, safePages.c_str(), EpdFontFamily::BOLD);
    r.drawText(kInfoFont, infoX + infoW - safePageWidth, metricsY,
               safePages.c_str(), true, EpdFontFamily::BOLD);
  }
}
void drawBookCard(GfxRenderer& r, const HomeRenderContext& h) {
  const int y = 365;
  const int height = 320;

  // Two independent panels, each with its own outline and black title band.
  constexpr int leftX = 20;
  constexpr int leftW = 205;
  constexpr int rightX = 235;
  constexpr int rightW = 225;
  constexpr int headerH = 36;
  constexpr int radius = 12;

  // Panel outlines.
  r.fillRoundedRect(leftX, y, leftW, height, radius, Color::White);
  r.drawRoundedRect(leftX, y, leftW, height, 2, radius, true);
  r.fillRoundedRect(rightX, y, rightW, height, radius, Color::White);
  r.drawRoundedRect(rightX, y, rightW, height, 2, radius, true);

  // Header bars are clipped visually to each panel and have square lower corners.
  r.fillRoundedRect(leftX + 1, y + 1, leftW - 2, headerH, 10, Color::Black);
  r.fillRoundedRect(leftX + 1, y + 18, leftW - 2, headerH - 17, 0, Color::Black);
  r.fillRoundedRect(rightX + 1, y + 1, rightW - 2, headerH, 10, Color::Black);
  r.fillRoundedRect(rightX + 1, y + 18, rightW - 2, headerH - 17, 0, Color::Black);

  const char* leftTitle = "ĐANG ĐỌC";
  const char* rightTitle = "THÔNG TIN";
  const int leftTextW =
      r.getTextWidth(kHeadingFont, leftTitle, EpdFontFamily::BOLD);
  const int rightTextW =
      r.getTextWidth(kHeadingFont, rightTitle, EpdFontFamily::BOLD);

  // drawText's y coordinate is the text top; keep the complete glyph inside
  // the 36px black band (the previous y+25 placed its lower half outside).
  r.drawText(kHeadingFont, leftX + (leftW - leftTextW) / 2, y + 8,
             leftTitle, false, EpdFontFamily::BOLD);
  r.drawText(kHeadingFont, rightX + (rightW - rightTextW) / 2, y + 8,
             rightTitle, false, EpdFontFamily::BOLD);

  // Left panel: extend the light-gray field almost to the bottom edge.
  // Center the cover vertically within this full-height field.
  constexpr int tileInset = 8;
  const int tileX = leftX + tileInset;
  const int tileY = y + headerH + 8;
  const int tileW = leftW - tileInset * 2;
  const int tileH = height - headerH - 16;
  const int coverW = tileW - 12;
  const int coverH = tileH - 12;
  const int coverX = tileX + (tileW - coverW) / 2;
  const int coverY = tileY + (tileH - coverH) / 2;

  r.fillRoundedRect(tileX, tileY, tileW, tileH, 12, Color::LightGray);

  // Right panel content stays inside its own frame.
  const int infoX = rightX + 12;
  const int infoW = rightW - 24;

  if (!h.recentBooks.empty()) {
    const RecentBook& book = h.recentBooks.front();
    bool hasCover = false;
    if (!book.coverBmpPath.empty()) {
      const std::string path = UITheme::getCoverThumbPath(book.coverBmpPath, coverH);
      HalFile file;
      if (Storage.openFileForRead("HOME", path, file)) {
        Bitmap bitmap(file);
        if (bitmap.parseHeaders() == BmpReaderError::Ok) {
          const int actualW = std::min(bitmap.getWidth(), coverW);
          const int cx = coverX + (coverW - actualW) / 2;
          r.drawBitmap(bitmap, cx, coverY, actualW, coverH);
          hasCover = true;
        }
        file.close();
      }
    }
    if (!hasCover) drawDemoCover(r, coverX, coverY, coverW, coverH);

    const bool progressValid = h.readingProgress >= 0;
    const int progressPercent = progressValid ? h.readingProgress : 0;
    drawBookInfo(r, infoX, y + 58, infoW,
                 book.title.c_str(), book.author.c_str(),
                 progressValid, progressPercent, 0, 0);

    r.drawLine(infoX, y + 250, infoX + infoW, y + 250, 1, true);
    drawOwner(r, infoX, y + 258, infoW, h);
    return;
  }

  drawDemoCover(r, coverX, coverY, coverW, coverH);
  drawBookInfo(r, infoX, y + 58, infoW,
               "Đọc sách mắt như đèn muôn năm", "Cao Bá Quát",
               true, 62, 173, 278);
  r.drawLine(infoX, y + 250, infoX + infoW, y + 250, 1, true);
  drawOwner(r, infoX, y + 258, infoW, h);
}
// RoundedRaff Home menu: six approved bitmap icons, icon-only.
// These are deliberately independent of CrossPoint's stock icon assets.
void drawHomeMenu(GfxRenderer& r, const HomeRenderContext& h) {
  // Six compact square-ish buttons occupy the band above hardware hints.
  constexpr int side = 12;
  constexpr int gap = 6;
  constexpr int top = 690;
  constexpr int height = 70;
  const int count = std::max(1, h.menuCount);
  const int available = r.getScreenWidth() - side * 2;
  const int buttonW = std::max(1, (available - gap * (count - 1)) / count);

  auto menuBitmap = [](UIIcon icon) -> const uint8_t* {
    switch (icon) {
      case Book: return BookBitmap;
      case Folder: return FolderBitmap;
      case Recent: return BookStackBitmap;
      case Library: return LibraryBitmap;
      case Transfer: return TransferBitmap;
      case Settings: return SettingsBitmap;
      default: return nullptr;
    }
  };

  constexpr int iconSize = 40;
  for (int i = 0; i < h.menuCount; ++i) {
    const int bx = side + i * (buttonW + gap);
    const bool selected = h.menuSelectedIndex == i;

    r.fillRoundedRect(bx, top, buttonW, height, kMenuRadius, Color::White);
    r.drawRoundedRect(bx, top, buttonW, height,
                      selected ? 3 : 1, kMenuRadius, true);

    const uint8_t* icon = menuBitmap(h.rowIcon(i));
    if (icon) {
      const int iconX = bx + (buttonW - iconSize) / 2;
      const int iconY = top + (height - iconSize) / 2;
      r.drawIcon(icon, iconX, iconY, iconSize);
    }
  }
}

}  // namespace


// Ported RoundedRaff Home composition. Navigation remains owned by HomeActivity.
void RoundedRaffTheme::drawHome(GfxRenderer& renderer, const HomeRenderContext& home) const {
  if (renderer.getScreenWidth() != 480 || renderer.getScreenHeight() != 800) {
    BaseTheme::drawHome(renderer, home);
    return;
  }
  drawCalendar(renderer, home);
  drawBookCard(renderer, home);
  drawHomeMenu(renderer, home);
}

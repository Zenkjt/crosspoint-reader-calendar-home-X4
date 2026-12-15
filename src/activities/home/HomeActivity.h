#pragma once
#include <functional>
#include <vector>

#include "./FileBrowserActivity.h"
#include "CrossPointSettings.h"
#include "RecentBooksStore.h"
#include "activities/Activity.h"
#include "components/CoverGridHomeUi.h"
#include "util/ButtonNavigator.h"

struct Rect;

class HomeActivity final : public Activity {
  std::unique_ptr<CoverGridHomeUi> coverGridUi;
  ButtonNavigator buttonNavigator;
  int selectorIndex = 0;
  bool recentsLoading = false;
  bool recentsLoaded = false;
  bool firstRenderDone = false;
  bool hasOpdsServers = false;
  bool hasPlugins = false;
  // RoundedRaff exposes only configured OPDS in its fourth menu position.
  // Other themes retain the existing Plugins-first slot policy.
  HomeMenuItem slotItem() const {
    if (SETTINGS.uiTheme == CrossPointSettings::ROUNDEDRAFF) {
      return hasOpdsServers ? HomeMenuItem::OPDS_BROWSER : HomeMenuItem::NONE;
    }
    if (hasPlugins) return HomeMenuItem::PLUGINS;
    return hasOpdsServers ? HomeMenuItem::OPDS_BROWSER : HomeMenuItem::NONE;
  }
  bool hasContinueReading = false;
  int continueReadingProgress = -1;
  int continueReadingCurrentPage = 0;
  int continueReadingTotalPages = 0;
  bool coverRendered = false;      // Track if cover has been rendered once
  bool coverBufferStored = false;  // Track if cover buffer is stored
  uint8_t* coverBuffer = nullptr;  // HomeActivity's own buffer for cover image
  size_t coverBufferSize = 0;      // Bytes allocated to coverBuffer
  // Output polarity the snapshot was taken in (night mode stores images pre-inverted).
  bool coverBufferInverted = false;
  // Logical rect last passed to drawRecentBookCover. The cover snapshot only
  // needs to cover this region, not the entire framebuffer, so we cache the
  // tile instead of all 48 KB. Set in render() before the call.
  int coverRectX = 0;
  int coverRectY = 0;
  int coverRectW = 0;
  int coverRectH = 0;
  std::vector<RecentBook> recentBooks;
  const HomeMenuItem initialMenuItem;
  const bool cleanInitialRefresh;

  // RoundedRaff menu order is Continue, Browse, Library, optional OPDS/Plugins,
  // Transfer, Settings. Continue is inserted by HomeActivity when a recent book exists.
  static int menuItemToIndex(HomeMenuItem item, HomeMenuItem slot) {
    if (SETTINGS.uiTheme == CrossPointSettings::ROUNDEDRAFF) {
      if (item == HomeMenuItem::FILE_BROWSER) return 0;
      if (item == HomeMenuItem::LIBRARY) return 1;
      if (slot != HomeMenuItem::NONE && item == slot) return 2;
      if (item == HomeMenuItem::PLUGINS) return 0;
      if (item == HomeMenuItem::FILE_TRANSFER || item == HomeMenuItem::OPDS_BROWSER)
        return slot == HomeMenuItem::NONE ? 2 : 3;
      if (item == HomeMenuItem::SETTINGS_MENU) return slot == HomeMenuItem::NONE ? 3 : 4;
      return 0;
    }

    int i = 0;
    if (item == HomeMenuItem::FILE_BROWSER) return i;
    ++i;
    if (item == HomeMenuItem::LIBRARY) return i;
    ++i;
    if (slot != HomeMenuItem::NONE && item == slot) return i;
    if (item == HomeMenuItem::PLUGINS) return 0;
    if (slot != HomeMenuItem::NONE) ++i;
    if (item == HomeMenuItem::FILE_TRANSFER || item == HomeMenuItem::OPDS_BROWSER) return i;
    ++i;
    if (item == HomeMenuItem::SETTINGS_MENU) return i;
    return 0;
  }

  static HomeMenuItem indexToMenuItem(int idx, HomeMenuItem slot) {
    if (SETTINGS.uiTheme == CrossPointSettings::ROUNDEDRAFF) {
      if (idx == 0) return HomeMenuItem::FILE_BROWSER;
      if (idx == 1) return HomeMenuItem::LIBRARY;
      if (slot != HomeMenuItem::NONE && idx == 2) return slot;
      if (idx == (slot == HomeMenuItem::NONE ? 2 : 3)) return HomeMenuItem::FILE_TRANSFER;
      if (idx == (slot == HomeMenuItem::NONE ? 3 : 4)) return HomeMenuItem::SETTINGS_MENU;
      return HomeMenuItem::NONE;
    }

    int i = 0;
    if (idx == i++) return HomeMenuItem::FILE_BROWSER;
    if (idx == i++) return HomeMenuItem::LIBRARY;
    if (slot != HomeMenuItem::NONE && idx == i++) return slot;
    if (idx == i++) return HomeMenuItem::FILE_TRANSFER;
    if (idx == i) return HomeMenuItem::SETTINGS_MENU;
    return HomeMenuItem::NONE;
  }
  void onRecentBookSelected(const std::string& path);
  void onFileBrowserOpen();
  void onLibraryOpen();
  void onSettingsOpen();
  void onFileTransferOpen();
  void onOpdsBrowserOpen();
  void onPluginsOpen();

  int getMenuItemCount() const;
  bool storeCoverBuffer();    // Store frame buffer for cover image
  bool restoreCoverBuffer();  // Restore frame buffer from stored cover
  void freeCoverBuffer();     // Free the stored cover buffer
  void loadRecentBooks(int maxBooks);
  // Returns whether a cover-grid book's cover changed (made, or found missing).
  bool loadRecentCovers(int coverHeight);
  void fillCoverGridFromLibrary();
  void resolveGridCoverPaths();
  void loadGridCover(RecentBook& book, int height, bool& showingLoading, Rect& popupRect);

 public:
  explicit HomeActivity(GfxRenderer& renderer, MappedInputManager& mappedInput,
                        HomeMenuItem initialMenuItemValue = HomeMenuItem::NONE, bool cleanInitialRefresh = false)
      : Activity("Home", renderer, mappedInput),
        initialMenuItem(initialMenuItemValue),
        cleanInitialRefresh(cleanInitialRefresh) {}
  void onEnter() override;
  void onExit() override;
  void loop() override;
  void render(RenderLock&&) override;
  bool isHomeActivity() const override { return true; }
};

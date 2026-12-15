#pragma once

#include <string>

struct BookProgressInfo {
  int percentage = -1;
  int currentPage = 0;
  int totalPages = 0;
};

// Saved reading progress, or -1 percentage when unavailable. Never builds reading caches.
BookProgressInfo loadBookProgressInfo(const std::string& path);
int loadBookProgress(const std::string& path);

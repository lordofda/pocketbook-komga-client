#pragma once

#include <QString>

struct ReaderRedrawState {
  QString path;
  QString title;
  QString status;
  int page = 0;
  int pageCount = 0;
  bool completed = false;
  bool chromeVisible = false;
  bool syncEnabled = false;
  bool cancelDownloadsEnabled = false;
};

bool shouldRedrawReader(const ReaderRedrawState &current, const ReaderRedrawState &next);

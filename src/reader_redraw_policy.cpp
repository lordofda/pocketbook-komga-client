#include "reader_redraw_policy.h"

bool shouldRedrawReader(const ReaderRedrawState &current, const ReaderRedrawState &next) {
  if (current.path != next.path || current.page != next.page ||
      current.pageCount != next.pageCount) {
    return true;
  }
  if (current.chromeVisible != next.chromeVisible || !next.chromeVisible) {
    return current.chromeVisible != next.chromeVisible;
  }
  return current.title != next.title || current.completed != next.completed ||
         current.status != next.status || current.syncEnabled != next.syncEnabled ||
         current.cancelDownloadsEnabled != next.cancelDownloadsEnabled;
}

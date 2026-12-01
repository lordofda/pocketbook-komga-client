#include <QtTest>

#include "reader_redraw_policy.h"

namespace {

ReaderRedrawState makeState() {
  ReaderRedrawState state;
  state.path = QStringLiteral("/cache/book/0001.jpg");
  state.title = QStringLiteral("Book");
  state.status = QStringLiteral("Downloading 10%");
  state.page = 3;
  state.pageCount = 10;
  state.completed = false;
  state.chromeVisible = false;
  state.syncEnabled = true;
  state.cancelDownloadsEnabled = false;
  return state;
}

}

class ReaderRedrawPolicyTest : public QObject {
  Q_OBJECT

 private slots:
  void unchangedStateDoesNotRedraw();
  void pageFieldsRedrawEvenWithHiddenChrome();
  void statusChangesDoNotRedrawWithHiddenChrome();
  void statusChangesRedrawWithVisibleChrome();
  void chromeVisibilityChangeRedraws();
};

void ReaderRedrawPolicyTest::unchangedStateDoesNotRedraw() {
  const ReaderRedrawState state = makeState();

  QVERIFY(!shouldRedrawReader(state, state));
}

void ReaderRedrawPolicyTest::pageFieldsRedrawEvenWithHiddenChrome() {
  const ReaderRedrawState current = makeState();

  ReaderRedrawState next = current;
  next.path = QStringLiteral("/cache/book/0002.jpg");
  QVERIFY(shouldRedrawReader(current, next));

  next = current;
  next.page = 4;
  QVERIFY(shouldRedrawReader(current, next));

  next = current;
  next.pageCount = 11;
  QVERIFY(shouldRedrawReader(current, next));
}

void ReaderRedrawPolicyTest::statusChangesDoNotRedrawWithHiddenChrome() {
  const ReaderRedrawState current = makeState();

  ReaderRedrawState next = current;
  next.title = QStringLiteral("Other book");
  QVERIFY(!shouldRedrawReader(current, next));

  next = current;
  next.completed = true;
  QVERIFY(!shouldRedrawReader(current, next));

  next = current;
  next.status = QStringLiteral("Downloading 90%");
  QVERIFY(!shouldRedrawReader(current, next));

  next = current;
  next.syncEnabled = false;
  QVERIFY(!shouldRedrawReader(current, next));

  next = current;
  next.cancelDownloadsEnabled = true;
  QVERIFY(!shouldRedrawReader(current, next));
}

void ReaderRedrawPolicyTest::statusChangesRedrawWithVisibleChrome() {
  ReaderRedrawState current = makeState();
  current.chromeVisible = true;

  ReaderRedrawState next = current;
  next.title = QStringLiteral("Other book");
  QVERIFY(shouldRedrawReader(current, next));

  next = current;
  next.completed = true;
  QVERIFY(shouldRedrawReader(current, next));

  next = current;
  next.status = QStringLiteral("Downloading 90%");
  QVERIFY(shouldRedrawReader(current, next));

  next = current;
  next.syncEnabled = false;
  QVERIFY(shouldRedrawReader(current, next));

  next = current;
  next.cancelDownloadsEnabled = true;
  QVERIFY(shouldRedrawReader(current, next));
}

void ReaderRedrawPolicyTest::chromeVisibilityChangeRedraws() {
  const ReaderRedrawState hidden = makeState();
  ReaderRedrawState visible = hidden;
  visible.chromeVisible = true;

  QVERIFY(shouldRedrawReader(hidden, visible));
  QVERIFY(shouldRedrawReader(visible, hidden));
}

QTEST_GUILESS_MAIN(ReaderRedrawPolicyTest)
#include "test_reader_redraw_policy.moc"

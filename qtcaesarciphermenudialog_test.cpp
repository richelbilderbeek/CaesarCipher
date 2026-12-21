#include "qtcaesarciphermenudialog.h"
#include <boost/test/unit_test.hpp>
#include <QApplication>
#include <QKeyEvent>
#include <QPushButton>
#include <QTimer>

namespace {
  /// Close the modal dialog that will be shown, so it does not block the test
  void close_next_modal_dialog()
  {
    QTimer::singleShot(100, []()
      {
        if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
      }
    );
  }
}

BOOST_AUTO_TEST_CASE(ribi_qtcaesarciphermenudialog_default_constructor)
{
  BOOST_CHECK_NO_THROW(ribi::QtCaesarCipherMenuDialog());
}

BOOST_AUTO_TEST_CASE(ribi_qtcaesarciphermenudialog_press_esc)
{
  ribi::QtCaesarCipherMenuDialog d;
  d.show();
  QKeyEvent other_key(QEvent::KeyPress,Qt::Key_A,Qt::NoModifier);
  d.keyPressEvent(&other_key);
  BOOST_CHECK(d.isVisible());
  QKeyEvent esc(QEvent::KeyPress,Qt::Key_Escape,Qt::NoModifier);
  d.keyPressEvent(&esc);
  BOOST_CHECK(!d.isVisible());
}

BOOST_AUTO_TEST_CASE(ribi_qtcaesarciphermenudialog_click_buttons)
{
  ribi::QtCaesarCipherMenuDialog d;
  d.show();
  close_next_modal_dialog();
  d.findChild<QPushButton*>("button_about")->click();
  close_next_modal_dialog();
  d.findChild<QPushButton*>("button_start")->click();
  BOOST_CHECK(d.isVisible());
  d.findChild<QPushButton*>("button_quit")->click();
  BOOST_CHECK(!d.isVisible());
}

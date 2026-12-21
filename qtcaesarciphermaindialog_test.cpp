#include "qtcaesarciphermaindialog.h"
#include <boost/test/unit_test.hpp>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>

BOOST_AUTO_TEST_CASE(ribi_QtCaesarCipherMainDialog_test)
{
  BOOST_CHECK_NO_THROW(ribi::QtCaesarCipherMainDialog());
}

BOOST_AUTO_TEST_CASE(ribi_QtCaesarCipherMainDialog_encrypt_and_deencrypt)
{
  ribi::QtCaesarCipherMainDialog d;
  QLineEdit * const plaintext = d.findChild<QLineEdit*>("edit_plaintext");
  QLineEdit * const encrypted = d.findChild<QLineEdit*>("edit_encrypted_text");
  QSpinBox * const key = d.findChild<QSpinBox*>("box_key");
  BOOST_REQUIRE(plaintext);
  BOOST_REQUIRE(encrypted);
  BOOST_REQUIRE(key);
  key->setValue(1);

  // Typing plain text encrypts it
  plaintext->setText("abc");
  BOOST_CHECK_EQUAL(encrypted->text().toStdString(), "bcd");

  // Typing encrypted text deencrypts it
  encrypted->setText("cde");
  BOOST_CHECK_EQUAL(plaintext->text().toStdString(), "bcd");

  // Clicking the buttons when the texts are already up to date changes nothing
  d.findChild<QPushButton*>("button_encrypt")->click();
  d.findChild<QPushButton*>("button_deencrypt")->click();
  BOOST_CHECK_EQUAL(plaintext->text().toStdString(), "bcd");
  BOOST_CHECK_EQUAL(encrypted->text().toStdString(), "cde");
}

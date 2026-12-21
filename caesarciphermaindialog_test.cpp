//---------------------------------------------------------------------------
/*
CaesarCipher, Caesar cipher tool
Copyright (C) 2014-2016 Richel Bilderbeek

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.
You should have received a copy of the GNU General Public License
along with this program. If not, see <http://www.gnu.org/licenses/>.
*/
//---------------------------------------------------------------------------
//From http://www.richelbilderbeek.nl/ToolCaesarCipher.htm
//---------------------------------------------------------------------------
#include "caesarciphermaindialog.h"
#include <boost/test/unit_test.hpp>

BOOST_AUTO_TEST_CASE(ribi_caesarcipher_maindialog_test)
{
  ribi::CaesarCipherMainDialog d;
  const std::string s = "helloworld";
  d.SetKey(123);
  d.SetPlainText(s);
  d.Encrypt();
  const std::string encrypted = d.GetEncryptedText();
  d.SetEncryptedText(encrypted);
  d.Deencrypt();
  const std::string deencrypted = d.GetPlainText();
  BOOST_CHECK_EQUAL(s, deencrypted);
}

BOOST_AUTO_TEST_CASE(ribi_caesarcipher_maindialog_get_key)
{
  ribi::CaesarCipherMainDialog d(3);
  BOOST_CHECK_EQUAL(d.GetKey(), 3);
  d.SetKey(5);
  BOOST_CHECK_EQUAL(d.GetKey(), 5);
  d.SetPlainText("abc");
  BOOST_CHECK_EQUAL(d.GetPlainText(), "abc");
}

BOOST_AUTO_TEST_CASE(ribi_caesarcipher_maindialog_unclean_text)
{
  ribi::CaesarCipherMainDialog d;
  d.SetPlainText("NOT CLEAN");
  d.Encrypt();
  BOOST_CHECK(d.GetEncryptedText().find("ERROR") != std::string::npos);
  d.SetEncryptedText("NOT CLEAN");
  d.Deencrypt();
  BOOST_CHECK(d.GetPlainText().find("ERROR") != std::string::npos);
}

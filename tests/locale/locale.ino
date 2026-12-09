/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * locale test
 */


// #include <locale.h> // includes "ASCII", "en_US.UTF-8" and "en_150.UTF-8"
#include <sl_SI_UTF_8_locale.h> // includes also sl_SI_UTF_8 locale
#include <iostream.h>
#include <vector.h>
#include <algorithm.h>
using namespace lstd;


void setup() {
  cout << "----- beginning of testing -----\n";

  locale us("en_US.UTF-8");
  locale eu("en_150.UTF-8");
  locale sl("sl_SI.UTF-8");


  cout << us.name() << " is using " << us.decimal_point() << " for decimal separator" << endl;
  cout << eu.name() << " is using " << eu.decimal_point() << " for decimal separator" << endl;
  cout << sl.name() << " is using " << sl.decimal_point() << " for decimal separator" << endl;


  // to_upper, to_lower
  char s[] = "Ščetkanje";
  sl.to_upper(s);
  cout << s << endl;
  sl.to_lower(s);
  cout << s << endl;
  String Ss(s);

  sl.to_upper(Ss);
  cout << Ss << endl;


  // comparison
  const char t[] = "sanjanje";
  int i = sl.strcoll(s, t);
  if (i > 0)
    cout << s << " > " << t << endl;
  else if (i < 0)
    cout << s << " < " << t << endl;
  else
    cout << s << " == " << t << endl;

  i = sl.strcoll(Ss, t);
  if (i > 0)
    cout << Ss << " > " << t << endl;
  else if (i < 0)
    cout << Ss << " < " << t << endl;
  else
    cout << Ss << " == " << t << endl;
 

  // algorithm
  vector<String> v( {"žaba", "čebelica", "ananas"} );
  sort(v.begin(), v.end(), [&sl](const String& a, const String& b) { return sl(a, b); } );
  cout << v << endl;


  // cin, cout
  cout << "π using locale " << cout.getloc().name() << " is " << M_PI << endl;
  cout.imbue(locale("sl_SI.UTF-8"));
  cout << "π using locale " << cout.getloc().name() << " is " << M_PI << endl;

  cin.imbue(locale("sl_SI.UTF-8"));
  cout << "Enter π\n";
  float f;
  cin >> f;
  cout << "You entered " << f << endl;

  // global locale
  locale::global() = locale("sl_SI.UTF-8");
  cout << "global locale is set to " << locale().name() << " if someone would like to use this feature\n";

  cout << "----- end of testing -----\n";
}

void loop() {

}

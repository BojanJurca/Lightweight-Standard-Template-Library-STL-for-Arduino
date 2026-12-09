/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Cstring and Utf8Cstring test
 */

#include <iostream.h>
#include <Cstring.h>
#include <Utf8Cstring.h>
using namespace lstd;

void setup() {
    cout << "----- beginning of testing -----\n";

    Cstring<25> s = "short text";
    cout << s << endl;
    if (s) cout << "   s is in valid state\n"; else cout << "   s error: " << s.errorFlags() << endl;

    s = "A " + s + " and  a longer text";
    cout << s << endl;
    if (s) cout << "   s is in valid state\n"; else cout << "   s error: " << s.errorFlags() << endl;

    s = "all I really need's a 🙂";
    cout << s << endl;
    if (s) cout << "   s is in valid state\n"; else cout << "   s error: " << s.errorFlags() << endl;

    Utf8Cstring<25> u = "all I really need's a 🙂";
    cout << u << endl;
    if (u) cout << "   u is in valid state\n"; else cout << "   u error: " << u.errorFlags() << endl;

    Utf8Cstring<30> t = "all I really need's a 🙂 ";
    // scan string with index
    for (int i = 0; t[i]; i++)
      cout << t[i] << endl;
    // scan string with UTF-8 iterator
    for (auto c : t)
      cout << c << endl;



    cout << "----- end of testing -----\n";
}

void loop() {

}

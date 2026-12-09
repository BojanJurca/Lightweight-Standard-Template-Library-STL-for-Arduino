// #include <locale.h>

/*
*   sl_SI_UTF_8_locale.h is added into the library to provite an example how to create one on your own.
*   Create your ony file according to this example and then include it in the project.    
*/

#include <sl_SI_UTF_8_locale.h>

#include <istream.h>
#include <ostream.h>
#include <list.h>
#include <algorithm.h>
using namespace lstd;


void setup () {

    // Optionally call:
    // cinit (); // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200 (9600 for AVR boards)


    // the following locales are available as son as locale.h is #included
    locale ascii("ASCII");
    locale us("en_US.UTF-8");
    locale eu("en_150.UTF-8");

    // you can use your own locale exactly the same way
    locale sl("sl_SI.UTF-8");

    cout << ascii.name() << " is using " << ascii.decimal_point() << " for decimal separator" << endl;
    cout << us.name() << " is using " << us.decimal_point() << " for decimal separator" << endl;
    cout << eu.name() << " is using " << eu.decimal_point() << " for decimal separator" << endl;
    cout << sl.name() << " is using " << sl.decimal_point() << " for decimal separator" << endl;


    // Convert case
    char s[] = "Ščetkanje";
    sl.to_upper(s);
    cout << s << endl;
    sl.to_lower(s);
    cout << s << endl;


    // Comparison
    String t = "sanjanje";
    int i = sl.strcoll(s, t);
    if (i > 0)
        cout << s << " > " << t << endl;
    else if (i < 0)
        cout << s << " < " << t << endl;
    else
        cout << s << " == " << t << endl;


    // algorithm
    list<String> l = {"žaba", "čebelica", "ananas"};
    sort(l.begin(), l.end(), [&sl](const String& a, const String& b) { return sl(a, b); } );
    cout << l << endl;


    // cin, cout streams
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

    #ifndef ARDUINO_ARCH_AVR
        setenv ("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1);
        tzset ();
        time_t currentTime = 1761600424;
        struct tm structuredCurrentTime;
        localtime_r (&currentTime, &structuredCurrentTime);
        cout << "\nThe time of writing this code is " << structuredCurrentTime << endl;
    #endif
}

void loop () {

}
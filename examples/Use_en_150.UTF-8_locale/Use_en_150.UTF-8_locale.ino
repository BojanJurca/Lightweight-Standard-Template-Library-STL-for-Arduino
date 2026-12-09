#include <locale.h>
#include <istream.h>
#include <ostream.h>
using namespace lstd;


void setup() {

    // Optionally call:
    // cinit(); // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200(9600 for AVR boards)

    cout << fixed << setprecision(6) << showpoint;

    cout << "\nUsing default locale " << locale::global().name() << endl;
    cout << "   Temperature of the Sun's photosphere is " << 5430 << " ℃\n";
    cout << "   Stefan-Boltzmann constant is " << 5.670374419 << " · 10⁻⁸ [W·m⁻²·K⁻⁴]\n";

    #ifndef ARDUINO_ARCH_AVR
        time_t currentTime = 1761600424;
        struct tm structuredCurrentTime;
        localtime_r(&currentTime, &structuredCurrentTime);
        cout << "   The time of writing this code is " << structuredCurrentTime << endl;
    #endif

    locale eu("en_150.UTF-8");
    cout.imbue(eu);

    cout << "\nUsing locale " << eu.name() << endl;
    cout << "   Temperature of the Sun's photosphere is " << 5430 << " ℃\n";
    cout << "   Stefan-Boltzmann constant is " << 5.670374419 << " · 10⁻⁸ [W·m⁻²·K⁻⁴]\n";

    #ifndef ARDUINO_ARCH_AVR
        time_t currentTime = 1761600424;
        struct tm structuredCurrentTime;
        localtime_r(&currentTime, &structuredCurrentTime);
        cout << "   The time of writing this code is " << structuredCurrentTime << endl;
    #endif


    cout << "   Please enter π using " << eu.name() << " locale: ";
    cin.imbue(eu);
    double d;
    cin >> d;
    cout << d <<( abs(3.14159265359 - d) < 0.01 ? " is close enough\n" : " is not π\n" );
}

void loop() {

}
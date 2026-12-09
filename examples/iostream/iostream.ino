// #include <istream.h>      // cin instance for Arduino
// #include <ostream.h>      // cout instance for Arduino
#include <iostream.h>     // cin add cout
using namespace lstd;


void setup () {
    
    // Optionally call:
    // cinit (); // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200 (9600 for AVR boards)


    cout << "Please enter integer number. ";
    int i = 0;
    cin >> i;
    cout << "You entered " << i << "." << endl;
}

void loop () {

}
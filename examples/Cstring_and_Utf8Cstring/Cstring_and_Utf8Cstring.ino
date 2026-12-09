#include <ostream.h>
#include <Cstring.h>
#include <Utf8Cstring.h>
using namespace lstd;

void setup () {

    // Optionally call:
    // cinit ();                                                 // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200 (9600 for AVR boards)


    // define string with max 30 characters (ending 0 is not included)
    Cstring<30> s = "Hello world!";

    // use it as C string ...
    cout << s << endl;
    int l = s.length();
    for (int i = 0; i < l ; i++)
        cout << s [i] << " ";
    cout << endl; 

    // ... or C++ string
    s += " Hello to you too!!!";
    cout << s << endl;

    // C++ functions
    size_t f = s.find ("!");
    if (f != npos)
        cout << "Found ! at position " << f << endl;

    // Arduino functions
    int i = s.indexOf ("ll");
    if (i >= 0)
        cout << "Found ll at position " << i << endl;

    // Check if the string is in error state (after many operations)    
    if (!s) {                                          
        signed char e = s.errorFlags ();                        
        cout << "Cstring error, flags: " << e << endl; 
         // You may want to check individual error flags (there are only 2 possible types of error flags for vectors) 
        if (e & err_overflow)    
            cout << "overflow\n";
        if (e & err_out_of_range)
            cout << "err_out_of_range\n";
        s.clearErrorFlags ();   
    }

    // UTF-8 awareness
    Utf8Cstring<30> u = "Hello 🌎!";
    cout << "length = " << u.length () << endl;
    cout << "characters = " << u.characters () << endl;
}

void loop () {

}

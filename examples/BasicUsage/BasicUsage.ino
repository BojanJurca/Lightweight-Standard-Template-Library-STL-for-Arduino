// #include <locale.h>
// #include <istream.h>
#include <ostream.h>
// #include <Cstring.h>
// #include <list.h>
#include <vector.h>
// #include <queue.h>
#include <map.h>
// #include <algorithm.h>
// #include <complex.h>
using namespace lstd;


void setup () {

    // Optionally call:
    // cinit (true);                                               // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200 (9600 for AVR boards)


    // Initialize vector with some Fibonacci numbers
    vector<int> Fibonacci ( { 0, 1, 1, 2, 3, 5 } );

    // Perform some vector operations
    Fibonacci.push_back (13);
    Fibonacci.push_back (21);

    // Check possible errors
    signed char e = Fibonacci.errorFlags ();                    // check if vector F is in error state
    if (e) {                                          
        cout << "Fibonacci error, flags: " << e << endl;                                      
        // you may want to check individual error flags (there are only 2 possible types of error flags for vectors)
        if (e & err_bad_alloc)    
            cout << "err_bad_alloc\n";         
        if (e & err_out_of_range) 
            cout << "err_out_of_range\n";

        Fibonacci.clearErrorFlags ();
    }

    // Output vector elements using index 
    for (size_t i = 0; i < Fibonacci.size (); i++)
        cout << Fibonacci [i] << " ";
    cout << endl;

    // Output vector elements using iterator
    for (auto f: Fibonacci)
        cout << f << " ";
    cout << endl;

    // Empty the vector and release its memory
    Fibonacci.clear (); // AVR boards are not very good at releasing the memory

    // Initialize map with some Morse codes
    lstd::map<char, String> Morse ({ {'A', "•–"}, {'B', "–•••"}, {'R', "•–•"}, {'D', "–••"}, {'U', "••–"}, {'I', "••"}, {'N', "–•"} });

    // Perform some map operations
    Morse ['O'] = "–––";
    Morse.erase ('B');

    // Use the map to translate latin script to Morse script
    char latin [] = "ARDUINO";
    for (int i = 0; latin [i]; i++)
        cout << Morse [latin [i]] << "   ";
    cout << endl;

    // Check possible errors
    /* signed char */ e = Morse.errorFlags ();                  // check if map is in error state
    if (e) {                                          
        cout << "Morse error, flags: " << e << endl; 
        // You may want to check individual error flags (there are only 3 possible types of error flags for maps)
        if (e & err_bad_alloc)
            cout << "err_bad_alloc\n";        
        if (e & err_out_of_range) 
            cout << "err_out_of_range\n";
        if (e & err_not_unique) 
            cout << "err_not_unique\n";

        Morse.clearErrorFlags ();
    }

    // Empty the map and release its memory
    Morse.clear (); // please note that AVR boards are not very good at releasing the memory
}

void loop () {

}

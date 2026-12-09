#include <ostream.h>
#include <vector.h>
#include <algorithm.h>
using namespace lstd;


void setup () {

    // Optionally call:
    // cinit ();                                                 // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200 (9600 for AVR boards)


    // Create and initialize vector with some Fibonacci numbers
    vector<int> Fibonacci = { 1, 1, 2, 3, 5, 8 };

    // Reserve enough vector's memory ahead to prevent later allocations
    Fibonacci.reserve (8);

    // Perform some vector operations
    Fibonacci.push_back (13);
    Fibonacci.push_back (34);

    // Check if the vector is in error state (after many operations) ...
    signed char e = Fibonacci.errorFlags ();                        
    if (e) {                                          
        cout << "vector error, flags: " << e << endl; 
         // You may want to check individual error flags (there are only 2 possible types of error flags for vectors) 
        if (e & err_bad_alloc)    
            cout << "err_bad_alloc\n";
        if (e & err_out_of_range) 
            cout << "err_out_of_range\n";
        Fibonacci.clearErrorFlags ();   
    }

    // ... or check success of each individual vector operation
    if (Fibonacci.push_back (21) != err_ok)
        cout << "err_bad_alloc\n"; // the only possible error for push_back () is err_bad_alloc

    cout << "The first element = " << Fibonacci.front () << endl;   // the first element in the vector
    cout << "The last element = " << Fibonacci.back () << endl;     // the last element in the vector
    auto f = find (Fibonacci.begin (), Fibonacci.end (), 13);       // find an element in the vector
    if (f != Fibonacci.end ())
        cout << "Found " << *f << endl;    

    cout << "There are " << Fibonacci.size () << " elements in the vector" << endl;
    // Use index to scan the vector
    for (size_t i = 0; i < Fibonacci.size (); i++)
        cout << Fibonacci [i] << "   ";
    cout << endl;
    // Use iterator to scan the vector
    for (auto f: Fibonacci)
        cout << f << "   ";
    cout << endl;
    // Display all the vector elements at once
    cout << Fibonacci << endl;

    // algorith.h functions for vectors
    auto m = max_element (Fibonacci.begin (), Fibonacci.end ());   // finding min, max elements
    if (m != Fibonacci.end ())                                     // if not empty
        cout << "Max element in the vector = " << *m << endl;

    cout << "Sorted: ";
    sort (Fibonacci.begin (), Fibonacci.end ());
    cout << Fibonacci << endl;

    // Empty the vector and release its memory
    Fibonacci.clear ();
}

void loop () {

}

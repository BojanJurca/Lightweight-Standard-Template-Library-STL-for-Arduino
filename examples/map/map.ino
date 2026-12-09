#include <ostream.h>      // cout instance for Arduino
#include <map.h>          // maps with error handling and ability to use PSRAM for Arduino


void setup () {

    // Optionally call:
    // cinit ();                                                 // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200 (9600 for AVR boards)

    // Create and initialize map with some translations
    lstd::map<const char *, const char *> Latin ( { {"deeds", "acta"},  {"not", "non"}, {"words", "verba"} } );

    // Perform some map operations, like inserting additional pairs 
    Latin.insert ( {"to", "ad"} );
    Latin.insert ( {"absurdity", "absurdum"} );
    // or use []
    Latin ["by"] = "de";
    Latin ["deed"] = "facto";


    // Check if the map is in error state (after many operations) ...
    signed char e = Latin.errorFlags ();                        
    if (e) {                                          
        lstd::cout << "map error, flags: " << e << lstd::endl; 

        // You may want to check individual error flags (there are only 3 possible types of error flags for maps)
        if (e & err_bad_alloc)    
            lstd::cout << "err_bad_alloc\n";        
        if (e & err_not_found) 
            lstd::cout << "err_not_found\n";
        if (e & err_not_unique) 
            lstd::cout << "err_not_unique\n";
        Latin.clearErrorFlags ();
    }

    // ... or check success of each individual map operation
    auto p = Latin.insert ( {"law", "jure"});
    if (p.second)
        lstd::cout << "insert succeded\n";
    else
        lstd::cout << "insert failed\n";


    // Use the map to (kind of) compose some Latin phrases
    lstd::cout << Latin ["deeds"] << " " << Latin ["not"] << " " << Latin ["words"] << lstd::endl;
    lstd::cout << Latin ["to"] << " " << Latin ["absurdity"] << lstd::endl;
    lstd::cout << Latin ["by"] << " " << Latin ["deed"] << lstd::endl;
    lstd::cout << Latin ["by"] << " " << Latin ["law"] << lstd::endl;

    // Finding min and max keys
    auto minIterator = Latin.begin ();
    auto endIterator = Latin.end ();
    if (minIterator != endIterator) {
        lstd::cout << "Min key = " << minIterator->first << lstd::endl;
        -- endIterator;
        lstd::cout << "Max key = " << endIterator->first << lstd::endl;
    }

    lstd::cout << "There are " << Latin.size () << " pairs in the map" << lstd::endl;
    // Use iterator to scan the map
    for (auto pair: Latin)
        lstd::cout << pair.first << "-" << pair.second << lstd::endl;
    // Display all the pairs at once
    lstd::cout << Latin << lstd::endl;

    // Empty the map and release its memory
    Latin.clear (); // please note that AVR boards are not very good at releasing the memory
}

void loop () {

}

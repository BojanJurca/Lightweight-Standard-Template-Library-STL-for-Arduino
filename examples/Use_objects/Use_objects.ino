/*
* Using structs and classes with lstd
*/

#include <vector.h>
#include <list.h>
// #include <deque.h>
// #include <queue.h>
// #include <circular_buffer.h>
#include <map.h>
using namespace lstd;

    // 1. If struct or class is trivially copyable mark it as such so 
    //    lstd library would know that construction can't fail
    struct location_t {
        double longitude;
        double latitude;
    };

    // 2. If struct or class is not trivially copyable two things are needed
    //    for lstd library to work reliably
    //      - bool operator that tells if construction succeeded
    //      - move constructor that does not fail under any circumstances
    struct extendedLocation_t {
        double longitude;
        double latitude;
        char *extendedInformation = nullptr;

        // bool operator that tells if construction succeeded
        explicit operator bool() const noexcept { return extendedInformation != nullptr; }

        // move constructor that does not fail under any circumstances
        extendedLocation_t(extendedLocation_t&& other) { 
            longitude = other.longitude; 
            latitude = other.latitude; 
            extendedInformation = other.extendedInformation;

            other.extendedInformation = nullptr;
        } 


        // destructor
        ~extendedLocation_t() {
            if (extendedInformation) {
                free(extendedInformation);
            }
        }        

        // if initializer_list is being used we also need a constructor from initializer_list
        extendedLocation_t(double longitude_, double latitude_, const char* info) : longitude(longitude_), latitude(latitude_) {
            if (info) {
                extendedInformation = strdup(info); // nullptr if out of memory
            }
        }
        // Copy constructor to copy extendedLocation_t from initializer list
        extendedLocation_t(const extendedLocation_t& other) : longitude(other.longitude), latitude(other.latitude) {
            if (other.extendedInformation) {
                extendedInformation = strdup(other.extendedInformation); // nullptr if out of memory
            }
        }

    
        extendedLocation_t() = default;
    };


void setup() {

    vector<location_t> locations = { {14.508577, 46.048853}, {-5.516131, 57.273983} };
    if (!locations) {
      // error ...
    }

    list<extendedLocation_t> extendedLocations = { {14.508577, 46.048853, "Ljubljana castle"}, {-5.516131, 57.273983, "Eilean Donan"} };
    if (!extendedLocations) {
      // error ...
    }

    lstd::map<const char*, location_t> nameToLocation = { { "Ljubljana castle", {14.508577, 46.048853} }, {"Eilean Donan", {-5.516131, 57.273983} } };
    if (!nameToLocation) {
      // error ...
    }

}

void loop() {

}

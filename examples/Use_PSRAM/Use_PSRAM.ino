#include <ostream.h>
#include <vector.h>
#include <deque.h>
#include <list.h>
#include <map.h>
using namespace lstd;


template<typename T>
class PSRAM_allocator {
    public:

        T* allocate(size_t n) {
            // cout << "         Allocating " << n * sizeof(T) << " bytes for " << n << " elements ...\n";
            void* p = ps_malloc(n * sizeof(T));
            return static_cast<T*>(p);
        }

        void deallocate(T* ptr, size_t n) {
            // cout << "         Deallocating memory of " << n << " elements ...\n";
            free(ptr);
        }

        T* reallocate(T* ptr, size_t n) {
            // cout << "         Reallocating memory for " << n << " elements ...\n";
            void* p = ps_realloc(ptr, n * sizeof(T));
            return static_cast<T*>(p);
        }
};


void setup () {

    // Optionally call:
    // cinit ();                                                 // three optional arguments: bool waitForSerial = false, unsigned int waitAfterSerial = 100 [ms], unsigned int serialSpeed = 115200 (9600 for AVR boards)

    deque<int, PSRAM_allocator> dFibonacci ( { 1, 1, 2, 3 } );

    vector<int, PSRAM_allocator> vFibonacci ( { 1, 1, 2, 3, 5 } );

    list<int, PSRAM_allocator> lFibonacci ( { 1, 1, 2, 3, 5, 8 } );

    lstd::map<const char *, const char *, lstd::compare<const char*>, PSRAM_allocator> mLatin ( { {"deeds", "acta"}, {"not", "non"}, {"words", "verba"} } );
}


void loop () {

}

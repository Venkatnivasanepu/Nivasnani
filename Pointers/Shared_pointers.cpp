#include <iostream>
#include <utility>

using namespace std;

template <typename T>
class sharedptr {
private:
    T* res;
    int* counter; // Non-static heap pointer so reference count is shared per resource [00:11:23]

    // Private helper to increment reference count [00:16:42]
    void incrementcounter() {
        if (counter) {
            (*counter)++;
        }
    }

    // Private helper to decrement count and free memory when it hits 0 [00:17:41]
    void decrementcounter() {
        if (counter) {
            (*counter)--;
            if ((*counter) == 0) {
                if (res) {
                    delete res;
                    res = nullptr;
                }
                delete counter;
                counter = nullptr;
            }
        }
    }

public:
    // 1. Default & Parameterized Constructor combined [00:13:55]
    sharedptr(T* ptr = nullptr) : res(ptr), counter(new int(1)) {
        cout << "ctor was called\n";
    }

    // 2. Copy Constructor [00:15:35]
    sharedptr(const sharedptr<T>& ptr) {
        res = ptr.res;
        counter = ptr.counter;
        incrementcounter();
    }

    // 3. Copy Assignment Operator [00:20:26]
    sharedptr<T>& operator=(const sharedptr<T>& ptr) {
        if (this != &ptr) {                 // Self-assignment guard [00:21:12]
            decrementcounter();             // Release current resource first [00:22:14]
            res = ptr.res;
            counter = ptr.counter;
            incrementcounter();             // Increment new resource count [00:22:59]
        }
        return *this;
    }

    // 4. Move Copy Constructor [00:23:17]
    sharedptr(sharedptr<T>&& ptr) noexcept {
        res = ptr.res;
        counter = ptr.counter;
        // Ownership is transferred (net count change is 0), so null out source [00:24:12]
        ptr.res = nullptr;
        ptr.counter = nullptr;
    }

    // 5. Move Assignment Operator [00:25:11]
    sharedptr<T>& operator=(sharedptr<T>&& ptr) noexcept {
        if (this != &ptr) {
            decrementcounter();             // Release current resource [00:25:27]
            res = ptr.res;
            counter = ptr.counter;
            ptr.res = nullptr;              // Null out source [00:26:10]
            ptr.counter = nullptr;
        }
        return *this;
    }

    // 6. Reset Resource [00:26:38]
    void reset(T* ptr = nullptr) {
        decrementcounter();
        res = ptr;
        counter = new int(1);
    }

    // 7. Get Reference Count [00:28:01]
    int get_count() const {
        if (counter) {
            return (*counter);
        }
        return -1;
    }

    // 8. Arrow Operator (->) [00:28:32]
    T* operator->() {
        return res;
    }

    // 9. Dereference Operator (*) [00:28:52]
    T& operator*() {
        return (*res);
    }

    // 10. Get Raw Pointer [00:30:18]
    T* get() {
        return res;
    }

    // 11. Destructor [00:30:28]
    ~sharedptr() {
        decrementcounter();
    }
};

// Example Usage [00:00:37]
int main() {
    sharedptr<int> ptr1;                    // Default constructor (count = 1)
    sharedptr<int> ptr2(new int(10));       // Parameterized constructor (count = 1)
    sharedptr<int> ptr3(ptr2);              // Copy constructor (ptr2 & ptr3 count = 2)

    ptr3 = ptr2;                            // Self/same-resource copy assignment

    sharedptr<int> ptr4(move(ptr1));        // Move copy constructor
    ptr2 = move(ptr3);                      // Move assignment operator (ptr3 becomes null, count = 1)

    cout << "Value: " << *ptr2 << endl;     // Dereference operator * (prints 10)
    cout << "Count: " << ptr2.get_count() << endl; // Prints 1

    ptr1.reset();                           // Resets to nullptr
    ptr1.reset(new int(5));                 // Resets to new resource (count = 1)
    int* raw = ptr1.get();                  // Returns raw pointer

    return 0;                               // Destructors decrement counts and free memory
}
#include <iostream>
#include <utility>

using namespace std;

template <typename T>
class uniqueptr {
private:
    T* res;

public:
    // 1. Parameterized / Default Constructor [00:19:18]
    uniqueptr(T* a = nullptr) : res(a) {
        cout << "ctor\n";
    }

    // 2. Delete Copy Constructor (enforces exclusive ownership) [00:20:12]
    uniqueptr(const uniqueptr<T>& ptr) = delete;

    // 3. Delete Copy Assignment Operator [00:20:58]
    uniqueptr<T>& operator=(const uniqueptr<T>& ptr) = delete;

    // 4. Move Constructor (transfers ownership) [00:21:41]
    uniqueptr(uniqueptr<T>&& ptr) noexcept {
        res = ptr.res;
        ptr.res = nullptr;
    }

    // 5. Move Assignment Operator [00:23:30]
    uniqueptr<T>& operator=(uniqueptr<T>&& ptr) noexcept {
        if (this != &ptr) {             // Self-assignment check [00:24:06]
            if (res) {
                delete res;             // Free existing resource [00:25:28]
            }
            res = ptr.res;              // Transfer ownership [00:24:53]
            ptr.res = nullptr;          // Null out source pointer [00:25:59]
        }
        return *this;
    }

    // 6. Arrow Operator (->) [00:26:19]
    T* operator->() {
        return res;
    }

    // 7. Dereference Operator (*) [00:27:01]
    T& operator*() {
        return *res;
    }

    // 8. Get Raw Pointer [00:27:31]
    T* get() {
        return res;
    }

    // 9. Reset Resource [00:27:54]
    void reset(T* newres = nullptr) {
        if (res) {
            delete res;
        }
        res = newres;
    }

    // 10. Destructor (RAII automatic cleanup) [00:29:15]
    ~uniqueptr() {
        cout << "dtor\n";
        if (res) {
            delete res;
            res = nullptr;
        }
    }
};

// Example Usage [00:12:53]
int main() {
    uniqueptr<int> ptr1(new int(2));

    // Compilation errors (copying is disabled) [00:13:35]:
    // uniqueptr<int> ptr2(ptr1);
    // uniqueptr<int> ptr3 = ptr1;

    uniqueptr<int> ptr4(new int(500));
    // ptr4 = ptr3; // Compilation error

    // Transfer ownership using std::move [00:15:21]
    uniqueptr<int> ptr3 = move(ptr1);
    ptr4 = move(ptr3);

    // Pointer-like operations [00:16:13]
    // ptr4->func();             // Calls operator-> (for class/struct types)
    cout << *ptr4 << endl;       // Dereference operator * (prints 2) [00:32:28]
    int* raw = ptr4.get();       // Returns raw pointer [00:17:08]
    ptr4.reset(new int(30));     // Deletes 2, points to 30 [00:17:30]

    return 0;
}
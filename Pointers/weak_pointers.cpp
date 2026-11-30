#include <iostream>
#include <utility>

using namespace std;

// Forward declaration
template <typename T>
class weakptr;

// Control Block shared between sharedptr and weakptr
struct ControlBlock {
    int shared_count;
    int weak_count;

    ControlBlock(int s = 1, int w = 0) : shared_count(s), weak_count(w) {}
};

template <typename T>
class sharedptr {
private:
    T* res;
    ControlBlock* cb;

    void increment_shared() {
        if (cb) {
            cb->shared_count++;
        }
    }

    void decrement_shared() {
        if (cb) {
            cb->shared_count--;
            if (cb->shared_count == 0) {
                if (res) {
                    delete res;
                    res = nullptr;
                }
                // Only delete the ControlBlock if no weakptrs are still observing it
                if (cb->weak_count == 0) {
                    delete cb;
                    cb = nullptr;
                }
            }
        }
    }

    // Private constructor used by weakptr::lock()
    sharedptr(T* ptr, ControlBlock* control) : res(ptr), cb(control) {
        increment_shared();
    }

public:
    // 1. Default & Parameterized Constructor
    sharedptr(T* ptr = nullptr) : res(ptr) {
        cb = ptr ? new ControlBlock(1, 0) : nullptr;
    }

    // 2. Copy Constructor
    sharedptr(const sharedptr<T>& ptr) {
        res = ptr.res;
        cb = ptr.cb;
        increment_shared();
    }

    // 3. Copy Assignment Operator
    sharedptr<T>& operator=(const sharedptr<T>& ptr) {
        if (this != &ptr) {
            decrement_shared();
            res = ptr.res;
            cb = ptr.cb;
            increment_shared();
        }
        return *this;
    }

    // 4. Move Constructor
    sharedptr(sharedptr<T>&& ptr) noexcept {
        res = ptr.res;
        cb = ptr.cb;
        ptr.res = nullptr;
        ptr.cb = nullptr;
    }

    // 5. Move Assignment Operator
    sharedptr<T>& operator=(sharedptr<T>&& ptr) noexcept {
        if (this != &ptr) {
            decrement_shared();
            res = ptr.res;
            cb = ptr.cb;
            ptr.res = nullptr;
            ptr.cb = nullptr;
        }
        return *this;
    }

    int use_count() const {
        return cb ? cb->shared_count : 0;
    }

    T* operator->() { return res; }
    T& operator*() { return *res; }
    T* get() { return res; }

    // 6. Destructor
    ~sharedptr() {
        decrement_shared();
    }

    friend class weakptr<T>;
};

template <typename T>
class weakptr {
private:
    T* res;
    ControlBlock* cb;

    void increment_weak() {
        if (cb) {
            cb->weak_count++;
        }
    }

    void decrement_weak() {
        if (cb) {
            cb->weak_count--;
            // Delete ControlBlock if both shared and weak owners are 0
            if (cb->shared_count == 0 && cb->weak_count == 0) {
                delete cb;
                cb = nullptr;
            }
        }
    }

public:
    // 1. Default Constructor
    weakptr() : res(nullptr), cb(nullptr) {}

    // 2. Construct from sharedptr (main way to create a weakptr)
    weakptr(const sharedptr<T>& sptr) {
        res = sptr.res;
        cb = sptr.cb;
        increment_weak();
    }

    // 3. Copy Constructor
    weakptr(const weakptr<T>& wptr) {
        res = wptr.res;
        cb = wptr.cb;
        increment_weak();
    }

    // 4. Copy Assignment Operator (from weakptr)
    weakptr<T>& operator=(const weakptr<T>& wptr) {
        if (this != &wptr) {
            decrement_weak();
            res = wptr.res;
            cb = wptr.cb;
            increment_weak();
        }
        return *this;
    }

    // 5. Copy Assignment Operator (from sharedptr)
    weakptr<T>& operator=(const sharedptr<T>& sptr) {
        decrement_weak();
        res = sptr.res;
        cb = sptr.cb;
        increment_weak();
        return *this;
    }

    // 6. Move Constructor
    weakptr(weakptr<T>&& wptr) noexcept {
        res = wptr.res;
        cb = wptr.cb;
        wptr.res = nullptr;
        wptr.cb = nullptr;
    }

    // 7. Move Assignment Operator
    weakptr<T>& operator=(weakptr<T>&& wptr) noexcept {
        if (this != &wptr) {
            decrement_weak();
            res = wptr.res;
            cb = wptr.cb;
            wptr.res = nullptr;
            wptr.cb = nullptr;
        }
        return *this;
    }

    // 8. Check if the managed object has already been deleted
    bool expired() const {
        return !cb || cb->shared_count == 0;
    }

    // 9. Get active sharedptr count
    int use_count() const {
        return cb ? cb->shared_count : 0;
    }

    // 10. Safely promote weakptr to a sharedptr if resource is still alive
    sharedptr<T> lock() const {
        if (expired()) {
            return sharedptr<T>(); // Returns empty sharedptr
        }
        return sharedptr<T>(res, cb);
    }

    // 11. Reset weakptr
    void reset() {
        decrement_weak();
        res = nullptr;
        cb = nullptr;
    }

    // 12. Destructor
    ~weakptr() {
        decrement_weak();
    }
};

// Example Usage
int main() {
    weakptr<int> wptr;

    {
        sharedptr<int> sptr1(new int(42));
        wptr = sptr1; // weak_count becomes 1, shared_count stays 1

        cout << "Expired: " << wptr.expired() << endl;       // 0 (false)
        cout << "Use count: " << wptr.use_count() << endl;   // 1

        // Access data safely using lock()
        sharedptr<int> sptr2 = wptr.lock();
        if (sptr2.get() != nullptr) {
            cout << "Value via lock(): " << *sptr2 << endl;  // 42
            cout << "Use count inside lock: " << wptr.use_count() << endl; // 2
        }
    } // sptr1 and sptr2 go out of scope -> int(42) is deleted, ControlBlock stays alive for wptr

    cout << "Expired after scope: " << wptr.expired() << endl; // 1 (true)

    sharedptr<int> sptr3 = wptr.lock(); // Safely returns nullptr instead of dangling pointer
    if (sptr3.get() == nullptr) {
        cout << "Resource no longer exists!" << endl;
    }

    return 0; // wptr destructor deletes the ControlBlock
}
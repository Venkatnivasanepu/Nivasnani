#include <iostream>
#include <utility>

using namespace std;

class Vector {
private:
    int* res;
    unsigned int len;   // Number of elements currently stored (size)
    unsigned int cap;   // Total allocated storage capacity

    // Helper function to double capacity when full
    void reallocate(unsigned int newCap) {
        int* temp = new int[newCap];
        for (unsigned int i = 0; i < len; ++i) {
            temp[i] = res[i];
        }
        delete[] res;
        res = temp;
        cap = newCap;
    }

public:
    // 1. Default Constructor
    Vector() : res(nullptr), len(0), cap(0) {}

    // 2. Parameterized Constructor (creates a vector of given size, initialized to 0)
    Vector(unsigned int size) {
        len = size;
        cap = size;
        if (cap > 0) {
            res = new int[cap]();
        } else {
            res = nullptr;
        }
    }

    // 3. Copy Constructor
    Vector(const Vector& vec) {
        len = vec.len;
        cap = vec.cap;
        if (cap > 0) {
            res = new int[cap];
            for (unsigned int i = 0; i < len; ++i) {
                res[i] = vec.res[i];
            }
        } else {
            res = nullptr;
        }
    }

    // 4. Move Constructor (C++11)
    Vector(Vector&& vec) noexcept {
        len = vec.len;
        cap = vec.cap;
        res = vec.res;

        vec.res = nullptr;
        vec.len = 0;
        vec.cap = 0;
    }

    // 5. Copy Assignment Operator (Direct allocation without Swap)
    Vector& operator=(const Vector& vec) {
        if (this != &vec) {                   // Self-assignment check
            int* temp = res;                  // Save old resource
            len = vec.len;
            cap = vec.cap;

            if (cap > 0) {
                res = new int[cap];           // Allocate new memory first
                for (unsigned int i = 0; i < len; ++i) {
                    res[i] = vec.res[i];
                }
            } else {
                res = nullptr;
            }

            delete[] temp;                    // Delete old memory safely
        }
        return *this;
    }

    // 6. Push Back (dynamic resizing)
    void push_back(int val) {
        if (len == cap) {
            unsigned int newCap = (cap == 0) ? 1 : cap * 2;
            reallocate(newCap);
        }
        res[len++] = val;
    }

    // 7. Pop Back
    void pop_back() {
        if (len > 0) {
            --len;
        }
    }

    // 8. Subscript Operators []
    int& operator[](unsigned int index) {
        return res[index];
    }

    const int& operator[](unsigned int index) const {
        return res[index];
    }

    // 9. Size and Capacity Getters
    unsigned int size() const {
        return len;
    }

    unsigned int capacity() const {
        return cap;
    }

    // 10. Destructor
    ~Vector() {
        if (res) {
            delete[] res;
            res = nullptr;
            len = 0;
            cap = 0;
        }
    }

    // Friend declarations for I/O operators
    friend ostream& operator<<(ostream& out, const Vector& vec);
    friend istream& operator>>(istream& in, Vector& vec);
};

// Overloaded Output Operator
ostream& operator<<(ostream& out, const Vector& vec) {
    for (unsigned int i = 0; i < vec.len; ++i) {
        out << vec.res[i] << (i + 1 < vec.len ? " " : "");
    }
    return out;
}

// Overloaded Input Operator (reads elements up to vec.len)
istream& operator>>(istream& in, Vector& vec) {
    for (unsigned int i = 0; i < vec.len; ++i) {
        in >> vec.res[i];
    }
    return in;
}

// Example Usage
int main() {
    Vector v1;                    // Default constructor (size = 0, capacity = 0)
    v1.push_back(10);             // Capacity becomes 1
    v1.push_back(20);             // Capacity becomes 2
    v1.push_back(30);             // Capacity becomes 4

    cout << v1 << endl;           // Prints: 10 20 30
    cout << "Size: " << v1.size() << ", Cap: " << v1.capacity() << endl;

    v1[1] = 99;                   // Non-const operator[]
    v1.pop_back();                // Removes 30 (size becomes 2, cap stays 4)

    Vector v2 = v1;               // Copy constructor
    Vector v3;
    v3 = v2;                      // Copy assignment operator
    Vector v4 = move(v1);         // Move constructor

    return 0;
}
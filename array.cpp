#include <iostream>
#include <utility>

using namespace std;

class Array {
private:
    int* res;
    unsigned int len;

public:
    // 1. Default Constructor
    Array() : res(nullptr), len(0) {}

    // 2. Parameterized Constructor (creates an array of given size, initialized to 0)
    Array(unsigned int size) {
        len = size;
        if (len > 0) {
            res = new int[len](); // () zero-initializes all elements
        } else {
            res = nullptr;
        }
    }

    // 3. Copy Constructor
    Array(const Array& arr) {
        len = arr.len;
        if (len > 0) {
            res = new int[len];
            for (unsigned int i = 0; i < len; ++i) {
                res[i] = arr.res[i];
            }
        } else {
            res = nullptr;
        }
    }

    // 4. Move Constructor (C++11)
    Array(Array&& arr) noexcept {
        len = arr.len;
        res = arr.res;
        arr.res = nullptr;
        arr.len = 0;
    }

    // 5. Copy Assignment Operator (Direct allocation without Swap)
    Array& operator=(const Array& arr) {
        if (this != &arr) {                   // Self-assignment check
            int* temp = res;                  // Save old resource
            len = arr.len;
            
            if (len > 0) {
                res = new int[len];           // Allocate new memory first
                for (unsigned int i = 0; i < len; ++i) {
                    res[i] = arr.res[i];
                }
            } else {
                res = nullptr;
            }
            
            delete[] temp;                    // Delete old memory safely
        }
        return *this;
    }

    // 6. Subscript Operator [] (essential for accessing/modifying array elements)
    int& operator[](unsigned int index) {
        return res[index];
    }

    // Const Subscript Operator [] (for read-only access on const Array objects)
    const int& operator[](unsigned int index) const {
        return res[index];
    }

    // 7. Length / Size Getter
    unsigned int length() const {
        return len;
    }

    // 8. Destructor
    ~Array() {
        if (res) {
            delete[] res;
            res = nullptr;
            len = 0;
        }
    }

    // Friend declarations for I/O operators
    friend ostream& operator<<(ostream& out, const Array& arr);
    friend istream& operator>>(istream& in, Array& arr);
};

// Overloaded Output Operator (prints elements space-separated)
ostream& operator<<(ostream& out, const Array& arr) {
    for (unsigned int i = 0; i < arr.len; ++i) {
        out << arr.res[i] << (i + 1 < arr.len ? " " : "");
    }
    return out;
}

// Overloaded Input Operator (reads elements up to arr.len)
istream& operator>>(istream& in, Array& arr) {
    for (unsigned int i = 0; i < arr.len; ++i) {
        in >> arr.res[i];
    }
    return in;
}

// Example Usage
int main() {
    Array arr1;                   // Default constructor
    Array arr2(5);                // Parameterized constructor (size 5)
    
    cin >> arr2;                  // Overloaded >> operator (reads 5 integers)
    cout << arr2 << endl;         // Overloaded << operator
    
    arr2[0] = 99;                 // Subscript operator []
    
    Array arr3 = arr2;            // Copy constructor
    arr1 = arr3;                  // Copy assignment operator
    int size = arr2.length();     // Length method
    
    Array arr4 = move(arr2);      // Move constructor

    return 0;
}
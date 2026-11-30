#include <iostream>
#include <cstring>
#include <utility>

using namespace std;

class String {
private:
    char* res;
    unsigned int len;

public:
    // 1. Default Constructor [00:08:58]
    String() : res(nullptr), len(0) {}

    // 2. Parameterized Constructor [00:13:24]
    String(const char* ch) {
        len = strlen(ch);
        res = new char[len + 1];
        strcpy(res, ch);
    }

    // 3. Copy Constructor [00:15:28]
    String(const String& str) {
        len = str.len;
        res = new char[len + 1];
        strcpy(res, str.res);
    }

    // 4. Move Constructor (C++11) [00:42:38]
    String(String&& str) noexcept {
        len = str.len;
        res = str.res;
        str.res = nullptr;
        str.len = 0;
    }

    // 5. Copy Assignment Operator (Direct allocation without Swap) [00:20:36]
    String& operator=(const String& str) {
        if (this != &str) {               // Self-assignment check [00:21:24]
            char* temp = res;              // Save old resource [00:33:39]
            len = str.len;
            res = new char[len + 1];       // Allocate new memory first [00:34:03]
            strcpy(res, str.res);
            delete[] temp;                 // Delete old memory safely [00:34:16]
        }
        return *this;
    }

    // 6. Length Getter [00:24:47]
    unsigned int length() const {
        return len;
    }

    // 7. Destructor [00:45:22]
    ~String() {
        if (res) {
            delete[] res;
            res = nullptr;
            len = 0;
        }
    }

    // Friend declarations for I/O operators [00:30:20]
    friend ostream& operator<<(ostream& out, const String& str);
    friend istream& operator>>(istream& in, String& str);
};

// Overloaded Output Operator [00:26:44]
ostream& operator<<(ostream& out, const String& str) {
    if (str.res) {
        out << str.res;
    }
    return out;
}

// Overloaded Input Operator [00:31:10]
istream& operator>>(istream& in, String& str) {
    char buffer[1000];
    in >> buffer;
    str = String(buffer);
    return in;
}

// Example Usage [00:02:46]
int main() {
    String str1;                  // Default constructor
    String str2 = "hello";        // Parameterized constructor
    String str3 = str1;           // Copy constructor
    str3 = str2;                  // Copy assignment operator
    int len = str2.length();      // Length method
    cout << str2 << endl;         // Overloaded << operator
    cin >> str1;                  // Overloaded >> operator
    String str5(str1);            // Copy constructor
    String str6 = move(str2);     // Move constructor

    return 0;
}
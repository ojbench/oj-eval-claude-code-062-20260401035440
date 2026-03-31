#include <iostream>
#include <cstring>
#include "MemoryRiver.hpp"

using namespace std;

// Test structure
struct TestData {
    int id;
    char name[50];
    double value;

    TestData() : id(0), value(0.0) {
        memset(name, 0, sizeof(name));
    }

    TestData(int i, const char* n, double v) : id(i), value(v) {
        strncpy(name, n, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';
    }

    void print() const {
        cout << "ID: " << id << ", Name: " << name << ", Value: " << value << endl;
    }
};

int main() {
    // Test with different info_len values
    cout << "Testing MemoryRiver with TestData structure..." << endl;

    // Test 1: Basic initialization
    MemoryRiver<TestData, 3> mr1("test_file1.dat");
    mr1.initialise();
    cout << "Test 1: Initialization successful" << endl;

    // Test 2: Write and read info
    mr1.write_info(100, 1);
    mr1.write_info(200, 2);
    mr1.write_info(300, 3);

    int val1, val2, val3;
    mr1.get_info(val1, 1);
    mr1.get_info(val2, 2);
    mr1.get_info(val3, 3);

    cout << "Test 2: Info read/write" << endl;
    cout << "  Value 1: " << val1 << " (expected: 100)" << endl;
    cout << "  Value 2: " << val2 << " (expected: 200)" << endl;
    cout << "  Value 3: " << val3 << " (expected: 300)" << endl;

    // Test 3: Write objects
    TestData td1(1, "Object1", 3.14);
    TestData td2(2, "Object2", 2.71);
    TestData td3(3, "Object3", 1.41);

    int idx1 = mr1.write(td1);
    int idx2 = mr1.write(td2);
    int idx3 = mr1.write(td3);

    cout << "Test 3: Objects written at indices: " << idx1 << ", " << idx2 << ", " << idx3 << endl;

    // Test 4: Read objects
    TestData read_td1, read_td2, read_td3;
    mr1.read(read_td1, idx1);
    mr1.read(read_td2, idx2);
    mr1.read(read_td3, idx3);

    cout << "Test 4: Reading objects" << endl;
    cout << "  Object 1: "; read_td1.print();
    cout << "  Object 2: "; read_td2.print();
    cout << "  Object 3: "; read_td3.print();

    // Test 5: Update object
    TestData updated_td(2, "UpdatedObject2", 9.99);
    mr1.update(updated_td, idx2);

    TestData read_updated;
    mr1.read(read_updated, idx2);
    cout << "Test 5: Updated object 2: "; read_updated.print();

    // Test with int type
    MemoryRiver<int, 2> mr2("test_file2.dat");
    mr2.initialise();

    mr2.write_info(42, 1);
    mr2.write_info(84, 2);

    int v1, v2;
    mr2.get_info(v1, 1);
    mr2.get_info(v2, 2);

    cout << "Test 6: Int file info: " << v1 << ", " << v2 << endl;

    int num1 = 100, num2 = 200, num3 = 300;
    int i1 = mr2.write(num1);
    int i2 = mr2.write(num2);
    int i3 = mr2.write(num3);

    int read_num1, read_num2, read_num3;
    mr2.read(read_num1, i1);
    mr2.read(read_num2, i2);
    mr2.read(read_num3, i3);

    cout << "Test 7: Int values: " << read_num1 << ", " << read_num2 << ", " << read_num3 << endl;

    cout << "All tests completed!" << endl;

    return 0;
}

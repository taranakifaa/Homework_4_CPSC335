// Pseudocode Problem 2 
// 1. User enters two positive integers a and b
//    Enter a (must be positive)
//    Enter b (must be greater than a)

// 2. Define the range a <= x <= y <= z <= b

// 3. Use a for loop to square each value in the range
//    Store the squared values in an array

// 4. Use exhaustive search to iterate through all
//    possible combinations of x and y

// 5. Add the squared values of x and y

// 6. Check if the sum exists in the squared array
//    If it exists, obtain the corresponding z value

// 7. Return (x, y, z) if a valid triple is found

// 8. If all combinations have been checked and
//    no triple exists, return None

#include <iostream>
#include <vector>
using namespace std;

// Search for the target value in the squared array
int binarySearch(const vector<long long>& arr, long long target) {

    int left = 0;
    int right = arr.size() - 1;

    while (left <= right) {

        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    // Target was not found
    return -1;
}

void pythagoreanTriple(int a, int b) {

    // Check if the input is valid
    if (a <= 0 || b <= a) {
        cout << "Invalid Input" << endl;
        return;
    }

    // Determine the size of the range
    // Note we used a long long to prevent integer overflow
    int n = b - a + 1;

    vector<long long> squaredArray(n);

    // Square each value within the range
    for (int i = 0; i < n; i++) {

        long long value = a + i;
        squaredArray[i] = value * value;
    }

    // Exhaustive search for possible combinations
    for (int i = 0; i < n; i++) {

        for (int j = i; j < n; j++) {

            // Add the two squared values
            long long sum = squaredArray[i] + squaredArray[j];

            // Check if the sum exists in the array
            int k = binarySearch(squaredArray, sum);

            if (k != -1) {

                // Convert array indices to original values
                int x = a + i;
                int y = a + j;
                int z = a + k;

                cout << "Pythagorean Triple: ("
                     << x << ", "
                     << y << ", "
                     << z << ")" << endl;

                return;
            }
        }
    }

    // No valid triple was found
    cout << "None" << endl;
}

int main() {

    int a, b;

    cout << "Enter a: ";
    cin >> a;

    cout << "Enter b: ";
    cin >> b;

    pythagoreanTriple(a, b);

    return 0;
}

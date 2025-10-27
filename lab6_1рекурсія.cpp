#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <locale>

using namespace std;

const int SIZE = 25;
const int MIN_VAL = 5;
const int MAX_VAL = 90;


void GenerateArray(int arr[], int index, int size, int minVal, int maxVal) {
    if (index >= size) return;
    arr[index] = rand() % (maxVal - minVal + 1) + minVal;
    GenerateArray(arr, index + 1, size, minVal, maxVal);
}


void PrintArray(const int arr[], int index, int size) {
    if (index >= size) {
        cout << endl;
        return;
    }
    cout << setw(4) << arr[index];
    PrintArray(arr, index + 1, size);
}

bool MatchCriterion(int value, int index) {
    return (value % 2 == 0 || index % 8 != 0);
}

int CountMatching(const int arr[], int index, int size) {
    if (index >= size) return 0;
    int count = MatchCriterion(arr[index], index) ? 1 : 0;
    return count + CountMatching(arr, index + 1, size);
}

int SumMatching(const int arr[], int index, int size) {
    if (index >= size) return 0;
    int sum = MatchCriterion(arr[index], index) ? arr[index] : 0;
    return sum + SumMatching(arr, index + 1, size);
}

void ReplaceMatchingWithZero(int arr[], int index, int size) {
    if (index >= size) return;
    if (MatchCriterion(arr[index], index)) arr[index] = 0;
    ReplaceMatchingWithZero(arr, index + 1, size);
}

int main() {
   
    setlocale(LC_ALL, "en_US.UTF-8");
    srand(static_cast<unsigned int>(time(0)));
    int arr[SIZE];

    GenerateArray(arr, 0, SIZE, MIN_VAL, MAX_VAL);

    cout << "Generated array:\n";
    PrintArray(arr, 0, SIZE);

    int count = CountMatching(arr, 0, SIZE);
    int sum = SumMatching(arr, 0, SIZE);

    ReplaceMatchingWithZero(arr, 0, SIZE);

    cout << "\nCount of elements matching criterion: " << count << endl;
    cout << "Sum of elements matching criterion: " << sum << endl;

    cout << "\nModified array:\n";
    PrintArray(arr, 0, SIZE);

    return 0;
}

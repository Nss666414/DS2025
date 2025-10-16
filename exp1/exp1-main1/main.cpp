#include "Vector.h"
#include "Complex.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

// Print a single complex number
void printComplex(const Complex<double>& c) {
    printf("(%.1f+%.1fi) [mod:%.1f] ", c.getReal(), c.getImag(), c.mod());
}

// Generate random complex number (0.0~20.0 for real and imaginary parts)
Complex<double> generateRandomComplex() {
    double real = (rand() % 210) / 10.0;  // 0.0~20.0 with 0.1 step
    double imag = (rand() % 210) / 10.0;
    return Complex<double>(real, imag);
}

// Generate vector with random complex numbers
Vector<Complex<double>> generateRandomComplexVector(int len) {
    Vector<Complex<double>> vec;
    for (int i = 0; i < len; ++i) {
        vec.push_back(generateRandomComplex());
    }
    return vec;
}

// Find elements with modulus in [m1, m2)
Vector<Complex<double>> findModRange(const Vector<Complex<double>>& sortedVec, double m1, double m2) {
    Vector<Complex<double>> subVec;
    for (int i = 0; i < sortedVec.size(); ++i) {
        Complex<double> c = sortedVec[i];
        double mod = c.mod();
        if (mod >= m1 && mod < m2) {
            subVec.push_back(c);
        }
    }
    return subVec;
}

// Bubble sort implementation
void bubbleSort(Vector<Complex<double>>& vec) {
    int n = vec.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (vec[j] > vec[j + 1]) {
                swap(vec[j], vec[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

int main() {
    srand((unsigned int)time(0));
    const int BASIC_LEN = 50;       // Length for basic operations
    const int SORT_LEN = 500;       // Length for sorting efficiency test
    cout << "=== Experiment 1: Complex Vector Operations & Sorting ===" << endl << endl;


    // -------------------------- 1. Basic Vector Operations --------------------------
    cout << "1. Basic Vector Operations" << endl;
    
    // 1.1 Generate original vector with duplicates
    Vector<Complex<double>> compVec = generateRandomComplexVector(BASIC_LEN);
    cout << "Original vector (" << compVec.size() << " elements):" << endl;
    for (int i = 0; i < compVec.size(); ++i) {
        printComplex(compVec[i]);
    }
    cout << endl << endl;

    // 1.2 Shuffle vector
    for (int i = compVec.size() - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        swap(compVec[i], compVec[j]);
    }
    cout << "Shuffled vector:" << endl;
    for (int i = 0; i < compVec.size(); ++i) {
        printComplex(compVec[i]);
    }
    cout << endl << endl;

    // 1.3 Search operation
    if (compVec.size() >= 10) {
        Complex<double> target = compVec[9];  // 10th element (index 9)
        int findIdx = compVec.find(target);
        if (findIdx != -1) {
            printf("Search for (%.1f+%.1fi): found at index %d\n", 
                   target.getReal(), target.getImag(), findIdx);
        } else {
            printf("Search for (%.1f+%.1fi): not found\n", 
                   target.getReal(), target.getImag());
        }
    }
    cout << endl;

    // 1.4 Insert operation
    Complex<double> insertComp(8.8, 8.8);
    compVec.insert(5, insertComp);
    cout << "After inserting (8.8+8.8i) at index 5 (" << compVec.size() << " elements):" << endl;
    for (int i = 0; i < compVec.size(); ++i) {
        printComplex(compVec[i]);
    }
    cout << endl << endl;

    // 1.5 Delete operation
    if (compVec.size() > 5) {
        Complex<double> delComp = compVec.erase(5);
        printf("After removing (%.1f+%.1fi) at index 5 (%d elements):\n", 
               delComp.getReal(), delComp.getImag(), compVec.size());
        for (int i = 0; i < compVec.size(); ++i) {
            printComplex(compVec[i]);
        }
        cout << endl << endl;
    }

    // 1.6 Deduplication
    Vector<Complex<double>> uniqueVec;
    for (int i = 0; i < compVec.size(); ++i) {
        bool isDuplicate = false;
        for (int j = 0; j < uniqueVec.size(); ++j) {
            if (compVec[i] == uniqueVec[j]) {
                isDuplicate = true;
                break;
            }
        }
        if (!isDuplicate) {
            uniqueVec.push_back(compVec[i]);
        }
    }
    int dupCount = compVec.size() - uniqueVec.size();
    compVec = uniqueVec;
    printf("After deduplication (removed %d duplicates, %d elements left):\n", 
           dupCount, compVec.size());
    for (int i = 0; i < compVec.size(); ++i) {
        printComplex(compVec[i]);
    }
    cout << endl << endl;


    // -------------------------- 2. Sorting Efficiency Comparison --------------------------
    cout << "2. Sorting Efficiency Comparison" << endl;
    
    // 2.1 Create test vectors
    Vector<Complex<double>> randVec = generateRandomComplexVector(SORT_LEN);
    
    // Create ordered vector using merge sort
    Vector<Complex<double>> sortedVec = randVec;
    sortedVec.sort_merge();
    
    // Create reversed vector
    Vector<Complex<double>> revVec = sortedVec;
    for (int i = 0; i < revVec.size() / 2; ++i) {
        swap(revVec[i], revVec[revVec.size() - 1 - i]);
    }

    // 2.2 Random vector sorting
    Vector<Complex<double>> tempVec = randVec;
    clock_t bubbleRandStart = clock();
    bubbleSort(tempVec);
    clock_t bubbleRandEnd = clock();
    double bubbleRandTime = (double)(bubbleRandEnd - bubbleRandStart) / CLOCKS_PER_SEC;

    tempVec = randVec;
    clock_t mergeRandStart = clock();
    tempVec.sort_merge();
    clock_t mergeRandEnd = clock();
    double mergeRandTime = (double)(mergeRandEnd - mergeRandStart) / CLOCKS_PER_SEC;

    // 2.3 Ordered vector sorting
    tempVec = sortedVec;
    clock_t bubbleOrdStart = clock();
    bubbleSort(tempVec);
    clock_t bubbleOrdEnd = clock();
    double bubbleOrdTime = (double)(bubbleOrdEnd - bubbleOrdStart) / CLOCKS_PER_SEC;

    tempVec = sortedVec;
    clock_t mergeOrdStart = clock();
    tempVec.sort_merge();
    clock_t mergeOrdEnd = clock();
    double mergeOrdTime = (double)(mergeOrdEnd - mergeOrdStart) / CLOCKS_PER_SEC;

    // 2.4 Reversed vector sorting
    tempVec = revVec;
    clock_t bubbleRevStart = clock();
    bubbleSort(tempVec);
    clock_t bubbleRevEnd = clock();
    double bubbleRevTime = (double)(bubbleRevEnd - bubbleRevStart) / CLOCKS_PER_SEC;

    tempVec = revVec;
    clock_t mergeRevStart = clock();
    tempVec.sort_merge();
    clock_t mergeRevEnd = clock();
    double mergeRevTime = (double)(mergeRevEnd - mergeRevStart) / CLOCKS_PER_SEC;

    // 2.5 Print sorting results
    printf("%-20s | %-15s | %-15s\n", "Vector Type", "Bubble Sort (s)", "Merge Sort (s)");
    printf("--------------------------------|-----------------|-----------------\n");
    printf("%-20s | %-15.6f | %-15.6f\n", "Random", bubbleRandTime, mergeRandTime);
    printf("%-20s | %-15.6f | %-15.6f\n", "Ordered", bubbleOrdTime, mergeOrdTime);
    printf("%-20s | %-15.6f | %-15.6f\n", "Reversed", bubbleRevTime, mergeRevTime);
    cout << endl << endl;


    // -------------------------- 3. Range Search by Modulus --------------------------
    cout << "3. Range Search by Modulus" << endl;
    double m1 = 5.0, m2 = 15.0;
    Vector<Complex<double>> rangeSubVec = findModRange(sortedVec, m1, m2);

    // Print first 20 elements of sorted vector
    cout << "First 20 elements of sorted vector:" << endl;
    int showCount = min(20, sortedVec.size());
    for (int i = 0; i < showCount; ++i) {
        printComplex(sortedVec[i]);
    }
    cout << endl;

    // Print search results
    printf("Elements with modulus in [%.1f, %.1f) (%d elements):\n", 
           m1, m2, rangeSubVec.size());
    if (rangeSubVec.size() == 0) {
        cout << "No elements found in range" << endl;
    } else {
        for (int i = 0; i < rangeSubVec.size(); ++i) {
            printComplex(rangeSubVec[i]);
        }
        cout << endl;
    }

    cout << endl << "=== Experiment 1 Completed ===" << endl;
    return 0;
}
    
    
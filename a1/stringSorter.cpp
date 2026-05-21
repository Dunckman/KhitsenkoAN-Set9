#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <utility>
#include "stringGenerator.cpp"

struct TestResult {
    double avgTimeMs = 0.0;
    long long comparisons = 0;
};

struct StringItem {
    std::string s;
    int lcp = 0;
};

class StringSortTester {
private:
    long long charCompCount = 0;
    const int ALPHABET_SIZE = 74;

    int charAt(const std::string& s, int d) {
        charCompCount++;
        if (d < s.length()) {
            return static_cast<unsigned char>(s[d]);
        }
        return -1;
    }

    bool compareStrings(const std::string& a, const std::string& b) {
        int len1 = a.length();
        int len2 = b.length();
        int minLen = std::min(len1, len2);

        for (int i = 0; i < minLen; i++) {
            charCompCount++;
            if (a[i] != b[i]) {
                return a[i] < b[i];
            }
        }
        return len1 < len2;
    }

    std::pair<bool, int> lcpCompare(const std::string& a, const std::string& b, int k) {
        int h = k;
        int minLen = std::min(a.length(), b.length());

        while (h < minLen) {
            charCompCount++;
            if (a[h] != b[h]) {
                break;
            }
            h++;
        }

        bool isLess = false;
        if (h == a.length() && h == b.length()) {
            isLess = false;
        } else if (h == a.length()) {
            isLess = true;
        } else if (h == b.length()) {
            isLess = false;
        } else {
            charCompCount++;
            isLess = (a[h] < b[h]);
        }

        return {isLess, h};
    }

    void merge(std::vector<std::string>& arr, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        std::vector<std::string> L(n1);
        std::vector<std::string> R(n2);

        for (int i = 0; i < n1; i++) {
            L[i] = arr[left + i];
        }
        for (int j = 0; j < n2; j++) {
            R[j] = arr[mid + 1 + j];
        }

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2) {
            if (!compareStrings(R[j], L[i])) {
                arr[k] = L[i];
                i++;
            } else {
                arr[k] = R[j];
                j++;
            }
            k++;
        }

        while (i < n1) {
            arr[k] = L[i];
            i++; k++;
        }
        while (j < n2) {
            arr[k] = R[j];
            j++; k++;
        }
    }

    void mergeStringItems(std::vector<StringItem>& arr, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        std::vector<StringItem> L(n1);
        std::vector<StringItem> R(n2);

        for (int i = 0; i < n1; i++) {
            L[i] = arr[left + i];
        }
        for (int j = 0; j < n2; j++) {
            R[j] = arr[mid + 1 + j];
        }

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2) {
            if (L[i].lcp > R[j].lcp) {
                arr[k] = L[i];
                i++;
            } else if (L[i].lcp < R[j].lcp) {
                arr[k] = R[j];
                j++;
            } else {
                std::pair<bool, int> res = lcpCompare(L[i].s, R[j].s, L[i].lcp);
                bool isLess = res.first;
                int h = res.second;

                if (isLess) {
                    arr[k] = L[i];
                    i++;
                    R[j].lcp = h;
                } else {
                    arr[k] = R[j];
                    j++;
                    L[i].lcp = h;
                }
            }
            k++;
        }

        while (i < n1) {
            arr[k] = L[i];
            i++; k++;
        }
        while (j < n2) {
            arr[k] = R[j];
            j++; k++;
        }
    }

    void mergeSortImpl(std::vector<std::string>& arr, int left, int right) {
        if (left >= right) {
            return;
        }

        int mid = left + (right - left) / 2;
        mergeSortImpl(arr, left, mid);
        mergeSortImpl(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }

    void stringMergeSortRecursive(std::vector<StringItem>& arr, int left, int right) {
        if (left >= right) {
            if (left == right) {
                arr[left].lcp = 0;
            }
            return;
        }

        int mid = left + (right - left) / 2;
        stringMergeSortRecursive(arr, left, mid);
        stringMergeSortRecursive(arr, mid + 1, right);
        mergeStringItems(arr, left, mid, right);
    }

    int partition(std::vector<std::string>& arr, int left, int right) {
        std::string pivot = arr[left + (right - left) / 2];
        int i = left;
        int j = right;

        while (i <= j) {
            while (compareStrings(arr[i], pivot)) i++;
            while (compareStrings(pivot, arr[j])) j--;
            if (i <= j) {
                std::swap(arr[i], arr[j]);
                i++; j--;
            }
        }
        return i;
    }

    void quickSortImpl(std::vector<std::string>& arr, int left, int right) {
        if (left >= right) return;
        int pi = partition(arr, left, right);
        quickSortImpl(arr, left, pi - 1);
        quickSortImpl(arr, pi, right);
    }

    void stringQuickSortImpl(std::vector<std::string>& arr, int left, int right, int d) {
        if (right <= left) return;

        int mid = left + (right - left) / 2;
        std::swap(arr[left], arr[mid]);

        int lt = left, gt = right;
        int v = charAt(arr[left], d);
        int i = left + 1;

        while (i <= gt) {
            int t = charAt(arr[i], d);
            if (t < v) {
                std::swap(arr[lt], arr[i]);
                lt++; i++;
            } else if (t > v) {
                std::swap(arr[i], arr[gt]);
                gt--;
            } else {
                i++;
            }
        }

        stringQuickSortImpl(arr, left, lt - 1, d);
        if (v >= 0) stringQuickSortImpl(arr, lt, gt, d + 1);
        stringQuickSortImpl(arr, gt + 1, right, d);
    }

    void msdRadixSortImpl(std::vector<std::string>& arr, int left, int right, int d, std::vector<std::string>& aux) {
        if (right <= left) return;

        int R = 256;
        std::vector<int> count(R + 2, 0);

        for (int i = left; i <= right; i++) {
            int c = charAt(arr[i], d);
            count[c + 2]++;
        }
        for (int r = 0; r < R + 1; r++) {
            count[r + 1] += count[r];
        }
        for (int i = left; i <= right; i++) {
            int c = charAt(arr[i], d);
            aux[count[c + 1]] = arr[i];
            count[c + 1]++;
        }
        for (int i = left; i <= right; i++) {
            arr[i] = aux[i - left];
        }
        for (int r = 0; r < R; r++) {
            msdRadixSortImpl(arr, left + count[r], left + count[r + 1] - 1, d + 1, aux);
        }
    }

    void msdRadixSortFallbackImpl(std::vector<std::string>& arr, int left, int right, int d, std::vector<std::string>& aux) {
        if (right <= left) return;

        if (right - left + 1 < ALPHABET_SIZE) {
            stringQuickSortImpl(arr, left, right, d);
            return;
        }

        int R = 256;
        std::vector<int> count(R + 2, 0);

        for (int i = left; i <= right; i++) {
            int c = charAt(arr[i], d);
            count[c + 2]++;
        }
        for (int r = 0; r < R + 1; r++) {
            count[r + 1] += count[r];
        }
        for (int i = left; i <= right; i++) {
            int c = charAt(arr[i], d);
            aux[count[c + 1]] = arr[i];
            count[c + 1]++;
        }
        for (int i = left; i <= right; i++) {
            arr[i] = aux[i - left];
        }
        for (int r = 0; r < R; r++) {
            msdRadixSortFallbackImpl(arr, left + count[r], left + count[r + 1] - 1, d + 1, aux);
        }
    }

public:
    TestResult testStandardMergeSort(const std::vector<std::string>& originalArr, int runs = 5) {
        charCompCount = 0;
        double totalTime = 0.0;
        for (int i = 0; i < runs; i++) {
            std::vector<std::string> arr = originalArr;
            auto start = std::chrono::high_resolution_clock::now();
            if (!arr.empty()) mergeSortImpl(arr, 0, arr.size() - 1);
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> duration = end - start;
            totalTime += duration.count();
        }
        return {totalTime / runs, charCompCount / runs};
    }

    TestResult testStandardQuickSort(const std::vector<std::string>& originalArr, int runs = 5) {
        charCompCount = 0;
        double totalTime = 0.0;
        for (int i = 0; i < runs; i++) {
            std::vector<std::string> arr = originalArr;
            auto start = std::chrono::high_resolution_clock::now();
            if (!arr.empty()) quickSortImpl(arr, 0, arr.size() - 1);
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> duration = end - start;
            totalTime += duration.count();
        }
        return {totalTime / runs, charCompCount / runs};
    }

    TestResult testStringMergeSort(const std::vector<std::string>& originalArr, int runs = 5) {
        charCompCount = 0;
        double totalTime = 0.0;
        for (int r = 0; r < runs; r++) {
            std::vector<StringItem> arr(originalArr.size());
            for (size_t i = 0; i < originalArr.size(); i++) {
                arr[i].s = originalArr[i];
                arr[i].lcp = 0;
            }

            auto start = std::chrono::high_resolution_clock::now();
            if (!arr.empty()) stringMergeSortRecursive(arr, 0, arr.size() - 1);
            auto end = std::chrono::high_resolution_clock::now();

            std::chrono::duration<double, std::milli> duration = end - start;
            totalTime += duration.count();
        }
        return {totalTime / runs, charCompCount / runs};
    }

    TestResult testStringQuickSort(const std::vector<std::string>& originalArr, int runs = 5) {
        charCompCount = 0;
        double totalTime = 0.0;
        for (int i = 0; i < runs; i++) {
            std::vector<std::string> arr = originalArr;
            auto start = std::chrono::high_resolution_clock::now();
            if (!arr.empty()) stringQuickSortImpl(arr, 0, arr.size() - 1, 0);
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> duration = end - start;
            totalTime += duration.count();
        }
        return {totalTime / runs, charCompCount / runs};
    }

    TestResult testMSDRadixSort(const std::vector<std::string>& originalArr, int runs = 5) {
        charCompCount = 0;
        double totalTime = 0.0;
        for (int i = 0; i < runs; i++) {
            std::vector<std::string> arr = originalArr;
            auto start = std::chrono::high_resolution_clock::now();
            if (!arr.empty()) {
                std::vector<std::string> aux(arr.size());
                msdRadixSortImpl(arr, 0, arr.size() - 1, 0, aux);
            }
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> duration = end - start;
            totalTime += duration.count();
        }
        return {totalTime / runs, charCompCount / runs};
    }

    TestResult testMSDRadixSortWithFallback(const std::vector<std::string>& originalArr, int runs = 5) {
        charCompCount = 0;
        double totalTime = 0.0;
        for (int i = 0; i < runs; i++) {
            std::vector<std::string> arr = originalArr;
            auto start = std::chrono::high_resolution_clock::now();
            if (!arr.empty()) {
                std::vector<std::string> aux(arr.size());
                msdRadixSortFallbackImpl(arr, 0, arr.size() - 1, 0, aux);
            }
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> duration = end - start;
            totalTime += duration.count();
        }
        return {totalTime / runs, charCompCount / runs};
    }
};

void runTestsForArrayType(const std::vector<std::string>& baseArray, const std::string& filename, StringSortTester& tester) {
    std::ofstream outFile(filename);

    std::string header = "size,timeStdMerge,timeStdQuick,timeStrMerge,timeStrQuick,timeRadix,timeRadixFb,compStdMerge,compStdQuick,compStrMerge,compStrQuick,compRadix,compRadixFb\n";

    std::cout << "\n--- Running tests for: " << filename << " ---\n";
    std::cout << header;

    if (outFile.is_open()) {
        outFile << header;
    }

    for (int size = 100; size <= 3000; size += 100) {
        std::vector<std::string> arr(baseArray.begin(), baseArray.begin() + size);

        int runs = 10;

        TestResult r1 = tester.testStandardMergeSort(arr, runs);
        TestResult r2 = tester.testStandardQuickSort(arr, runs);
        TestResult r3 = tester.testStringMergeSort(arr, runs);
        TestResult r4 = tester.testStringQuickSort(arr, runs);
        TestResult r5 = tester.testMSDRadixSort(arr, runs);
        TestResult r6 = tester.testMSDRadixSortWithFallback(arr, runs);

        std::cout << size << ","
                  << r1.avgTimeMs << "," << r2.avgTimeMs << "," << r3.avgTimeMs << ","
                  << r4.avgTimeMs << "," << r5.avgTimeMs << "," << r6.avgTimeMs << ","
                  << r1.comparisons << "," << r2.comparisons << "," << r3.comparisons << ","
                  << r4.comparisons << "," << r5.comparisons << "," << r6.comparisons << "\n";

        if (outFile.is_open()) {
            outFile << size << ","
                    << r1.avgTimeMs << "," << r2.avgTimeMs << "," << r3.avgTimeMs << ","
                    << r4.avgTimeMs << "," << r5.avgTimeMs << "," << r6.avgTimeMs << ","
                    << r1.comparisons << "," << r2.comparisons << "," << r3.comparisons << ","
                    << r4.comparisons << "," << r5.comparisons << "," << r6.comparisons << "\n";
        }
    }

    if (outFile.is_open()) {
        outFile.close();
    }
}

int main() {
    StringGenerator generator;
    StringSortTester tester;

    int maxSize = 3000;

    std::cout << "Generating base arrays (size " << maxSize << ")...\n";
    std::vector<std::string> randomArray = generator.generateRandom(maxSize);
    std::vector<std::string> reverseArray = generator.generateReverseSorted(maxSize);
    std::vector<std::string> almostArray = generator.generateAlmostSorted(maxSize, 150);
    std::vector<std::string> prefixArray = generator.generateWithPrefix(maxSize, "SuperLongCommonPrefix_");

    runTestsForArrayType(randomArray, "data/results_random.csv", tester);
    runTestsForArrayType(reverseArray, "data/results_reverse.csv", tester);
    runTestsForArrayType(almostArray, "data/results_almost.csv", tester);
    runTestsForArrayType(prefixArray, "data/results_prefix.csv", tester);

    std::cout << "\nAll data collection completed successfully!\n";

    return 0;
}
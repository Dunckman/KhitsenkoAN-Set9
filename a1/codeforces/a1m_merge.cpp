#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>

struct StringItem {
    std::string s = "";
    int lcp = 0;
};

std::pair<bool, int> lcpCompare(const std::string& a, const std::string& b, int k) {
    int h = k;
    int minLen = std::min(a.length(), b.length());

    while (h < minLen) {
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
        isLess = (a[h] < b[h]);
    }

    return {isLess, h};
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

    int i = 0;
    int j = 0;
    int k = left;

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
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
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

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<StringItem> arr(n);
    for (int i = 0; i < n; i++) {
        std::cin >> arr[i].s;
        arr[i].lcp = 0;
    }

    if (n > 0) {
        stringMergeSortRecursive(arr, 0, n - 1);
    }

    for (int i = 0; i < n; i++) {
        std::cout << arr[i].s << "\n";
    }

    return 0;
}
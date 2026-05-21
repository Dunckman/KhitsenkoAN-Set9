#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int charAt(const std::string& s, int d) {
    if (d < s.length()) {
        return static_cast<unsigned char>(s[d]);
    }
    return -1;
}

void stringQuickSortImpl(std::vector<std::string>& arr, int left, int right, int d) {
    if (right <= left) {
        return;
    }

    int mid = left + (right - left) / 2;
    std::swap(arr[left], arr[mid]);

    int lt = left;
    int gt = right;
    int v = charAt(arr[left], d);
    int i = left + 1;

    while (i <= gt) {
        int t = charAt(arr[i], d);
        if (t < v) {
            std::swap(arr[lt], arr[i]);
            lt++;
            i++;
        } else if (t > v) {
            std::swap(arr[i], arr[gt]);
            gt--;
        } else {
            i++;
        }
    }

    stringQuickSortImpl(arr, left, lt - 1, d);

    if (v >= 0) {
        stringQuickSortImpl(arr, lt, gt, d + 1);
    }

    stringQuickSortImpl(arr, gt + 1, right, d);
}

void msdRadixSortFallbackImpl(std::vector<std::string>& arr, int left, int right, int d, std::vector<std::string>& aux) {
    if (right <= left) {
        return;
    }

    if (right - left + 1 < 74) {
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

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<std::string> arr(n);
    for (int i = 0; i < n; i++) {
        std::cin >> arr[i];
    }

    if (n > 0) {
        std::vector<std::string> aux(n);
        msdRadixSortFallbackImpl(arr, 0, n - 1, 0, aux);
    }

    for (int i = 0; i < n; i++) {
        std::cout << arr[i] << "\n";
    }

    return 0;
}
#include <iostream>
#include <vector>
#include <string>

int charAt(const std::string& s, int d) {
    if (d < s.length()) {
        return static_cast<unsigned char>(s[d]);
    }
    return -1;
}

void msdRadixSortImpl(std::vector<std::string>& arr, int left, int right, int d, std::vector<std::string>& aux) {
    if (right <= left) {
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
        msdRadixSortImpl(arr, left + count[r], left + count[r + 1] - 1, d + 1, aux);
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
        msdRadixSortImpl(arr, 0, n - 1, 0, aux);
    }

    for (int i = 0; i < n; i++) {
        std::cout << arr[i] << "\n";
    }

    return 0;
}
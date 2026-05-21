#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>

struct Node {
    char ch = '\0';
    int freq = 0;
    int id = 0;
    Node* left = nullptr;
    Node* right = nullptr;
};

struct Compare {
    bool operator()(Node* l, Node* r) {
        if (l->freq == r->freq) {
            return l->id > r->id;
        }
        return l->freq > r->freq;
    }
};

void buildCode(Node* root, std::string str, std::map<char, std::string>& huffmanCode) {
    if (root == nullptr) {
        return;
    }

    if (root->left == nullptr && root->right == nullptr) {
        if (str.empty()) {
            huffmanCode[root->ch] = "0";
        } else {
            huffmanCode[root->ch] = str;
        }
    }

    buildCode(root->left, str + "0", huffmanCode);
    buildCode(root->right, str + "1", huffmanCode);
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    if (!(std::cin >> s)) {
        return 0;
    }

    std::map<char, int> freq;
    for (char ch : s) {
        if (freq.find(ch) == freq.end()) {
            freq[ch] = 0;
        }
        freq[ch]++;
    }

    std::priority_queue<Node*, std::vector<Node*>, Compare> pq;

    int globalId = 0;

    for (const auto& pair : freq) {
        Node* newNode = new Node();
        newNode->ch = pair.first;
        newNode->freq = pair.second;
        newNode->id = globalId;
        globalId++;
        pq.push(newNode);
    }

    while (pq.size() > 1) {
        Node* left = pq.top();
        pq.pop();

        Node* right = pq.top();
        pq.pop();

        Node* newNode = new Node();
        newNode->freq = left->freq + right->freq;
        newNode->id = globalId;
        globalId++;
        newNode->left = left;
        newNode->right = right;
        pq.push(newNode);
    }

    Node* root = pq.top();
    std::map<char, std::string> huffmanCode;
    buildCode(root, "", huffmanCode);

    int encodedStringLen = 0;
    for (char ch : s) {
        encodedStringLen += huffmanCode[ch].length();
    }

    std::cout << freq.size() << " " << encodedStringLen << "\n";
    
    for (const auto& pair : huffmanCode) {
        std::cout << pair.first << ": " << pair.second << "\n";
    }

    for (char ch : s) {
        std::cout << huffmanCode[ch];
    }
    
    std::cout << "\n";

    return 0;
}
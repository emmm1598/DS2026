#include <fstream>
#include <iostream>
#include <string>

#include "binary_tree.hpp"
#include "bitmap.hpp"
#include "priority_queue.hpp"

namespace {

struct HuffmanNode {
    char letter;
    int weight;
    HuffmanNode() : letter(0), weight(0) {}
    HuffmanNode(char c, int w) : letter(c), weight(w) {}
};

using Tree = mystl::binary_tree<HuffmanNode>;

struct HeapItem {
    int weight;
    int order;
    Tree::node* node;
};

struct HeapCompare {
    bool operator()(const HeapItem& a, const HeapItem& b) const {
        if (a.weight != b.weight) return a.weight > b.weight;
        return a.order > b.order;
    }
};

struct CodeInfo {
    bool present;
    std::string code;
    CodeInfo() : present(false) {}
};

char lower_letter(char c) {
    if (c >= 'A' && c <= 'Z') return static_cast<char>(c - 'A' + 'a');
    return c;
}

std::string filter_letters(const std::string& text) {
    std::string out;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = lower_letter(text[i]);
        if (c >= 'a' && c <= 'z') out.push_back(c);
    }
    return out;
}

bool read_whole_file(const std::string& path, std::string& content, std::string& error) {
    std::ifstream input(path.c_str(), std::ios::binary);
    if (!input) {
        error = "无法打开文件: " + path;
        return false;
    }
    char buffer[4096];
    while (input) {
        input.read(buffer, sizeof(buffer));
        std::streamsize got = input.gcount();
        if (got > 0) content.append(buffer, static_cast<std::size_t>(got));
    }
    return true;
}

bool read_frequencies(const std::string& path, int freq[26], std::string& error) {
    for (int i = 0; i < 26; ++i) freq[i] = 0;
    std::ifstream input(path.c_str());
    if (!input) {
        error = "无法打开频数文件: " + path;
        return false;
    }
    char letter = 0;
    int count = 0;
    while (input >> letter >> count) {
        letter = lower_letter(letter);
        if (letter < 'a' || letter > 'z') {
            error = "频数文件包含非法字母";
            return false;
        }
        if (count < 0) {
            error = "频数不能为负数";
            return false;
        }
        freq[letter - 'a'] += count;
    }
    return true;
}

void collect_codes(Tree::node* node, const std::string& prefix, CodeInfo codes[26]) {
    if (!node) return;
    if (!node->left && !node->right) {
        if (node->value.letter >= 'a' && node->value.letter <= 'z') {
            int index = node->value.letter - 'a';
            codes[index].present = true;
            codes[index].code = prefix.empty() ? "0" : prefix;
        }
        return;
    }
    collect_codes(node->left, prefix + '0', codes);
    collect_codes(node->right, prefix + '1', codes);
}

bool decode_bitmap(const mystl::bitmap& bits, Tree::node* root, std::string& decoded,
                   std::string& error) {
    if (!root) {
        error = "空树无法解码";
        return false;
    }
    if (!root->left && !root->right) {
        for (mystl::size_type i = 0; i < bits.size(); ++i) {
            if (bits.get(i)) {
                error = "非法位串";
                return false;
            }
            decoded.push_back(root->value.letter);
        }
        return true;
    }
    Tree::node* current = root;
    for (mystl::size_type i = 0; i < bits.size(); ++i) {
        if (!current) {
            error = "非法位串";
            return false;
        }
        current = bits.get(i) ? current->right : current->left;
        if (!current) {
            error = "非法位串";
            return false;
        }
        if (!current->left && !current->right) {
            decoded.push_back(current->value.letter);
            current = root;
        }
    }
    if (current != root) {
        error = "位串不完整";
        return false;
    }
    return true;
}

bool run_huffman(const int freq[26], const std::string& raw_text, bool show_corpus_payload) {
    Tree tree;
    mystl::binary_heap<HeapItem, HeapCompare> heap;
    int total = 0;
    int order = 0;
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            char letter = static_cast<char>('a' + i);
            Tree::node* leaf = tree.create_node(HuffmanNode(letter, freq[i]));
            HeapItem item;
            item.weight = freq[i];
            item.order = order++;
            item.node = leaf;
            heap.push(item);
            total += freq[i];
        }
    }
    if (total == 0) {
        std::cerr << "错误: 空语料，无法构建 Huffman 树\n";
        return false;
    }
    while (heap.size() > 1) {
        HeapItem first = heap.top();
        heap.pop();
        HeapItem second = heap.top();
        heap.pop();
        Tree::node* parent = tree.create_node(HuffmanNode(0, first.weight + second.weight));
        tree.set_left(parent, first.node);
        tree.set_right(parent, second.node);
        HeapItem merged;
        merged.weight = first.weight + second.weight;
        merged.order = order++;
        merged.node = parent;
        heap.push(merged);
    }
    Tree::node* root = heap.top().node;
    tree.set_root(root);

    CodeInfo codes[26];
    collect_codes(root, "", codes);

    std::string text = filter_letters(raw_text);
    for (std::size_t i = 0; i < text.size(); ++i) {
        int index = text[i] - 'a';
        if (!codes[index].present) {
            std::cerr << "错误: 码表未收录字母 " << text[i] << '\n';
            return false;
        }
    }

    mystl::bitmap bits;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const std::string& code = codes[text[i] - 'a'].code;
        for (std::size_t j = 0; j < code.size(); ++j) {
            bits.push_bit(code[j] == '1');
        }
    }

    std::string decoded;
    std::string error;
    if (!decode_bitmap(bits, root, decoded, error)) {
        std::cerr << "错误: " << error << '\n';
        return false;
    }
    if (decoded != text) {
        std::cerr << "错误: 解码回验失败\n";
        return false;
    }

    std::cout << "字母 频数 码字\n";
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            std::cout << static_cast<char>('a' + i) << ' ' << freq[i] << ' '
                      << codes[i].code << '\n';
        }
    }
    std::cout << "编码位串: ";
    for (mystl::size_type i = 0; i < bits.size(); ++i) {
        std::cout << (bits.get(i) ? '1' : '0');
    }
    std::cout << '\n';
    std::cout << "有效位数: " << bits.size() << '\n';
    std::cout << "解码文本: " << decoded << '\n';
    if (show_corpus_payload) {
        unsigned long long corpus_bits = 0;
        for (int i = 0; i < 26; ++i) {
            if (freq[i] > 0) {
                corpus_bits += static_cast<unsigned long long>(freq[i]) *
                               static_cast<unsigned long long>(codes[i].code.size());
            }
        }
        std::cout << "语料字母总数: " << total << '\n';
        std::cout << "全语料编码有效位数: " << corpus_bits << '\n';
    }
    return true;
}

bool run_training(const std::string& corpus_path, const std::string& text_path) {
    std::string corpus;
    std::string text;
    std::string error;
    if (!read_whole_file(corpus_path, corpus, error)) {
        std::cerr << error << '\n';
        return false;
    }
    if (!read_whole_file(text_path, text, error)) {
        std::cerr << error << '\n';
        return false;
    }
    std::string letters = filter_letters(corpus);
    int freq[26] = {};
    for (std::size_t i = 0; i < letters.size(); ++i) ++freq[letters[i] - 'a'];
    return run_huffman(freq, text, true);
}

bool run_frequency_file(const std::string& frequency_path, const std::string& raw_text) {
    int freq[26] = {};
    std::string error;
    if (!read_frequencies(frequency_path, freq, error)) {
        std::cerr << error << '\n';
        return false;
    }
    return run_huffman(freq, raw_text, true);
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 1 || std::string(argv[1]) == "demo") {
        return run_training("exp/exp2/data/tiny_aaabbc.txt",
                            "exp/exp2/data/tiny_aaabbc.txt") ? 0 : 1;
    }
    std::string command = argv[1];
    if (command == "train") {
        if (argc < 3) {
            std::cerr << "用法: exp2 train <语料文件> [待编码文件]\n";
            return 1;
        }
        std::string text_path = argc >= 4 ? argv[3] : argv[2];
        return run_training(argv[2], text_path) ? 0 : 1;
    }
    if (command == "freq") {
        if (argc < 4) {
            std::cerr << "用法: exp2 freq <频数文件> <待编码文本>\n";
            return 1;
        }
        return run_frequency_file(argv[2], argv[3]) ? 0 : 1;
    }
    if (command == "avalon") {
        return run_frequency_file("exp/exp2/data/avalon_frequencies.txt", "Dream!") ? 0 : 1;
    }
    if (command == "single") {
        int freq[26] = {};
        freq['a' - 'a'] = 4;
        return run_huffman(freq, "aa", false) ? 0 : 1;
    }
    if (command == "empty") {
        int freq[26] = {};
        return run_huffman(freq, "", false) ? 0 : 1;
    }
    std::cerr << "用法: exp2 [demo|single|avalon|empty|train <语料> [待编码文件]|freq <频数文件> <文本>]\n";
    return 1;
}

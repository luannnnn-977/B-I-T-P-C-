#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cmath>
#include <iomanip>
using namespace std;

struct Person {
    string ten;
    string mau_toc;
    string chieu_cao;
    string can_nang;
    string dung_kem;
    string ket_qua;
};

// Ham tinh Entropy
double calculateEntropy(vector<Person>& data) {
    if (data.empty()) return 0;
    
    map<string, int> count;
    for (auto& p : data) {
        count[p.ket_qua]++;
    }
    
    double entropy = 0;
    int total = data.size();
    for (auto& pair : count) {
        if (pair.second > 0) {
            double prob = (double)pair.second / total;
            entropy -= prob * log2(prob);
        }
    }
    return entropy;
}

// Ham phan chia du lieu theo thuoc tinh
map<string, vector<Person>> splitByAttribute(vector<Person>& data, string attribute) {
    map<string, vector<Person>> splits;
    
    for (auto& p : data) {
        if (attribute == "Mau toc") {
            splits[p.mau_toc].push_back(p);
        } else if (attribute == "Chieu cao") {
            splits[p.chieu_cao].push_back(p);
        } else if (attribute == "Can nang") {
            splits[p.can_nang].push_back(p);
        } else if (attribute == "Dung kem") {
            splits[p.dung_kem].push_back(p);
        }
    }
    return splits;
}

// Ham tinh Information Gain (Do hon loan)
double calculateInformationGain(vector<Person>& data, string attribute) {
    double entropyBefore = calculateEntropy(data);
    
    map<string, vector<Person>> splits = splitByAttribute(data, attribute);
    
    double entropyAfter = 0;
    int total = data.size();
    for (auto& pair : splits) {
        double weight = (double)pair.second.size() / total;
        entropyAfter += weight * calculateEntropy(pair.second);
    }
    
    return entropyBefore - entropyAfter;
}

// Cau truc cay quyet dinh
struct DecisionNode {
    string attribute;
    string value;
    string label;
    bool isLeaf;
    vector<DecisionNode*> children;
    
    DecisionNode() : isLeaf(false) {}
};

// Ham xay dung cay quyet dinh
DecisionNode* buildTree(vector<Person>& data, vector<string> attributes) {
    DecisionNode* node = new DecisionNode();
    
    // Kiem tra neu tat ca du lieu cung nhan
    if (!data.empty()) {
        bool allSame = true;
        string firstLabel = data[0].ket_qua;
        for (auto& p : data) {
            if (p.ket_qua != firstLabel) {
                allSame = false;
                break;
            }
        }
        
        if (allSame || attributes.empty()) {
            node->isLeaf = true;
            node->label = firstLabel;
            return node;
        }
    }
    
    // Tim thuoc tinh tot nhat (do hon loan trung binh nho nhat)
    string bestAttribute;
    double maxGain = -1;
    for (auto& attr : attributes) {
        double gain = calculateInformationGain(data, attr);
        if (gain > maxGain) {
            maxGain = gain;
            bestAttribute = attr;
        }
    }
    node->attribute = bestAttribute;
    
    // Phan chia du lieu theo thuoc tinh tot nhat
    map<string, vector<Person>> splits = splitByAttribute(data, bestAttribute);
    
    // Tao thuoc tinh moi (loai bo thuoc tinh da dung)
    vector<string> newAttributes;
    for (auto& attr : attributes) {
        if (attr != bestAttribute) {
            newAttributes.push_back(attr);
        }
    }
    
    // Tao cac nhanh con
    for (auto& pair : splits) {
        if (!pair.second.empty()) {
            DecisionNode* child = buildTree(pair.second, newAttributes);
            child->value = pair.first;
            node->children.push_back(child);
        }
    }
    
    return node;
}

// Ham in cay quyet dinh
void printTree(DecisionNode* node, string prefix = "", bool isLast = true) {
    if (node == nullptr) return;
    
    cout << prefix;
    cout << (isLast ? "+-- " : "+-- ");
    
    if (node->isLeaf) {
        cout << "Ket qua: " << node->label << endl;
    } else {
        cout << node->attribute << endl;
        
        for (size_t i = 0; i < node->children.size(); i++) {
            cout << prefix << (isLast ? "    " : "|   ");
            cout << "|-> " << node->children[i]->value << endl;
            printTree(node->children[i], prefix + (isLast ? "    " : "|   "), i == node->children.size() - 1);
        }
    }
}

// Ham phan loai
string classify(DecisionNode* node, Person& person) {
    if (node->isLeaf) {
        return node->label;
    }
    
    string attrValue;
    if (node->attribute == "Mau toc") {
        attrValue = person.mau_toc;
    } else if (node->attribute == "Chieu cao") {
        attrValue = person.chieu_cao;
    } else if (node->attribute == "Can nang") {
        attrValue = person.can_nang;
    } else if (node->attribute == "Dung kem") {
        attrValue = person.dung_kem;
    }
    
    for (auto& child : node->children) {
        if (child->value == attrValue) {
            return classify(child, person);
        }
    }
    
    return "Khong xac dinh";
}

int main() {
    // Du lieu huan luyen
    vector<Person> data = {
        {"Sarah", "Vang", "Trung binh", "Nhe", "Khong", "Chay nang"},
        {"Dana", "Vang", "Cao", "Trung binh", "Co", "Khong chay nang"},
        {"Alex", "Nau", "Lun", "Trung binh", "Co", "Khong chay nang"},
        {"Annie", "Vang", "Lun", "Trung binh", "Khong", "Chay nang"},
        {"Emily", "Nau", "Trung binh", "Nang", "Khong", "Chay nang"},
        {"Pete", "Nau", "Cao", "Nang", "Khong", "Khong chay nang"},
        {"John", "Nau", "Trung binh", "Nang", "Khong", "Khong chay nang"},
        {"Katie", "Vang", "Lun", "Nhe", "Co", "Khong chay nang"}
    };
    
    cout << "=== DU LIEU HUAN LUYEN ===" << endl;
    cout << left << setw(10) << "Ten" 
         << setw(12) << "Mau toc" 
         << setw(15) << "Chieu cao" 
         << setw(15) << "Can nang"
         << setw(12) << "Dung kem"
         << "Ket qua" << endl;
    cout << string(80, '-') << endl;
    
    for (auto& p : data) {
        cout << left << setw(10) << p.ten
             << setw(12) << p.mau_toc
             << setw(15) << p.chieu_cao
             << setw(15) << p.can_nang
             << setw(12) << p.dung_kem
             << p.ket_qua << endl;
    }
    
    // Tinh toan do hon loan va Information Gain
    cout << "\n=== TINH TOAN DO HON LOAN (ENTROPY) ===" << endl;
    double initialEntropy = calculateEntropy(data);
    cout << fixed << setprecision(3);
    cout << "Entropy ban dau: " << initialEntropy << endl;
    
    cout << "\n=== TINH TOAN INFORMATION GAIN ===" << endl;
    vector<string> attributes = {"Mau toc", "Chieu cao", "Can nang", "Dung kem"};
    
    for (auto& attr : attributes) {
        double gain = calculateInformationGain(data, attr);
        cout << "Information Gain (" << attr << "): " << gain << endl;
    }
    
    // Tinh chi tiet cho Mau toc theo cong thuc
    cout << "\n=== TINH CHI TIET CHO MAU TOC ===" << endl;
    map<string, vector<Person>> splits = splitByAttribute(data, "Mau toc");
    
    double totalEntropy = 0;
    for (auto& pair : splits) {
        double weight = (double)pair.second.size() / data.size();
        double entropy = calculateEntropy(pair.second);
        cout << "Mau toc = " << pair.first << ": ";
        cout << "n = " << pair.second.size() << ", Entropy = " << entropy;
        cout << ", Weight = " << weight << endl;
        totalEntropy += weight * entropy;
    }
    
    cout << "\nDo hon loan trung binh: " << totalEntropy << endl;
    cout << "Information Gain: " << (initialEntropy - totalEntropy) << endl;
    
    // Xay dung cay quyet dinh
    DecisionNode* tree = buildTree(data, attributes);
    
    cout << "\n=== CAY QUYET DINH ===" << endl;
    printTree(tree);
    
    // Kiem tra phan loai
    cout << "\n=== KIEM TRA PHAN LOAI ===" << endl;
    int correct = 0;
    for (auto& p : data) {
        string result = classify(tree, p);
        cout << p.ten << " -> Du doan: " << result << " | Thuc te: " << p.ket_qua;
        if (result == p.ket_qua) {
            cout << " [DUNG]" << endl;
            correct++;
        } else {
            cout << " [SAI]" << endl;
        }
    }
    
    cout << "\nDo chinh xac: " << (100.0 * correct / data.size()) << "%" << endl;
    
    // Test voi du lieu moi
    cout << "\n=== TEST VOI DU LIEU MOI ===" << endl;
    Person test1 = {"Test1", "Vang", "Cao", "Nhe", "Khong", ""};
    cout << "Nguoi moi (Vang, Cao, Nhe, Khong) -> " << classify(tree, test1) << endl;
    
    Person test2 = {"Test2", "Nau", "Trung binh", "Nang", "Co", ""};
    cout << "Nguoi moi (Nau, Trung binh, Nang, Co) -> " << classify(tree, test2) << endl;
    
    return 0;
}
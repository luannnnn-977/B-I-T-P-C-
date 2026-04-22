#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <cmath>
#include <iomanip>
using namespace std;

// Cấu trúc dữ liệu cho mỗi mẫu
struct Sample {
    string dang;        // Dáng
    string chieu_cao;   // Chiều cao
    string gioi_tinh;   // Giới tính
    string thuoc_chau;  // Thuộc châu (nhãn phân lớp)
    
    Sample(string d, string c, string g, string t) 
        : dang(d), chieu_cao(c), gioi_tinh(g), thuoc_chau(t) {}
};

// Nút của cây quyết định
struct TreeNode {
    string attribute;              // Thuộc tính để phân chia
    string classification;         // Nhãn phân lớp (nếu là nút lá)
    map<string, TreeNode*> children;  // Con trỏ đến các nút con
    bool isLeaf;
    
    TreeNode() : isLeaf(false) {}
};

// Lớp thuật toán QuinLan (ID3)
class QuinLanAlgorithm {
private:
    vector<Sample> dataset;
    vector<string> attributes;
    
    // Tính Entropy
    double calculateEntropy(const vector<Sample>& samples) {
        if (samples.empty()) return 0.0;
        
        map<string, int> classCounts;
        for (const auto& sample : samples) {
            classCounts[sample.thuoc_chau]++;
        }
        
        double entropy = 0.0;
        int total = samples.size();
        
        for (const auto& pair : classCounts) {
            double probability = (double)pair.second / total;
            if (probability > 0) {
                entropy -= probability * log2(probability);
            }
        }
        
        return entropy;
    }
    
    // Lấy giá trị của thuộc tính từ sample
    string getAttributeValue(const Sample& sample, const string& attribute) {
        if (attribute == "Dang") return sample.dang;
        if (attribute == "Chieu_cao") return sample.chieu_cao;
        if (attribute == "Gioi_tinh") return sample.gioi_tinh;
        return "";
    }
    
    // Phân chia dữ liệu theo giá trị của thuộc tính
    map<string, vector<Sample>> splitByAttribute(
        const vector<Sample>& samples, 
        const string& attribute) {
        
        map<string, vector<Sample>> subsets;
        
        for (const auto& sample : samples) {
            string value = getAttributeValue(sample, attribute);
            subsets[value].push_back(sample);
        }
        
        return subsets;
    }
    
    // Tính Information Gain
    double calculateInformationGain(
        const vector<Sample>& samples, 
        const string& attribute) {
        
        double totalEntropy = calculateEntropy(samples);
        auto subsets = splitByAttribute(samples, attribute);
        
        double weightedEntropy = 0.0;
        int total = samples.size();
        
        for (const auto& pair : subsets) {
            double weight = (double)pair.second.size() / total;
            weightedEntropy += weight * calculateEntropy(pair.second);
        }
        
        return totalEntropy - weightedEntropy;
}
// Chọn thuộc tính tốt nhất
    string selectBestAttribute(
        const vector<Sample>& samples, 
        const vector<string>& availableAttributes) {
        
        double maxGain = -1.0;
        string bestAttribute = "";
        
        cout << "\n  Tinh Information Gain cho cac thuoc tinh:\n";
        cout << "  -----------------------------------------\n";
        
        for (const auto& attribute : availableAttributes) {
            double gain = calculateInformationGain(samples, attribute);
            cout << "  " << setw(15) << left << attribute 
                 << " : IG = " << fixed << setprecision(4) << gain << endl;
            
            if (gain > maxGain) {
                maxGain = gain;
                bestAttribute = attribute;
            }
        }
        
        cout << "\n  => Chon thuoc tinh: " << bestAttribute 
             << " (IG = " << fixed << setprecision(4) << maxGain << ")\n";
        
        return bestAttribute;
    }
    
    // Kiểm tra xem tất cả samples có cùng nhãn không
    bool allSameClass(const vector<Sample>& samples) {
        if (samples.empty()) return true;
        
        string firstClass = samples[0].thuoc_chau;
        for (const auto& sample : samples) {
            if (sample.thuoc_chau != firstClass) {
                return false;
            }
        }
        return true;
    }
    
    // Lấy nhãn phổ biến nhất
    string getMajorityClass(const vector<Sample>& samples) {
        map<string, int> classCounts;
        for (const auto& sample : samples) {
            classCounts[sample.thuoc_chau]++;
        }
        
        string majorityClass = "";
        int maxCount = 0;
        for (const auto& pair : classCounts) {
            if (pair.second > maxCount) {
                maxCount = pair.second;
                majorityClass = pair.first;
            }
        }
        
        return majorityClass;
    }
    
    // Xây dựng cây quyết định (đệ quy)
    TreeNode* buildTree(
        const vector<Sample>& samples, 
        vector<string> availableAttributes,
        int depth) {
        
        TreeNode* node = new TreeNode();
        
        // Điều kiện dừng 1: Tất cả samples cùng nhãn
        if (allSameClass(samples)) {
            node->isLeaf = true;
            node->classification = samples[0].thuoc_chau;
            return node;
        }
        
        // Điều kiện dừng 2: Không còn thuộc tính
        if (availableAttributes.empty()) {
            node->isLeaf = true;
            node->classification = getMajorityClass(samples);
            return node;
        }
        
        // Chọn thuộc tính tốt nhất
        string bestAttribute = selectBestAttribute(samples, availableAttributes);
        node->attribute = bestAttribute;
        
        // Xóa thuộc tính đã chọn khỏi danh sách
        vector<string> remainingAttributes;
        for (const auto& attr : availableAttributes) {
            if (attr != bestAttribute) {
                remainingAttributes.push_back(attr);
            }
        }
        
        // Phân chia dữ liệu và xây dựng cây con
        auto subsets = splitByAttribute(samples, bestAttribute);
        
        cout << "\n  Phan chia theo " << bestAttribute << ":\n";
        for (const auto& pair : subsets) {
            cout << "    - " << pair.first << ": " 
                 << pair.second.size() << " mau\n";
        }
        
        for (const auto& pair : subsets) {
            if (!pair.second.empty()) {
                cout << "\n  => Xu ly nhanh " << bestAttribute 
                     << " = " << pair.first << ":\n";
                node->children[pair.first] = buildTree(
                    pair.second, 
                    remainingAttributes, 
                    depth + 1
                );
            }
        }
        
        return node;
    }
    
    // In cây quyết định
    void printTree(TreeNode* node, string prefix, string value) {
        if (node == nullptr) return;
        
        if (!value.empty()) {
            cout << prefix << "├─ " << value << " -> ";
        }
        
        if (node->isLeaf) {
            cout << "[" << node->classification << "]" << endl;
        } else {
            cout << node->attribute << endl;
            
            int count = 0;
            for (const auto& pair : node->children) {
                count++;
                string newPrefix = prefix;
                if (!value.empty()) {
                    newPrefix += (count == node->children.size() ? "    " : "│   ");
                }
                printTree(pair.second, newPrefix, pair.first);
            }
        }
    }
    
    // Phân loại một mẫu mới
    string classify(TreeNode* node, const Sample& sample) {
        if (node->isLeaf) {
            return node->classification;
        }
        
        string value = getAttributeValue(sample, node->attribute);
        
        if (node->children.find(value) != node->children.end()) {
            return classify(node->children[value], sample);
        }
        
        return "UNKNOWN";
    }
    
public:
    QuinLanAlgorithm() {
        // Khởi tạo dữ liệu từ bảng
        dataset = {
            Sample("To", "Trung_binh", "Nam", "Chau_AU"),
            Sample("Nhon", "Thap", "Nam", "Chau_AU"),
            Sample("Nhon", "Trung_binh", "Nam", "Chau_AU"),
            Sample("To", "Cao", "Nam", "Chau_AA"),
            Sample("Nhon", "Trung_binh", "Noo", "Chau_AA"),
            Sample("Nhon", "Cao", "Nam", "Chau_AA"),
            Sample("Nhon", "Cao", "Noo", "Chau_AA"),
            Sample("To", "Trung_binh", "Noo", "Chau_AA")
        };
        
        attributes = {"Dang", "Chieu_cao", "Gioi_tinh"};
    }
    
    void run() {
        cout << "\n================================================================\n";
        cout << "       THUAT TOAN QUINLAN (ID3) - CAY QUYET DINH\n";
        cout << "================================================================\n\n";
        
        cout << "BAI TOAN: Xac dinh nguoi Chau A hay Chau Au\n";
        cout << "Dua vao: Dang (To/Nhon), Chieu cao, Gioi tinh\n\n";
        
        // In dữ liệu ban đầu
        cout << "DU LIEU HUAN LUYEN:\n";
        cout << "-------------------\n";
        cout << "  " << setw(4) << "STT" 
             << setw(12) << "Dang" 
             << setw(15) << "Chieu cao"
             << setw(12) << "Gioi tinh"
             << setw(15) << "Thuoc chau" << endl;
        cout << "  " << string(58, '-') << endl;
        
        for (size_t i = 0; i < dataset.size(); i++) {
            cout << "  " << setw(4) << (i + 1)
                 << setw(12) << dataset[i].dang
                 << setw(15) << dataset[i].chieu_cao
                 << setw(12) << dataset[i].gioi_tinh
                 << setw(15) << dataset[i].thuoc_chau << endl;
        }
        
        // Tính Entropy ban đầu
        double initialEntropy = calculateEntropy(dataset);
        cout << "\n\nENTROPY BAN DAU:\n";
        cout << "----------------\n";
        cout << "  Entropy(S) = " << fixed << setprecision(4) 
             << initialEntropy << endl;
        
        // Xây dựng cây
        cout << "\n\nXAY DUNG CAY QUYET DINH:\n";
        cout << "========================\n";
        
        TreeNode* root = buildTree(dataset, attributes, 0);
        
        // In cây quyết định
        cout << "\n\nCAY QUYET DINH KET QUA:\n";
        cout << "=======================\n\n";
        printTree(root, "", "");
        
        // Test phân loại
        cout << "\n\nKIEM TRA PHAN LOAI:\n";
        cout << "===================\n\n";
        
        // Test case 1
        Sample testCase1("To", "Cao", "Nam", "?");
        string result1 = classify(root, testCase1);
        
        cout << "  Mau 1 can phan loai:\n";
        cout << "    - Dang: To\n";
        cout << "    - Chieu cao: Cao\n";
        cout << "    - Gioi tinh: Nam\n";
        cout << "  => Ket qua: " << result1 << "\n\n";
        
        // Test case 2
        Sample testCase2("Nhon", "Thap", "Noo", "?");
        string result2 = classify(root, testCase2);
        
        cout << "  Mau 2 can phan loai:\n";
        cout << "    - Dang: Nhon\n";
        cout << "    - Chieu cao: Thap\n";
        cout << "    - Gioi tinh: Noo\n";
        cout << "  => Ket qua: " << result2 << "\n";
        
        cout << "\n================================================================\n";
        cout << "                    KET THUC CHUONG TRINH\n";
        cout << "================================================================\n\n";
    }
};

int main() {
    QuinLanAlgorithm algorithm;
    algorithm.run();
    
    return 0;
}
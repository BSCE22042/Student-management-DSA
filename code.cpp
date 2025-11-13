#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <ctime>
#include <iomanip>

using namespace std;

// ==================== DATA STRUCTURES ====================

// Node for linked list
template <typename T>
struct ListNode {
    T data;
    shared_ptr<ListNode<T>> next;
    
    ListNode(const T& value) : data(value), next(nullptr) {}
};

// Linked List implementation
template <typename T>
class LinkedList {
private:
    shared_ptr<ListNode<T>> head;
    int size;

public:
    LinkedList() : head(nullptr), size(0) {}
    
    void insert(const T& value) {
        auto newNode = make_shared<ListNode<T>>(value);
        if (!head) {
            head = newNode;
        } else {
            auto current = head;
            while (current->next) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
    }
    
    bool remove(const T& value) {
        if (!head) return false;
        
        if (head->data == value) {
            head = head->next;
            size--;
            return true;
        }
        
        auto current = head;
        while (current->next && !(current->next->data == value)) {
            current = current->next;
        }
        
        if (current->next) {
            current->next = current->next->next;
            size--;
            return true;
        }
        
        return false;
    }
    
    shared_ptr<ListNode<T>> search(const T& value) const {
        auto current = head;
        while (current) {
            if (current->data == value) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    void display() const {
        auto current = head;
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }
    
    int getSize() const { return size; }
    
    bool isEmpty() const { return size == 0; }
    
    vector<T> toVector() const {
        vector<T> result;
        auto current = head;
        while (current) {
            result.push_back(current->data);
            current = current->next;
        }
        return result;
    }
};

// Binary Search Tree Node
template <typename T>
struct BSTNode {
    T data;
    shared_ptr<BSTNode<T>> left;
    shared_ptr<BSTNode<T>> right;
    
    BSTNode(const T& value) : data(value), left(nullptr), right(nullptr) {}
};

// Binary Search Tree implementation
template <typename T>
class BinarySearchTree {
private:
    shared_ptr<BSTNode<T>> root;
    
    shared_ptr<BSTNode<T>> insertRec(shared_ptr<BSTNode<T>> node, const T& value) {
        if (!node) {
            return make_shared<BSTNode<T>>(value);
        }
        
        if (value < node->data) {
            node->left = insertRec(node->left, value);
        } else if (value > node->data) {
            node->right = insertRec(node->right, value);
        }
        
        return node;
    }
    
    shared_ptr<BSTNode<T>> searchRec(shared_ptr<BSTNode<T>> node, const T& value) const {
        if (!node || node->data == value) {
            return node;
        }
        
        if (value < node->data) {
            return searchRec(node->left, value);
        } else {
            return searchRec(node->right, value);
        }
    }
    
    void inOrderRec(shared_ptr<BSTNode<T>> node, vector<T>& result) const {
        if (node) {
            inOrderRec(node->left, result);
            result.push_back(node->data);
            inOrderRec(node->right, result);
        }
    }
    
    shared_ptr<BSTNode<T>> findMin(shared_ptr<BSTNode<T>> node) {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }
    
    shared_ptr<BSTNode<T>> removeRec(shared_ptr<BSTNode<T>> node, const T& value) {
        if (!node) return nullptr;
        
        if (value < node->data) {
            node->left = removeRec(node->left, value);
        } else if (value > node->data) {
            node->right = removeRec(node->right, value);
        } else {
            if (!node->left) {
                return node->right;
            } else if (!node->right) {
                return node->left;
            }
            
            auto minNode = findMin(node->right);
            node->data = minNode->data;
            node->right = removeRec(node->right, minNode->data);
        }
        
        return node;
    }

public:
    BinarySearchTree() : root(nullptr) {}
    
    void insert(const T& value) {
        root = insertRec(root, value);
    }
    
    bool search(const T& value) const {
        return searchRec(root, value) != nullptr;
    }
    
    vector<T> inOrderTraversal() const {
        vector<T> result;
        inOrderRec(root, result);
        return result;
    }
    
    bool remove(const T& value) {
        if (!search(value)) return false;
        root = removeRec(root, value);
        return true;
    }
    
    bool isEmpty() const {
        return root == nullptr;
    }
};

// ==================== SORTING ALGORITHMS ====================

class SortingAlgorithms {
public:
    // Bubble Sort - FIXED implementation
    template <typename T>
    static void bubbleSort(vector<T>& arr, bool (*compare)(const T&, const T&)) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                // If compare returns true, arr[j] should come before arr[j+1]
                // So if it returns false, they're in wrong order and need swapping
                if (compare(arr[j + 1], arr[j])) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
    
    // Quick Sort
    template <typename T>
    static void quickSort(vector<T>& arr, int low, int high, bool (*compare)(const T&, const T&)) {
        if (low < high) {
            int pi = partition(arr, low, high, compare);
            quickSort(arr, low, pi - 1, compare);
            quickSort(arr, pi + 1, high, compare);
        }
    }
    
    template <typename T>
    static int partition(vector<T>& arr, int low, int high, bool (*compare)(const T&, const T&)) {
        T pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; j++) {
            if (compare(arr[j], pivot)) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        return i + 1;
    }
    
    // Merge Sort
    template <typename T>
    static void mergeSort(vector<T>& arr, int left, int right, bool (*compare)(const T&, const T&)) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            mergeSort(arr, left, mid, compare);
            mergeSort(arr, mid + 1, right, compare);
            merge(arr, left, mid, right, compare);
        }
    }
    
    template <typename T>
    static void merge(vector<T>& arr, int left, int mid, int right, bool (*compare)(const T&, const T&)) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        
        vector<T> L(n1), R(n2);
        
        for (int i = 0; i < n1; i++)
            L[i] = arr[left + i];
        for (int j = 0; j < n2; j++)
            R[j] = arr[mid + 1 + j];
        
        int i = 0, j = 0, k = left;
        
        while (i < n1 && j < n2) {
            if (compare(L[i], R[j])) {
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
            i++;
            k++;
        }
        
        while (j < n2) {
            arr[k] = R[j];
            j++;
            k++;
        }
    }
    
    // Selection Sort for demonstration
    template <typename T>
    static void selectionSort(vector<T>& arr, bool (*compare)(const T&, const T&)) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            int minIndex = i;
            for (int j = i + 1; j < n; j++) {
                if (compare(arr[j], arr[minIndex])) {
                    minIndex = j;
                }
            }
            if (minIndex != i) {
                swap(arr[i], arr[minIndex]);
            }
        }
    }
};

// ==================== STUDENT CLASS ====================

class Student {
private:
    string studentId;
    string name;
    int age;
    double gpa;
    string department;

public:
    Student() : studentId(""), name(""), age(0), gpa(0.0), department("") {}
    
    Student(const string& id, const string& n, int a, double g, const string& dept)
        : studentId(id), name(n), age(a), gpa(g), department(dept) {}
    
    // Getters
    string getStudentId() const { return studentId; }
    string getName() const { return name; }
    int getAge() const { return age; }
    double getGPA() const { return gpa; }
    string getDepartment() const { return department; }
    
    // Setters
    void setStudentId(const string& id) { studentId = id; }
    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }
    void setGPA(double g) { gpa = g; }
    void setDepartment(const string& dept) { department = dept; }
    
    // Operator overloading for comparisons
    bool operator==(const Student& other) const {
        return studentId == other.studentId;
    }
    
    bool operator<(const Student& other) const {
        return studentId < other.studentId;
    }
    
    bool operator>(const Student& other) const {
        return studentId > other.studentId;
    }
    
    bool operator<=(const Student& other) const {
        return studentId <= other.studentId;
    }
    
    bool operator>=(const Student& other) const {
        return studentId >= other.studentId;
    }
    
    bool operator!=(const Student& other) const {
        return studentId != other.studentId;
    }
    
    friend ostream& operator<<(ostream& os, const Student& student) {
        os << left << setw(12) << student.studentId 
           << setw(20) << student.name 
           << setw(6) << student.age 
           << setw(6) << fixed << setprecision(2) << student.gpa 
           << setw(15) << student.department;
        return os;
    }
};

// Comparison functions for sorting
bool compareById(const Student& a, const Student& b) {
    return a.getStudentId() < b.getStudentId();
}

bool compareByName(const Student& a, const Student& b) {
    return a.getName() < b.getName();
}

bool compareByGPA(const Student& a, const Student& b) {
    return a.getGPA() < b.getGPA();
}

bool compareByGPADesc(const Student& a, const Student& b) {
    return a.getGPA() > b.getGPA();
}

bool compareByAge(const Student& a, const Student& b) {
    return a.getAge() < b.getAge();
}

// Comparison functions for integers
bool compareIntAsc(const int& a, const int& b) {
    return a < b;
}

bool compareIntDesc(const int& a, const int& b) {
    return a > b;
}

// ==================== STUDENT MANAGEMENT SYSTEM ====================

class StudentManagementSystem {
private:
    LinkedList<Student> studentList;
    BinarySearchTree<string> studentIdIndex;
    vector<Student> studentsVector;
    
    const string dataFile = "students.dat";
    
    void loadFromFile() {
        ifstream file(dataFile);
        if (!file) return;
        
        string line;
        while (getline(file, line)) {
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);
            size_t pos3 = line.find(',', pos2 + 1);
            size_t pos4 = line.find(',', pos3 + 1);
            
            if (pos1 != string::npos && pos2 != string::npos && 
                pos3 != string::npos && pos4 != string::npos) {
                
                string id = line.substr(0, pos1);
                string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
                int age = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
                double gpa = stod(line.substr(pos3 + 1, pos4 - pos3 - 1));
                string dept = line.substr(pos4 + 1);
                
                Student student(id, name, age, gpa, dept);
                studentList.insert(student);
                studentIdIndex.insert(id);
                studentsVector.push_back(student);
            }
        }
        file.close();
    }
    
    void saveToFile() {
        ofstream file(dataFile);
        if (!file) {
            cout << "Error: Cannot open file for writing!" << endl;
            return;
        }
        
        auto students = studentList.toVector();
        for (const auto& student : students) {
            file << student.getStudentId() << ","
                 << student.getName() << ","
                 << student.getAge() << ","
                 << student.getGPA() << ","
                 << student.getDepartment() << "\n";
        }
        file.close();
    }
    
    void refreshVector() {
        studentsVector = studentList.toVector();
    }

public:
    StudentManagementSystem() {
        loadFromFile();
        refreshVector();
    }
    
    ~StudentManagementSystem() {
        saveToFile();
    }
    
    void addStudent() {
        string id, name, dept;
        int age;
        double gpa;
        
        cout << "\n=== Add New Student ===" << endl;
        cout << "Student ID: ";
        cin >> id;
        cin.ignore();
        
        if (studentIdIndex.search(id)) {
            cout << "Error: Student ID already exists!" << endl;
            return;
        }
        
        cout << "Name: ";
        getline(cin, name);
        cout << "Age: ";
        cin >> age;
        cout << "GPA: ";
        cin >> gpa;
        cin.ignore();
        cout << "Department: ";
        getline(cin, dept);
        
        Student student(id, name, age, gpa, dept);
        studentList.insert(student);
        studentIdIndex.insert(id);
        refreshVector();
        
        cout << "Student added successfully!" << endl;
    }
    
    void removeStudent() {
        string id;
        cout << "\n=== Remove Student ===" << endl;
        cout << "Enter Student ID to remove: ";
        cin >> id;
        
        Student temp(id, "", 0, 0.0, "");
        if (studentList.remove(temp)) {
            studentIdIndex.remove(id);
            refreshVector();
            cout << "Student removed successfully!" << endl;
        } else {
            cout << "Error: Student not found!" << endl;
        }
    }
    
    void searchStudent() {
        string id;
        cout << "\n=== Search Student ===" << endl;
        cout << "Enter Student ID to search: ";
        cin >> id;
        
        if (studentIdIndex.search(id)) {
            auto students = studentList.toVector();
            for (const auto& student : students) {
                if (student.getStudentId() == id) {
                    cout << "\nStudent Found:" << endl;
                    displayHeader();
                    cout << student << endl;
                    return;
                }
            }
        }
        cout << "Student not found!" << endl;
    }
    
    void displayAllStudents() {
        cout << "\n=== All Students ===" << endl;
        if (studentList.isEmpty()) {
            cout << "No students in the system." << endl;
            return;
        }
        
        displayHeader();
        auto students = studentList.toVector();
        for (const auto& student : students) {
            cout << student << endl;
        }
        cout << "Total students: " << students.size() << endl;
    }
    
    void sortStudents() {
        if (studentsVector.empty()) {
            cout << "No students to sort!" << endl;
            return;
        }
        
        cout << "\n=== Sort Students ===" << endl;
        cout << "1. Sort by Student ID (Bubble Sort)" << endl;
        cout << "2. Sort by Name (Quick Sort)" << endl;
        cout << "3. Sort by GPA Ascending (Merge Sort)" << endl;
        cout << "4. Sort by GPA Descending (Merge Sort)" << endl;
        cout << "5. Sort by Age (Selection Sort)" << endl;
        cout << "Choose sorting method: ";
        
        int choice;
        cin >> choice;
        
        vector<Student> sortedStudents = studentsVector;
        
        switch (choice) {
            case 1:
                SortingAlgorithms::bubbleSort(sortedStudents, compareById);
                cout << "Sorted by Student ID (Bubble Sort):" << endl;
                break;
            case 2:
                SortingAlgorithms::quickSort(sortedStudents, 0, sortedStudents.size() - 1, compareByName);
                cout << "Sorted by Name (Quick Sort):" << endl;
                break;
            case 3:
                SortingAlgorithms::mergeSort(sortedStudents, 0, sortedStudents.size() - 1, compareByGPA);
                cout << "Sorted by GPA Ascending (Merge Sort):" << endl;
                break;
            case 4:
                SortingAlgorithms::mergeSort(sortedStudents, 0, sortedStudents.size() - 1, compareByGPADesc);
                cout << "Sorted by GPA Descending (Merge Sort):" << endl;
                break;
            case 5:
                SortingAlgorithms::selectionSort(sortedStudents, compareByAge);
                cout << "Sorted by Age (Selection Sort):" << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
                return;
        }
        
        displayHeader();
        for (const auto& student : sortedStudents) {
            cout << student << endl;
        }
    }
    
    void displayStatistics() {
        if (studentsVector.empty()) {
            cout << "No students for statistics!" << endl;
            return;
        }
        
        double totalGPA = 0.0;
        double minGPA = studentsVector[0].getGPA();
        double maxGPA = studentsVector[0].getGPA();
        vector<string> departments;
        
        for (const auto& student : studentsVector) {
            totalGPA += student.getGPA();
            minGPA = min(minGPA, student.getGPA());
            maxGPA = max(maxGPA, student.getGPA());
            
            if (find(departments.begin(), departments.end(), student.getDepartment()) == departments.end()) {
                departments.push_back(student.getDepartment());
            }
        }
        
        double averageGPA = totalGPA / studentsVector.size();
        
        cout << "\n=== Statistics ===" << endl;
        cout << "Total Students: " << studentsVector.size() << endl;
        cout << "Average GPA: " << fixed << setprecision(2) << averageGPA << endl;
        cout << "Highest GPA: " << maxGPA << endl;
        cout << "Lowest GPA: " << minGPA << endl;
        cout << "Departments: " << departments.size() << endl;
        for (const auto& dept : departments) {
            cout << "  - " << dept << endl;
        }
    }
    
    void demonstrateDataStructures() {
        cout << "\n=== Data Structures Demonstration ===" << endl;
        
        // Linked List Demo
        cout << "\n1. Linked List Operations:" << endl;
        LinkedList<int> demoList;
        demoList.insert(10);
        demoList.insert(20);
        demoList.insert(30);
        cout << "Linked List: ";
        demoList.display();
        
        demoList.remove(20);
        cout << "After removing 20: ";
        demoList.display();
        
        // BST Demo
        cout << "\n2. Binary Search Tree Operations:" << endl;
        BinarySearchTree<int> demoBST;
        demoBST.insert(50);
        demoBST.insert(30);
        demoBST.insert(70);
        demoBST.insert(20);
        demoBST.insert(40);
        
        auto bstElements = demoBST.inOrderTraversal();
        cout << "BST In-order: ";
        for (int val : bstElements) {
            cout << val << " ";
        }
        cout << endl;
        
        cout << "Search for 30: " << (demoBST.search(30) ? "Found" : "Not Found") << endl;
        cout << "Search for 100: " << (demoBST.search(100) ? "Found" : "Not Found") << endl;
        
        // Sorting Demo
        cout << "\n3. Sorting Algorithms:" << endl;
        vector<int> numbers = {64, 34, 25, 12, 22, 11, 90};
        cout << "Original: ";
        for (int num : numbers) cout << num << " ";
        cout << endl;
        
        vector<int> bubbleSorted = numbers;
        SortingAlgorithms::bubbleSort(bubbleSorted, compareIntAsc);
        cout << "Bubble Sort (Asc): ";
        for (int num : bubbleSorted) cout << num << " ";
        cout << endl;
        
        vector<int> quickSorted = numbers;
        SortingAlgorithms::quickSort(quickSorted, 0, quickSorted.size() - 1, compareIntAsc);
        cout << "Quick Sort (Asc): ";
        for (int num : quickSorted) cout << num << " ";
        cout << endl;
        
        vector<int> mergeSorted = numbers;
        SortingAlgorithms::mergeSort(mergeSorted, 0, mergeSorted.size() - 1, compareIntDesc);
        cout << "Merge Sort (Desc): ";
        for (int num : mergeSorted) cout << num << " ";
        cout << endl;
        
        vector<int> selectionSorted = numbers;
        SortingAlgorithms::selectionSort(selectionSorted, compareIntAsc);
        cout << "Selection Sort (Asc): ";
        for (int num : selectionSorted) cout << num << " ";
        cout << endl;
    }

private:
    void displayHeader() const {
        cout << left << setw(12) << "Student ID" 
             << setw(20) << "Name" 
             << setw(6) << "Age" 
             << setw(6) << "GPA" 
             << setw(15) << "Department" << endl;
        cout << string(60, '-') << endl;
    }
};

// ==================== MAIN APPLICATION ====================

class Application {
private:
    StudentManagementSystem sms;

public:
    void run() {
        cout << "==========================================" << endl;
        cout << "   STUDENT MANAGEMENT SYSTEM" << endl;
        cout << "   Data Structures & Algorithms Project" << endl;
        cout << "==========================================" << endl;
        
        int choice;
        do {
            displayMenu();
            cout << "Enter your choice (1-8): ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    sms.addStudent();
                    break;
                case 2:
                    sms.removeStudent();
                    break;
                case 3:
                    sms.searchStudent();
                    break;
                case 4:
                    sms.displayAllStudents();
                    break;
                case 5:
                    sms.sortStudents();
                    break;
                case 6:
                    sms.displayStatistics();
                    break;
                case 7:
                    sms.demonstrateDataStructures();
                    break;
                case 8:
                    cout << "Thank you for using Student Management System!" << endl;
                    break;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
            
            if (choice != 8) {
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
            }
            
        } while (choice != 8);
    }

private:
    void displayMenu() {
        cout << "\n========== MAIN MENU ==========" << endl;
        cout << "1. Add New Student" << endl;
        cout << "2. Remove Student" << endl;
        cout << "3. Search Student" << endl;
        cout << "4. Display All Students" << endl;
        cout << "5. Sort Students" << endl;
        cout << "6. Display Statistics" << endl;
        cout << "7. Demonstrate Data Structures" << endl;
        cout << "8. Exit" << endl;
        cout << "===============================" << endl;
    }
};

// ==================== MAIN FUNCTION ====================

int main() {
    Application app;
    app.run();
    return 0;
}
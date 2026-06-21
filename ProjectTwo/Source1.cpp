//============================================================================
// ProjectTwo.cpp
// ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

//============================================================================
// Course Structure
//============================================================================

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    // Default constructor
    Course() {}
};


//============================================================================
// Node Structure for Binary Search Tree
//============================================================================

struct Node {
    Course course;
    Node* left;
    Node* right;

    // Default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Constructor with course
    Node(Course aCourse) : Node() {
        course = aCourse;
    }
};

//============================================================================
// Binary Search Tree Class
//============================================================================

class BinarySearchTree {

private:
    Node* root;

    // Helper functions
    void addNode(Node* node, Course course);
    void inOrder(Node* node);

public:

    // Constructor
    BinarySearchTree();

    // Destructor
    virtual ~BinarySearchTree();

    // Public methods
    void Insert(Course course);

    Course Search(string courseNumber);

    void InOrder();
};
//=====================================================
// Function Prototypes
//=====================================================

void loadCourses(string fileName, BinarySearchTree* bst);

void printCourse(BinarySearchTree* bst, string courseNumber);

//============================================================================
// Constructor
//============================================================================

BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

//============================================================================
// Destructor
//============================================================================

BinarySearchTree::~BinarySearchTree() {

    // Cleanup will be added later
}

//============================================================================
// Insert Course
//============================================================================

void BinarySearchTree::Insert(Course course) {

    if (root == nullptr) {

        root = new Node(course);

    }
    else {

        addNode(root, course);

    }
}

//============================================================================
// In-Order Traversal
//============================================================================

void BinarySearchTree::InOrder() {

    inOrder(root);

}
//============================================================================
// Add Node (Recursive)
//============================================================================

void BinarySearchTree::addNode(Node* node, Course course) {

    // Insert to the left
    if (course.courseNumber < node->course.courseNumber) {

        if (node->left == nullptr) {

            node->left = new Node(course);

        }
        else {

            addNode(node->left, course);

        }
    }

    // Insert to the right
    else {

        if (node->right == nullptr) {

            node->right = new Node(course);

        }
        else {

            addNode(node->right, course);

        }
    }
}

//============================================================================
// Search for a Course
//============================================================================

Course BinarySearchTree::Search(string courseNumber) {

    Node* currentNode = root;

    while (currentNode != nullptr) {

        // Course found
        if (currentNode->course.courseNumber == courseNumber) {

            return currentNode->course;

        }

        // Search left subtree
        if (courseNumber < currentNode->course.courseNumber) {

            currentNode = currentNode->left;

        }

        // Search right subtree
        else {

            currentNode = currentNode->right;

        }
    }

    // Course not found
    Course course;
    return course;
}

//============================================================================
// In-Order Traversal
// Prints courses alphabetically
//============================================================================

void BinarySearchTree::inOrder(Node* node) {

    if (node != nullptr) {

        // Traverse left subtree
        inOrder(node->left);

        // Print current course
        cout << node->course.courseNumber
            << ", "
            << node->course.courseTitle
            << endl;

        // Traverse right subtree
        inOrder(node->right);

    }
}
//============================================================================
// Load Courses From File
//============================================================================

void loadCourses(string fileName, BinarySearchTree* bst) {

    ifstream inputFile(fileName);

    // Check if file opened successfully
    if (!inputFile.is_open()) {

        cout << "Error: Unable to open file." << endl;
        return;

    }

    string line;

    // Read each line from the file
    while (getline(inputFile, line)) {

        stringstream ss(line);
        string token;

        Course course;

        // Course number
        getline(ss, token, ',');
        course.courseNumber = token;

        // Course title
        getline(ss, token, ',');
        course.courseTitle = token;

        // Read prerequisites (if any)
        while (getline(ss, token, ',')) {

            course.prerequisites.push_back(token);

        }

        // Insert course into the Binary Search Tree
        bst->Insert(course);

    }

    inputFile.close();

    cout << "Courses loaded successfully." << endl;
}
//============================================================================
// Print Course Information
//============================================================================

void printCourse(BinarySearchTree* bst, string courseNumber) {

    // Search for the requested course
    Course course = bst->Search(courseNumber);

    // Check if course exists
    if (course.courseNumber.empty()) {

        cout << "Course not found." << endl;
        return;

    }

    // Print course number and title
    cout << endl;
    cout << course.courseNumber << ", "
        << course.courseTitle << endl;

    // Print prerequisites
    if (course.prerequisites.size() > 0) {

        cout << "Prerequisites: ";

        for (unsigned int i = 0; i < course.prerequisites.size(); i++) {

            // Find prerequisite course
            Course prereqCourse = bst->Search(course.prerequisites[i]);

            cout << prereqCourse.courseNumber
                << ", "
                << prereqCourse.courseTitle;

            // Print commas between prerequisites
            if (i < course.prerequisites.size() - 1) {

                cout << "; ";

            }
        }

        cout << endl;
    }
    else {

        cout << "Prerequisites: None" << endl;

    }
}
//============================================================================
// Main Function
//============================================================================

int main() {

    // Create Binary Search Tree
    BinarySearchTree* bst = new BinarySearchTree();

    string fileName;
    string courseNumber;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        // Display menu
        cout << endl;
        cout << "  1. Load Data Structure" << endl;
        cout << "  2. Print Course List" << endl;
        cout << "  3. Print Course" << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        cin >> choice;

        switch (choice) {

        case 1:

            // Ask user for input file name
            cout << "Enter file name: ";
            cin >> fileName;

            loadCourses(fileName, bst);

            break;

        case 2:

            cout << endl;
            cout << "Here is a sample schedule:" << endl;
            cout << endl;

            bst->InOrder();

            break;

        case 3:

            cout << "What course do you want to know about? ";

            cin >> courseNumber;

            // Convert input to uppercase
            for (char& c : courseNumber) {
                c = toupper(c);
            }

            printCourse(bst, courseNumber);

            break;

        case 9:

            cout << "Thank you for using the course planner!" << endl;

            break;

        default:

            cout << choice << " is not a valid option." << endl;

        }
    }

    // Free memory
    delete bst;

    return 0;
}
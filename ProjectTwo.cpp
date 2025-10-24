
// Name        : ProjectTwo
// Author      : Aleyna Morales
// Course      : CS-300 DSA: Analysis and Design
// Description : ABCU'S Advising Assistance Program



#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Course Structure
struct Course {
	string courseNumber;
	string courseTitle;
	vector<string> prerequisites;
};

// Binary Search Tree Node
struct Node {
	Course course;
	Node* left;
	Node* right;
	
	Node(Course aCourse) {
		this->course = aCourse;
		this->left = nullptr;
		this->right = nullptr;
	}
};

// Binary Search Tree Class
class BinarySearchTree {
private:
	Node* root;
	void addNode(Node* node, Course course) {
		if (course.courseNumber < node->course.courseNumber) {
			if (node->left == nullptr) {
				node->left = new Node(course);
			}
			else {
				addNode(node->left, course);
			}
		}
		else {
			if (node->right == nullptr) {
				node->right = new Node(course);
			}
			else {
				addNode(node->right, course);
			}
		}
	}

	void inOrder(Node* node) {
		if (node != nullptr) {
			inOrder(node->left);
			cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
			inOrder(node->right);
		}
	}

	Course search(Node* node, string courseNumber) {
		if (node == nullptr) {
			return Course();
		}
		if (node->course.courseNumber == courseNumber) {
			return node->course;
		}
		if (courseNumber < node->course.courseNumber) {
			return search(node->left, courseNumber);
		}
		else {
			return search(node->right, courseNumber);
		}
	}

	void deleteTree(Node* node) {
		if (node) {
			deleteTree(node->left);
			deleteTree(node->right);
			delete node;
		}
	}

public:
	BinarySearchTree() {
		root = nullptr;
	}
	~BinarySearchTree() {
		deleteTree(root);
	}

	void Insert(Course course) {
		if (root == nullptr) {
			root = new Node(course);
		}
		else {
			addNode(root, course);
		}
	}

	void PrintInOrder() {
		inOrder(root);
	}

	Course Search(string courseNumber) {
		return search(root, courseNumber);
	}
};

//Helper Functions
string trim(const string& str) {
	size_t first = str.find_first_not_of(" \t\r\n");
	if (first == string::npos) return "";
	size_t last = str.find_last_not_of(" \t\r\n");
	return str.substr(first, last - first + 1);
}

//Loads Courses from File
void loadCourses(string filename, BinarySearchTree* bst) {
	ifstream file(filename);
	if (!file.is_open()) {
		cout << "Error when opening file: " << filename << endl;
		return;
	}
	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;

		stringstream ss(line);
		string token;
		vector<string> tokens;

		// This splits line by commas
		while (getline(ss, token, ',')) {
			tokens.push_back(trim(token));
		}

		//Create Course Object
		Course course;
		if (tokens.size() >= 2) {
			course.courseNumber = tokens[0];
			course.courseTitle = tokens[1];

			for (size_t i = 2; i < tokens.size(); ++i) {
				course.prerequisites.push_back(tokens[i]);
			}
			bst->Insert(course);
		}
	}

	file.close();
	cout << "Courses loaded successfully" << endl;
}


// Print Course Information
void printCourseInfo(Course course) {
	if (course.courseNumber.empty()) {
		cout << "Course not found." << endl;
		return;
	}

	cout << course.courseNumber << ", " << course.courseTitle << endl;

	if (!course.prerequisites.empty()) {
		cout << "Prerequisites: ";
		for (size_t i = 0; i < course.prerequisites.size(); ++i) {
			cout << course.prerequisites[i];
			if (i < course.prerequisites.size() - 1)
				cout << ", ";
		}
		cout << endl;
	}
	else {
		cout << "No prerequisites." << endl;
	}
}


// Display Menu
void displayMenu() {
	cout << "Welcome to ABCU's course planner!" << endl;

	int choice = 0;
	bool loaded = false;
	BinarySearchTree* bst = new BinarySearchTree();

	while (choice != 9) {
		cout << "\n1. Load Data Structure." << endl;
		cout << "2. Print Course List." << endl;
		cout << "3. Print Course." << endl;
		cout << "4. Exit." << endl;
		cout << "\nChoose your option here: ";

		cin >> choice;
		switch (choice) {
		case 1: {
			string filename;
			cout << "Enter the name of the file to load: ";
			cin >> filename;
			loadCourses(filename, bst);
			loaded = true;
			break;
		}
		case 2:
			if (!loaded) {
				cout << "Please load data first" << endl;
			}
			else {
				cout << "\nHere is a sample schedule:\n" << endl;
				bst->PrintInOrder();
			}
			break;
		case 3:
			if (!loaded) {
				cout << "Please load data first" << endl;
			}
			else {
				string courseNumber;
				cout << "Select the course to view: ";
				cin >> courseNumber;

				transform(courseNumber.begin(), courseNumber.end(), courseNumber.begin(), ::toupper);
				Course course = bst->Search(courseNumber);
				printCourseInfo(course);
			}
			break;
		case 9:
			cout << "Thank you for using ABCU's course planner!" << endl;
			break;
		default:
			cout << choice << " is not a valid option. Please try again." << endl;
			break;
		}
	}

	delete bst;
}


// Main Function
int main() {
	displayMenu();
	return 0;
}
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct Candidate {
    int id;
    string name;
    int skillScore;
    int interviewScore;

    int totalScore() const {
        return skillScore + interviewScore;
    }

    void display() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Skill: " << skillScore
             << " | Interview: " << interviewScore
             << " | Total: " << totalScore() << "\n";
    }
};

struct Node {
    Candidate data;
    Node* left;
    Node* right;

    Node(Candidate c) : data(c), left(nullptr), right(nullptr) {}
};

class CandidateBST {
private:
    Node* root = nullptr;

    Node* insert(Node* node, Candidate c) {
        if (!node) return new Node(c);

        if (c.id < node->data.id)
            node->left = insert(node->left, c);
        else if (c.id > node->data.id)
            node->right = insert(node->right, c);
        else
            cout << "Candidate ID " << c.id << " already exists.\n";

        return node;
    }

    Node* search(Node* node, int id) {
        if (!node || node->data.id == id) return node;
        if (id < node->data.id) return search(node->left, id);
        return search(node->right, id);
    }

    Node* findMin(Node* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    Node* remove(Node* node, int id) {
        if (!node) return nullptr;

        if (id < node->data.id) {
            node->left = remove(node->left, id);
        } else if (id > node->data.id) {
            node->right = remove(node->right, id);
        } else {
            if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data.id);
        }
        return node;
    }

    void preorder(Node* node) {
        if (!node) return;
        node->data.display();
        preorder(node->left);
        preorder(node->right);
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        node->data.display();
        inorder(node->right);
    }

    void postorder(Node* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        node->data.display();
    }

    void collectAll(Node* node, vector<Candidate>& list) {
        if (!node) return;
        list.push_back(node->data);
        collectAll(node->left, list);
        collectAll(node->right, list);
    }

public:
    void addCandidate(Candidate c) {
        root = insert(root, c);
    }

    void searchCandidate(int id) {
        Node* res = search(root, id);
        if (res) {
            cout << "Candidate Found:\n";
            res->data.display();
        } else {
            cout << "Candidate not found.\n";
        }
    }

    void updateCandidate(int id, string name, int skill, int interview) {
        Node* res = search(root, id);
        if (res) {
            res->data.name = name;
            res->data.skillScore = skill;
            res->data.interviewScore = interview;
            cout << "Candidate updated successfully.\n";
        } else {
            cout << "Candidate not found.\n";
        }
    }

    void removeCandidate(int id) {
        if (!search(root, id)) {
            cout << "Candidate not found.\n";
            return;
        }
        root = remove(root, id);
        cout << "Candidate removed successfully.\n";
    }

    void showPreorder() {
        if (!root) { cout << "No records available.\n"; return; }
        cout << "\n--- Preorder Report ---\n";
        preorder(root);
    }

    void showInorder() {
        if (!root) { cout << "No records available.\n"; return; }
        cout << "\n--- Inorder Report (Sorted by ID) ---\n";
        inorder(root);
    }

    void showPostorder() {
        if (!root) { cout << "No records available.\n"; return; }
        cout << "\n--- Postorder Report ---\n";
        postorder(root);
    }

    void showLevelOrder() {
        if (!root) { cout << "No records available.\n"; return; }
        cout << "\n--- Level-Order Report ---\n";
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();
            curr->data.display();
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
    }

    vector<Candidate> getAllCandidates() {
        vector<Candidate> list;
        collectAll(root, list);
        return list;
    }
};

class CandidateMaxHeap {
private:
    vector<Candidate> heap;

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[i].totalScore() > heap[parent].totalScore()) {
                swap(heap[i], heap[parent]);
                i = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int i) {
        int n = heap.size();
        while (true) {
            int largest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < n && heap[left].totalScore() > heap[largest].totalScore())
                largest = left;
            if (right < n && heap[right].totalScore() > heap[largest].totalScore())
                largest = right;

            if (largest != i) {
                swap(heap[i], heap[largest]);
                i = largest;
            } else {
                break;
            }
        }
    }

public:
    void push(Candidate c) {
        heap.push_back(c);
        heapifyUp(heap.size() - 1);
    }

    Candidate pop() {
        Candidate top = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapifyDown(0);
        return top;
    }

    bool empty() const {
        return heap.empty();
    }
};

int main() {
    CandidateBST bst;
    int choice;

    while (true) {
        cout << "\n=== AI Job Recruitment Platform ===\n"
             << "1. Add Candidate\n"
             << "2. Search Candidate\n"
             << "3. Update Candidate\n"
             << "4. Remove Candidate\n"
             << "5. Generate Reports (Traversals)\n"
             << "6. Rank Candidates (Max-Heap)\n"
             << "7. Exit\n"
             << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Candidate c;
            cout << "Enter ID: ";
            cin >> c.id;
            cout << "Enter Name: ";
            getline(cin >> ws, c.name);
            cout << "Enter Skill Score (0-100): ";
            cin >> c.skillScore;
            cout << "Enter Interview Score (0-100): ";
            cin >> c.interviewScore;
            bst.addCandidate(c);
        }
        else if (choice == 2) {
            int id;
            cout << "Enter Candidate ID to search: ";
            cin >> id;
            bst.searchCandidate(id);
        }
        else if (choice == 3) {
            int id, skill, interview;
            string name;
            cout << "Enter Candidate ID to update: ";
            cin >> id;
            cout << "Enter New Name: ";
            getline(cin >> ws, name);
            cout << "Enter New Skill Score: ";
            cin >> skill;
            cout << "Enter New Interview Score: ";
            cin >> interview;
            bst.updateCandidate(id, name, skill, interview);
        }
        else if (choice == 4) {
            int id;
            cout << "Enter Candidate ID to remove: ";
            cin >> id;
            bst.removeCandidate(id);
        }
        else if (choice == 5) {
            bst.showPreorder();
            bst.showInorder();
            bst.showPostorder();
            bst.showLevelOrder();
        }
        else if (choice == 6) {
            vector<Candidate> all = bst.getAllCandidates();
            if (all.empty()) {
                cout << "No candidates

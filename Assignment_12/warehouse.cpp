
#include <iostream>
#include <queue>
using namespace std;

struct Node
{
    int id;
    string name;
    Node *left, *right;
};

Node* createNode(int id, string name)
{
    Node* newNode = new Node;
    newNode->id = id;
    newNode->name = name;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}
Node* insert(Node* root, int id, string name)
{
    if (root == NULL)
        return createNode(id, name);

    if (id < root->id)
        root->left = insert(root->left, id, name);
    else if (id > root->id)
        root->right = insert(root->right, id, name);

    return root;
}

void preorder(Node* root)
{
    if (root != NULL)
    {
        cout << root->id << " " << root->name << endl;
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->id << " " << root->name << endl;
        inorder(root->right);
    }
}

void postorder(Node* root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->id << " " << root->name << endl;
    }
}

void levelorder(Node* root)
{
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty())
    {
        Node* temp = q.front();
        q.pop();

        cout << temp->id << " " << temp->name << endl;

        if (temp->left != NULL)
            q.push(temp->left);

        if (temp->right != NULL)
            q.push(temp->right);
    }
}

int main()
{
    Node* root = NULL;

    root = insert(root, 50, "Laptop");
    root = insert(root, 30, "Mouse");
    root = insert(root, 70, "Keyboard");
    root = insert(root, 20, "Monitor");
    root = insert(root, 40, "Printer");

    cout << "\nPreorder Traversal:\n";
    preorder(root);

    cout << "\nInorder Traversal:\n";
    inorder(root);

    cout << "\nPostorder Traversal:\n";
    postorder(root);

    cout << "\nLevel Order Traversal:\n";
    levelorder(root);

    priority_queue<int, vector<int>, greater<int>> heap;

    heap.push(3);
    heap.push(1);
    heap.push(5);
    heap.push(2);

    cout << "\nUrgent Restocking Priority:\n";

    while (!heap.empty())
    {
        cout << heap.top() << " ";
        heap.pop();
    }

    return 0;
}

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
struct Node
{
    int data;
    Node *left;
    Node *right;
    Node(int val)
    {
        data = val;
        left = NULL;
        right = NULL;
    }
};
class BST
{
public:
    Node *root;

    BST()
    {
        root = NULL;
    }

    Node* insert(Node *root, int val)
    {
        if (root == NULL)
        {
            return new Node(val);
        }

        if (val < root->data)
        {
            root->left = insert(root->left, val);
        }
        else
        {
            root->right = insert(root->right, val);
        }

        return root;
    }
    bool search(Node *root, int key)
    {
        if (root == NULL)
        {
            return false;
        }
        if (root->data == key)
        {
            return true;
        }
        if (key < root->data)
        {
            return search(root->left, key);
        }
        return search(root->right, key);
    }
    void inorder(Node *root)
    {
        if (root == NULL)
        {
            return;
        }
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
    Node* minvalue(Node *root)
    {
        while (root->left != NULL)
        {
            root = root->left;
        }
        return root;
    }
    Node* deletenode(Node *root, int key)
    {
        if (root == NULL)
        {
            return NULL;
        }
        if (key < root->data)
        {
            root->left = deletenode(root->left, key);
        }
        else if (key > root->data)
        {
            root->right = deletenode(root->right, key);
        }
        else
        {
            if (root->left == NULL)
            {
                Node *temp = root->right;

                delete root;

                return temp;
            }
            else if (root->right == NULL)
            {
                Node *temp = root->left;

                delete root;

                return temp;
            }
            Node *temp = minvalue(root->right);
            root->data = temp->data;
            root->right = deletenode(root->right, temp->data);
        }
        return root;
    }
};
int main()
{
    srand(time(0));
    double totalinsert = 0;
    double totaltraverse = 0;
    cout << "Set\tInsertion Time\tTraversal Time\n";
    for (int set = 1; set <= 5; set++)
    {
        BST tree;
        clock_t startinsert = clock();
        for (int i = 0; i < 100; i++)
        {
            int num = rand() % 1000;

            tree.root = tree.insert(tree.root, num);
        }
        clock_t endinsert = clock();
        double inserttime = double(endinsert - startinsert) / CLOCKS_PER_SEC;
        clock_t starttraverse = clock();
        tree.inorder(tree.root);
        clock_t endtraverse = clock();
        double traversetime =double(endtraverse - starttraverse) / CLOCKS_PER_SEC;
        cout << "\n" << set << "\t"
             << inserttime << "\t\t"
             << traversetime << endl;
        totalinsert += inserttime;
        totaltraverse += traversetime;
    }
    cout << "\nAverage Insertion Time = "<< totalinsert / 5 << endl;
    cout << "Average Traversal Time = "<< totaltraverse / 5 << endl;
    return 0;
}
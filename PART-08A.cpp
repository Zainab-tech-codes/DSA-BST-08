
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Step 1: Create Node Structure
struct TreeNode
{
    int bookID;
    string title;

    TreeNode* left;
    TreeNode* right;

    TreeNode(int id, string name)
    {
        bookID = id;
        title = name;

        left = nullptr;
        right = nullptr;
    }
};

// Step 2: Create BST Class
class BinarySearchTree
{
private:
    TreeNode* root;

    // Insert Function
    TreeNode* Insert(TreeNode* node, int id, string title)
    {
        if (node == nullptr)
        {
            return new TreeNode(id, title);
        }

        if (id < node->bookID)
        {
            node->left = Insert(node->left, id, title);
        }
        else if (id > node->bookID)
        {
            node->right = Insert(node->right, id, title);
        }
        else
        {
            cout << "Book ID already exists!\n";
        }

        return node;
    }

    // Search Function
    TreeNode* Search(TreeNode* node, int id)
    {
        if (node == nullptr || node->bookID == id)
        {
            return node;
        }

        if (id < node->bookID)
        {
            return Search(node->left, id);
        }

        return Search(node->right, id);
    }

    // Inorder: Left, Root, Right
    void InOrder(TreeNode* node)
    {
        if (node == nullptr)
            return;

        InOrder(node->left);

        cout << node->bookID << " - "
             << node->title << endl;

        InOrder(node->right);
    }

    // Preorder: Root, Left, Right
    void PreOrder(TreeNode* node)
    {
        if (node == nullptr)
            return;

        cout << node->bookID << " - "
             << node->title << endl;

        PreOrder(node->left);
        PreOrder(node->right);
    }

    // Postorder: Left, Right, Root
    void PostOrder(TreeNode* node)
    {
        if (node == nullptr)
            return;

        PostOrder(node->left);
        PostOrder(node->right);

        cout << node->bookID << " - "
             << node->title << endl;
    }

    // Find Minimum
    TreeNode* FindMinimum(TreeNode* node)
    {
        if (node == nullptr)
            return nullptr;

        while (node->left != nullptr)
        {
            node = node->left;
        }

        return node;
    }

    // Find Maximum
    TreeNode* FindMaximum(TreeNode* node)
    {
        if (node == nullptr)
            return nullptr;

        while (node->right != nullptr)
        {
            node = node->right;
        }

        return node;
    }

    // Clear Memory
    void Clear(TreeNode* node)
    {
        if (node == nullptr)
            return;

        Clear(node->left);
        Clear(node->right);

        delete node;
    }

public:

    // Constructor
    BinarySearchTree()
    {
        root = nullptr;
    }

    // Public Insert
    void Insert(int id, string title)
    {
        root = Insert(root, id, title);
    }

    // Public Search
    void Search(int id)
    {
        TreeNode* result = Search(root, id);

        if (result == nullptr)
        {
            cout << "Book not found!\n";
        }
        else
        {
            cout << "Book Found: "
                 << result->bookID << " - "
                 << result->title << endl;
        }
    }

    // Public Inorder
    void InOrder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!\n";
            return;
        }

        cout << "\nInorder Traversal:\n";
        InOrder(root);
    }

    // Public Preorder
    void PreOrder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!\n";
            return;
        }

        cout << "\nPreorder Traversal:\n";
        PreOrder(root);
    }

    // Public Postorder
    void PostOrder()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!\n";
            return;
        }

        cout << "\nPostorder Traversal:\n";
        PostOrder(root);
    }

    // Public Find Minimum
    void FindMinimum()
    {
        TreeNode* result = FindMinimum(root);

        if (result == nullptr)
        {
            cout << "Tree is empty!\n";
        }
        else
        {
            cout << "Smallest Book ID: "
                 << result->bookID << " - "
                 << result->title << endl;
        }
    }

    // Public Find Maximum
    void FindMaximum()
    {
        TreeNode* result = FindMaximum(root);

        if (result == nullptr)
        {
            cout << "Tree is empty!\n";
        }
        else
        {
            cout << "Largest Book ID: "
                 << result->bookID << " - "
                 << result->title << endl;
        }
    }

    // Destructor
    ~BinarySearchTree()
    {
        Clear(root);
    }
};

// Step 3: Main Function
int main()
{
    BinarySearchTree library;

    int choice, id;
    string title;

    do
    {
        cout << "\n===== LIBRARY BOOK SEARCH SYSTEM =====\n";
        cout << "1. Insert a New Book\n";
        cout << "2. Search Book by ID\n";
        cout << "3. Display Books in Ascending Order\n";
        cout << "4. Display Preorder Traversal\n";
        cout << "5. Display Postorder Traversal\n";
        cout << "6. Find Smallest Book ID\n";
        cout << "7. Find Largest Book ID\n";
        cout << "8. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Book ID: ";
                cin >> id;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter Book Title: ";
                getline(cin, title);

                library.Insert(id, title);
                break;

            case 2:
                cout << "Enter Book ID to search: ";
                cin >> id;

                library.Search(id);
                break;

            case 3:
                library.InOrder();
                break;

            case 4:
                library.PreOrder();
                break;

            case 5:
                library.PostOrder();
                break;

            case 6:
                library.FindMinimum();
                break;

            case 7:
                library.FindMaximum();
                break;

            case 8:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}

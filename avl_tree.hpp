#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Post {
    public:
    string content;
    int timestamp;
    Post() { content = ""; timestamp = 0; }
    Post(string c, int t) {content = c; timestamp = t;}
};

// AVLTree Implementation
class AVLNode {
    public:
    Post post;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Post p) {
        post = p;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class AVLTree {
public:
    AVLNode* root;
    int getHeight(AVLNode* node) {
        if (node) return node->height;
        return 0;
    }
    void updateHeight(AVLNode* node) {
        if (node) node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }
    int getBalance(AVLNode* node) {
        if (node) return getHeight(node->left) - getHeight(node->right);
        return 0;
    }

    // Right rotation
    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);

        return x;
    }

    // Left rotation
    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    AVLNode* insertNode(AVLNode* node, Post post) {
        // Standard BST insertion
        if (node == NULL) return new AVLNode(post);
        if (post.timestamp < node->post.timestamp) node->left = insertNode(node->left, post);
        else node->right = insertNode(node->right, post);

        updateHeight(node);

        int balance = getBalance(node);
        // Left Left
        if (balance > 1 && post.timestamp < node->left->post.timestamp) return rotateRight(node);

        // Right Right
        if (balance < -1 && post.timestamp >= node->right->post.timestamp) return rotateLeft(node);

        // Left Right Case
        if (balance > 1 && post.timestamp >= node->left->post.timestamp) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Right Left Case
        if (balance < -1 && post.timestamp < node->right->post.timestamp) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // In-order traversal to collect posts (sorted by timestamp)
    void inOrderTraversal(AVLNode* node, vector<Post>& posts) {
        if (node == NULL) return;

        inOrderTraversal(node->left, posts);
        posts.push_back(node->post);
        inOrderTraversal(node->right, posts);
    }

    AVLTree() {root = nullptr;}
    void insert(Post post) {root = insertNode(root, post);}

    // Get all posts
    vector<Post> getAllPosts() {
        vector<Post> posts;
        inOrderTraversal(root, posts);
        return posts;
    }

    // Get N most recent posts
    vector<Post> getRecentPosts(int n) {
        vector<Post> allPosts = getAllPosts();
        if (n == -1) {
            reverse(allPosts.begin(), allPosts.end());
            return allPosts;
        }
        vector<Post> recentPosts;
        int start = max(0, (int)allPosts.size() - n);
        for (int i = allPosts.size() - 1; i >= start; i--) {
            recentPosts.push_back(allPosts[i]);
        }
        return recentPosts;
    }
};


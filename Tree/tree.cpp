#include "common.h"
#include "tree.h"
#include <iostream>
using namespace std;
static TreeNode* root = nullptr;

void buildGridTree() {
    root = new TreeNode;
    root->name = "Plant";

    TreeNode* sub0 = new TreeNode;
    sub0->name = "Substation 0";
    TreeNode* sub1 = new TreeNode;
    sub1->name = "Substation 1";

    root->children.push_back(sub0);
    root->children.push_back(sub1);

    for (int i = 0; i < areaCount; i++) {
        TreeNode* node = new TreeNode;
        node->name = areas[i].name;

        if (areas[i].substation == 0) {
            sub0->children.push_back(node);
        } else {
            sub1->children.push_back(node);
        }
    }
}
void showGridTree() {
    if (root == nullptr) {
        cout << "Tree is empty. Build it first." << endl;
        return;
    }

    cout << root->name << endl;

    for (int i = 0; i < (int)root->children.size(); i++) {
        TreeNode* sub = root->children[i];
        cout << "  |-- " << sub->name << endl;

        for (int j = 0; j < (int)sub->children.size(); j++) {
            TreeNode* area = sub->children[j];
            cout << "       |-- " << area->name << endl;
        }
    }
}
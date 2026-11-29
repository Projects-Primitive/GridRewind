#ifndef TREE_H
#define TREE_H

#include <string>
#include <vector>
using namespace std;

struct TreeNode {
    string name;
    vector<TreeNode*> children;
};

void buildGridTree();
void showGridTree();

#endif
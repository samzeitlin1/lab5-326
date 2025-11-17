#ifndef BSTCHECKER_H
#define BSTCHECKER_H

// TODO: Include any needed header files
#include "BSTNode.h"
#include <set>
using namespace std;

class BSTChecker {
public:
   // TODO: Add any desired utility functions
    
    static BSTNode* PreorderCheck(BSTNode* currentNode, long long minVal, long long maxVal,set<BSTNode*>& visitedNodes) {
          
          // Base case: A null child is always valid.
          if (currentNode == nullptr) {
             return nullptr;
          }

         

          // Check for child-related problems
          // If this node's address is already in the set, we've been here before.
          if (visitedNodes.count(currentNode)) {
             return currentNode; // Problem: Visited more than once
          }
          // Add the current node's pointer to the set.
          visitedNodes.insert(currentNode);

          // Check for key-related problems.
          // The key must be strictly within the (minVal, maxVal) range.
          if (currentNode->key <= minVal || currentNode->key >= maxVal) {
             return currentNode; // Problem: Key is out of valid range
          }

          
          
          // The left child's valid range is (minVal, currentNode->key).
          BSTNode* leftProblem = PreorderCheck(currentNode->left,
                                               minVal,
                                               currentNode->key,
                                               visitedNodes);
          if (leftProblem) {
             // A problem was found. Stop immediately and return the bad node.
             return leftProblem;
          }

          
          
          // The right child's valid range is (currentNode->key, maxVal).
          BSTNode* rightProblem = PreorderCheck(currentNode->right,
                                                currentNode->key,
                                                maxVal,
                                                visitedNodes);
          if (rightProblem) {
             // A problem was found. Stop immediately and return the bad node.
             return rightProblem;
          }

          // No problems were found at this node or in its subtrees.
          return nullptr;
       }
   // CheckBSTValidty() determines if the tree is a valid BST. If so, nullptr
   // is returned. If not, the first (in preorder traversal) node in violation
   // of BST requirements is returned. Such a node will be one of the following:
   // - A node in the left subtree of an ancestor with a lesser or equal key
   // - A node in the right subtree of an ancestor with a greater or equal key
   // - A node that is encountered more than once during traversal
   static BSTNode* CheckBSTValidity(BSTNode* rootNode) {
       // TODO: Type your code here (remove placeholer line below)
       // This set will store the memory addresses of nodes we have visited.
       set<BSTNode*> visitedNodes;
             
       // Start the recursive check from the root.
       // The root's key can be anything within the range of a long long.
       return PreorderCheck(rootNode, LLONG_MIN, LLONG_MAX, visitedNodes);
   }
};

#endif

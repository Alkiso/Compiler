/**
 * Root - Abstract presentation of a root node
 */
#ifndef ROOTNODE_H
#define ROOTNODE_H

#include <vector>
#include "ClassNode.hpp"
#include "ASTVisitor.hpp"

class Root : public ASTNode { // Pointer to the root of the AST.
public:
    Root(ClassNode* expr) { add_class(expr); }

    void add_class(ClassNode* expr) { classes_.push_back(expr); }

    const std::vector<ClassNode*> expr() const { return classes_; }

    void accept(ASTVisitor& visitor) override { visitor.visit(*this); }

private:
    std::vector<ClassNode*> classes_;
};

#endif

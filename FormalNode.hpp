/**
 * FormalNode - Abstract presentation of a formal node
 */
#ifndef FORMALNODE_H
#define FORMALNODE_H

#include <iostream>
#include "ASTVisitor.hpp"
#include "ASTNode.hpp"

#include <string>

class ASTNode;

class FormalNode : public ASTNode {
public:
    FormalNode(const std::string& id, Type type, VSOP::location l) : ASTNode(type, l), id_(id), type_(type) {}

    const std::string& id() const { return id_; }
    Type type() const { return type_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }
    
private:
    std::string id_;
    Type type_;
};

#endif

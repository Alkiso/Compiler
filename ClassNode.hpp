/**
 * ClassNode - Abstract presentation of a class node
 */
#ifndef  CLASSNODE_H
#define  CLASSNODE_H

#include "ASTNode.hpp"
#include "ASTVisitor.hpp"
#include "location.hh"

class ClassBodyNode;

class ClassNode : public ASTNode {
public:
    ClassNode(const std::string& id, const std::string& parent, ClassBodyNode* body, VSOP::location l) : ASTNode(l), id_(id), parent_(parent), body_(body) {}
    
    const std::string& id() const { return id_; }
    const std::string& parent() const { return parent_; }
    ClassBodyNode* body() const { return body_; }
    //VSOP::position getPosition() const { return location_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }
    
private:
    std::string id_;
    std::string parent_;
    ClassBodyNode* body_ = nullptr;
};

#endif

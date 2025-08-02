/**
 * MethodNode - Abstract presentation of a method node
 */
#ifndef METHODNODE_H
#define METHODNODE_H

#include <iostream>
#include "ASTVisitor.hpp"

#include <string>

class ASTNode;
class ExpressionNode;
class FormalNode;

class MethodNode : public ASTNode {
public:
    MethodNode(const std::string& id, std::vector<FormalNode*>* formals, Type type, std::vector<ExpressionNode*>* body, VSOP::location l) : 
        ASTNode(type, l), id_(id), formals_(formals), return_type_(type), body_(body) {}
    
    const std::string& id() const { return id_; }
    std::vector<FormalNode*>* formals() const { return formals_; }
    std::vector<ExpressionNode*>* body() const { return body_; }
    Type return_type() const { return return_type_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }
    
private:
    std::string id_;
    std::vector<FormalNode*>* formals_ = nullptr;
    Type return_type_;
    std::vector<ExpressionNode*>* body_ = nullptr;
};

#endif

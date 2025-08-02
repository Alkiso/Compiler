/**
 * FieldNode - Abstract presentation of a field node
 */
#ifndef FIELDNODE_H
#define FIELDNODE_H

#include <iostream>
#include "ASTVisitor.hpp"
#include "ASTNode.hpp"

#include <string>

class ASTNode;
class ExpressionNode;

class FieldNode : public ASTNode {
public:
    FieldNode(const std::string& id, Type type, VSOP::location l) : ASTNode(type, l), id_(id), type_(type) {}
    FieldNode(const std::string& id, Type type, ExpressionNode *exp, VSOP::location l) : ASTNode(type, l), id_(id), type_(type), exp_(exp) {}
    FieldNode(const std::string& id, Type type, std::vector<ExpressionNode*>* body, VSOP::location l) : ASTNode(type, l), id_(id), type_(type), body_(body) {}

    const std::string& id() const { return id_; }
    Type type() const { return type_; }
    ExpressionNode* exp() const { return exp_; }
    std::vector<ExpressionNode*>* body() const { return body_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }
    
private:
    std::string id_;
    Type type_;
    ExpressionNode *exp_ = nullptr;
    std::vector<ExpressionNode*>* body_ = nullptr;
};

#endif

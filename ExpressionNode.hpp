/**
 * ExpressionNode - Abstract presentation of an expression node
 */
#ifndef EXPRESSIONNODE_H
#define EXPRESSIONNODE_H

#include <iostream>
#include "ASTVisitor.hpp"
#include "ASTNode.hpp"

class ASTNode;

class ExpressionNode : public ASTNode {
public:
    ExpressionNode(Type type) : ASTNode(type), type_(type) {}
    ExpressionNode(Type type, VSOP::location l) : ASTNode(type, l), type_(type) {}
    ExpressionNode(Type type, const std::string& value, VSOP::location l) : ASTNode(type, l), type_(type), value_(value) {}

    //Type getType() const { return type_; }
    std::string getValueExp() const { return value_; }

    /**
     * Accept the visit of the visitor
     * @param visitor the visitor
     */
    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    Type type_;
    std::string value_;
};

#endif

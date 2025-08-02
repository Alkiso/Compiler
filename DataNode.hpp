/**
 * DataNode - presentation of a data node
 */
#ifndef DATANODE_H
#define DATANODE_H

#include "ExpressionNode.hpp"
#include <vector>

class DataNode : public ExpressionNode {
public:
    //DataNode(int value) : value_int(value), type_(Int) {}
    //DataNode(bool value) : value_bool(value), type_(Bool) {}
    //DataNode(const std::string& value) : ExpressionNode(value), value_str(value), type_(Str) {}
    DataNode(Type type, const std::string& value, VSOP::location l) : ExpressionNode(type, value, l), value_(value), type_(type) {}

    //Type getType() const { return type_; }
    //void setType(Type t) { std::cout << "t" << std::endl; type_ = t; }
    //int getInt() const { return value_int; }
    //bool getBool() const { return value_bool; }
    std::string getValue() const { return value_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    //int value_int;
    //bool value_bool;
    std::string value_;
    Type type_;
};

class BinaryOpNode : public ExpressionNode {
public:
    BinaryOpNode(ExpressionNode *lhs, ExpressionNode *rhs, std::string op, VSOP::location l) : ExpressionNode((op == "=" || op == "<" || op == "<=" || op == "and") ? Type::BOOL : lhs->getType(), l), lhs_(lhs), rhs_(rhs), op_(op) {}
    
    ExpressionNode *getLeft() { return lhs_; }
    ExpressionNode *getRight() { return rhs_; }
    const std::string& op() const { return op_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    ExpressionNode *lhs_ = nullptr;
    ExpressionNode *rhs_ = nullptr;
    std::string op_;
};

class UnOpNode : public ExpressionNode {
public:
    UnOpNode(const std::string& id, ExpressionNode *exp, VSOP::location l) : ExpressionNode((id == "isnull" || id == "not") ? Type::BOOL : exp->getType(), l), id_(id), exp_(exp) {}
    
    std::string id() const { return id_; }
    ExpressionNode *getExp() { return exp_; }
    
    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    std::string id_;
    ExpressionNode *exp_ = nullptr;
};

class CallNode : public ExpressionNode {
public:
    CallNode(Type self_type, const std::string& id, std::vector<ExpressionNode*>* args, VSOP::location l) : ExpressionNode(Type::OBJECT_ID, id, l), self_type_(self_type), id_(id), args_(args) {}
    CallNode(Type type, ExpressionNode *exp, const std::string& id, std::vector<ExpressionNode*>* args, VSOP::location l) : ExpressionNode(type, id, l), exp_(exp), id_(id), args_(args) {}

    Type self() { return self_type_; }
    ExpressionNode *getExp() { return exp_; }
    std::string id() const { return id_; }
    std::vector<ExpressionNode*>* body() const { return args_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    Type self_type_;
    ExpressionNode *exp_ = nullptr;
    std::string id_;
    std::vector<ExpressionNode*>* args_ = nullptr;
};

class AssignNode : public ExpressionNode {
public:
    AssignNode(const std::string& id, ExpressionNode *exp, VSOP::location l) : ExpressionNode(Type(exp->getType(), exp->getValue(), l), l), id_(id), exp_(exp) {}
    
    std::string id() const { return id_; }
    ExpressionNode *getExp() { return exp_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    std::string id_;
    ExpressionNode *exp_ = nullptr;
};

class LetNode : public ExpressionNode {
public:
    LetNode(const std::string& id, Type type, ExpressionNode* exp, VSOP::location l) : ExpressionNode(type, l), id_(id), type_(type), exp_(exp) { /*exp->setType(type);*/ }
    LetNode(const std::string& id, Type type, std::vector<ExpressionNode*>* block, VSOP::location l) : ExpressionNode(type, l), id_(id), type_(type), block_(block) {}
    LetNode(const std::string& id, Type type, std::vector<ExpressionNode*>* block, ExpressionNode* exp, VSOP::location l) : ExpressionNode(type, l), id_(id), type_(type), block_assign_(block), exp_(exp) { /*exp->setType(type);*/ }
    LetNode(const std::string& id, Type type, std::vector<ExpressionNode*>* block_assign, std::vector<ExpressionNode*>* block, VSOP::location l) : ExpressionNode(type, l), id_(id), type_(type), block_assign_(block_assign), block_(block) {}
    LetNode(const std::string& id, Type type, ExpressionNode* exp, std::vector<ExpressionNode*>* block, VSOP::location l) : ExpressionNode(type, l), id_(id), type_(type), exp_(exp), block_(block) { /*exp->setType(type);*/ }
    LetNode(const std::string& id, Type type, ExpressionNode* exp_assign, ExpressionNode* exp, VSOP::location l) : ExpressionNode(type, l), id_(id), type_(type), exp_assign_(exp_assign), exp_(exp) { /*exp->setType(type);*/ }

    std::string id() const { return id_; }
    Type type() const { return type_; }
    ExpressionNode* exp() const { return exp_; }
    ExpressionNode* exp_assign() const { return exp_assign_; }
    std::vector<ExpressionNode*>* body() const { return block_; }
    std::vector<ExpressionNode*>* body_assign() const { return block_assign_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    std::string id_;
    Type type_;
    std::vector<ExpressionNode*>* block_assign_ = nullptr;
    ExpressionNode *exp_assign_ = nullptr;
    ExpressionNode *exp_ = nullptr;
    std::vector<ExpressionNode*>* block_ = nullptr;
};

class NewNode : public ExpressionNode {
public:
    NewNode(Type type, VSOP::location l) : ExpressionNode(type, l), type_(type) {}

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    Type type_;
};

class IfNode : public ExpressionNode {
public:
    IfNode(ExpressionNode *cond_exp, ExpressionNode *then_exp, ExpressionNode *else_exp) : ExpressionNode((else_exp != nullptr) ? Type(else_exp->getType(), else_exp->getValue()) : Type::UNIT), cond_exp_(cond_exp), then_exp_(then_exp), else_exp_(else_exp) { cond_exp->setType(Type::BOOL); }
    IfNode(ExpressionNode *cond_exp, std::vector<ExpressionNode*>* then_block, ExpressionNode *else_exp) : ExpressionNode(Type(else_exp->getType(), else_exp->getValue())), cond_exp_(cond_exp), then_block_(then_block), else_exp_(else_exp) { cond_exp->setType(Type::BOOL); }
    
    IfNode(ExpressionNode *cond_exp, ExpressionNode *then_exp, std::vector<ExpressionNode*>* else_block) : ExpressionNode(Type::BOOL), cond_exp_(cond_exp), then_exp_(then_exp), else_block_(else_block) { cond_exp->setType(Type::BOOL); }
    IfNode(ExpressionNode *cond_exp, std::vector<ExpressionNode*>* then_block, std::vector<ExpressionNode*>* else_block) : ExpressionNode(Type::BOOL), cond_exp_(cond_exp), then_block_(then_block), else_block_(else_block) { cond_exp->setType(Type::BOOL); }
    
    ExpressionNode *getCondExp() { return cond_exp_; }
    ExpressionNode *getThenExp() { return then_exp_; }
    ExpressionNode *getElseExp() { return else_exp_; }

    std::vector<ExpressionNode*> *getThenBlock() { return then_block_; }
    std::vector<ExpressionNode*> *getElseBlock() { return else_block_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    ExpressionNode *cond_exp_ = nullptr;
    ExpressionNode *then_exp_ = nullptr;
    std::vector<ExpressionNode*>* then_block_ = nullptr;
    ExpressionNode *else_exp_ = nullptr;
    std::vector<ExpressionNode*>* else_block_ = nullptr;
};

class WhileNode : public ExpressionNode {
public:
    WhileNode(ExpressionNode *cond_exp, ExpressionNode *body_exp, VSOP::location l) : ExpressionNode(Type::UNIT, l), cond_exp_(cond_exp), body_exp_(body_exp) {}
    WhileNode(ExpressionNode *cond_exp, std::vector<ExpressionNode*>* body, VSOP::location l) : ExpressionNode(Type::UNIT, l), cond_exp_(cond_exp), body_(body) {}
    
    ExpressionNode *getCondExp() { return cond_exp_; }
    ExpressionNode *getBodyExp() { return body_exp_; }
    std::vector<ExpressionNode*> *getBodyBlock() { return body_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    ExpressionNode *cond_exp_ = nullptr;
    ExpressionNode *body_exp_ = nullptr;
    std::vector<ExpressionNode*>* body_ = nullptr;
};

#endif

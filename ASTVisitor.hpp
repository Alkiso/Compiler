/**
 * ASTVisitor - a generic visitor for AST nodes
 */
#ifndef ASTVISITOR_H
#define ASTVISITOR_H

// Forward declaration to avoid circular dependencies
class Root;
class ASTNode;
class ClassNode;
class ClassBodyNode;
class FormalNode;
class FieldNode;
class MethodNode;
class ExpressionNode;
class BinaryOpNode;
class DataNode;
class UnOpNode;
class CallNode;
class AssignNode;
class LetNode;
class NewNode;
class IfNode;
class WhileNode;

class ASTVisitor {
public:
    /**
     * Visit the root of the AST
     * 
     * @param node the root node
     */
    virtual void visit(Root& node) = 0;
    /**
     * Visit a class
     * 
     * @param node the class node
     */
    virtual void visit(ClassNode& node) = 0;
    /**
     * Visit the body of the class node
     * 
     * @param node the body class node
     */
    virtual void visit(ClassBodyNode& node) = 0;
    /**
     * Visit a formal in class
     * 
     * @param node the formal node
     */
    virtual void visit(FormalNode& node) = 0;
    /**
     * Visit a field in class
     * 
     * @param node the field node
     */
    virtual void visit(FieldNode& node) = 0;
    /**
     * Visit a method in class
     * 
     * @param node the method node
     */
    virtual void visit(MethodNode& node) = 0;
    /**
     * Visit an expression
     * 
     * @param node the expression node
     */
    virtual void visit(ExpressionNode& node) = 0;
    /**
     * Visit a binary expression
     * 
     * @param node the binary node
     */
    virtual void visit(BinaryOpNode& node) = 0;
    /**
     * Visit the data expression
     * 
     * @param num the data node
     */
    virtual void visit(DataNode& node) = 0;
    /**
     * Visit an unary expression
     * 
     * @param node the unary node
     */
    virtual void visit(UnOpNode& node) = 0;
    /**
     * Visit the call expression
     * 
     * @param node the call node
     */
    virtual void visit(CallNode& node) = 0;
    /**
     * Visit the assign expression
     * 
     * @param node the assign node
     */
    virtual void visit(AssignNode& node) = 0;
    /**
     * Visit the let expression
     * 
     * @param node the let node
     */
    virtual void visit(LetNode& node) = 0;
    /**
     * Visit the new expression
     * 
     * @param node the new node
     */
    virtual void visit(NewNode& node) = 0;
    /**
     * Visit the if expression
     * 
     * @param node the if node
     */
    virtual void visit(IfNode& node) = 0;
    /**
     * Visit the while expression
     * 
     * @param node the while node
     */
    virtual void visit(WhileNode& node) = 0;
};

#endif

/**
 * ClassBodyNode - Abstract presentation of a class body node
 */
#ifndef CLASSBODYNODE_H
#define CLASSBODYNODE_H

#include <vector>

class ASTNode;
class MethodNode;
class FieldNode;
class FormalNode;

class ClassBodyNode : public ASTNode {
public:
    ClassBodyNode(FieldNode* field, VSOP::location l) : ASTNode(l) { add_field(field); }
    ClassBodyNode(MethodNode* method, VSOP::location l) : ASTNode(l) { add_method(method); }
    
    void add_field(FieldNode* field) { fields_.push_back(field); }
    void add_method(MethodNode* method) { methods_.push_back(method); }
    
    std::vector<FieldNode*> fields() const { return fields_; }
    std::vector<MethodNode*> methods() const { return methods_; }

    void accept(ASTVisitor &visitor) override { visitor.visit(*this); }

private:
    std::vector<FieldNode*> fields_;
    std::vector<MethodNode*> methods_;
};

#endif

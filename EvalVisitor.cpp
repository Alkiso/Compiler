/**
 * EvalVisitor - presentation of the evaluation of the visitor node: implementation
 */

#include "EvalVisitor.hpp"
#include <unordered_map>
#include <algorithm>

//std::ostringstream SyntaxAnalysis::output;
std::vector<std::string> SemanticAnalysis::errors;
//std::vector<std::string> SemanticAnalysis::output;

static std::unordered_map<std::string, std::string> classes;
//static std::map<std::string, std::string> fields;
//static std::map<std::string, std::string> methods;
//static std::map<std::string, std::string> formals;

static std::string currentClass;
static std::string currentMethod;
//static std::map<std::string, std::vector<std::string>> classes_;
static std::unordered_map<std::string, std::unordered_map<std::string, Type>> fields;
static std::unordered_map<std::string, std::unordered_map<std::string, Type>> methods;
static std::unordered_map<std::string, std::unordered_map<std::string, std::unordered_map<std::string, Type>>> formals;
static std::unordered_map<std::string, std::unordered_map<std::string, std::unordered_map<std::string, Type>>> lets;

void SemanticAnalysis::FirstPassVisitor::visit(Root &node) {
    std::vector<ClassNode*> children = node.expr();

    vectorIterator(children, *this, false);
}

void SemanticAnalysis::FirstPassVisitor::visit(ClassNode &node) {
    std::string name = node.id();
    std::string parent = node.parent();

    //class_nodes[name] = node;


    //std::string message = "semantic error: class A cannot extend child class C.";
    //VSOP::Parser::location_type loc = VSOP::location();
    //VSOP::Parser::error(loc, message);

    if (name == "Object")
        push_error(node.getLocation(), "semantic error: redefinition of built-in class " + name);

    if (classes.find(name) != classes.end()) {
        //VSOP::Parser::error(node.getLocation(), "semantic error: redefinition of class " + name);
        push_error(node.getLocation(), "semantic error: redefinition of class " + name);
    }
    else
        classes[name] = parent;
}

void SemanticAnalysis::SecondPassVisitor::visit(Root &node) {
    std::vector<ClassNode*> children = node.expr();

    vectorIterator(children, *this, false);
}

void SemanticAnalysis::SecondPassVisitor::visit(ClassNode &node) {
    std::string name = node.id();
    std::string parent = node.parent();  
    std::string tmp = name;
    std::string parentOrigin = parent;
    std::string parentToCompare = "";
    std::string toCompare = parent;

    if (classes.find("Main") == classes.end())
        push_error(node.getLocation(), "semantic error: no definition of Main class");

    // If the key is not found, it returns an iterator equal to classes.end().
    // The parent is not found
    if (parent != "Object" and classes.find(parent) == classes.end())
        push_error(node.getLocation(), "semantic error: Parent class " + parent + " of class " + name + " not defined");
    
    else {
        std::unordered_set<std::string> visited;
        if (detectCycle(name, parent, classes, visited))
            push_error(node.getLocation(), "semantic error: class " + name + " cannot extend child class " + toCompare);
    }
}

void SemanticAnalysis::ThirdPassVisitor::visit(Root &node) {
    std::vector<ClassNode*> children = node.expr();

    vectorIterator(children, *this, false);
}

void SemanticAnalysis::ThirdPassVisitor::visit(ClassNode &node) {
    currentClass = node.id();
    if (node.body() != nullptr)
        node.body()->accept(*this);
}

void SemanticAnalysis::ThirdPassVisitor::visit(ClassBodyNode &node) {
    std::vector<FieldNode*> fields = node.fields();
    std::vector<MethodNode*> methods = node.methods();
  
    vectorIterator(fields, *this, false);
    vectorIterator(methods, *this, false);
}

void SemanticAnalysis::ThirdPassVisitor::visit(MethodNode &node) { 
    std::vector<FormalNode*>* formals = node.formals();
    //std::cout << "method" << std::endl;
    //std::vector<ExpressionNode*>* body = node.body();
    std::string id = node.id();
    Type type = node.return_type();

    currentMethod = id;

    if (currentClass == "Main" && id == "main" && node.getType() != Type::INT32)
        push_error(node.getLocation(), "semantic error: Main.main() should return int32");

    if (methods[currentClass].count(node.id()) == 1) {
        push_error(node.getLocation(), "semantic error: redefinition of method " + node.id());
    }
    else
        methods[currentClass][id] = type;

    if (formals != nullptr)
        vectorIterator(formals, *this, false);
}

void SemanticAnalysis::ThirdPassVisitor::visit(FieldNode &node) {
    //ExpressionNode* exp = node.exp();
    //std::vector<ExpressionNode*>* body = node.body();
    std::string id = node.id();
    std::string type = node.toString();
    //std::cout << "field" << std::endl;

    if (node.getType() == Type::CLASS && classes.find(type) == classes.end()) {
        push_error(node.getLocation(), "semantic error: unknown type " + type);
    }

    if (fields[currentClass].count(node.id()) == 1) {
        push_error(node.getLocation(), "semantic error: redefinition of field " + node.id());
    }
    else
        fields[currentClass][id] = node.getType();
}

void SemanticAnalysis::ThirdPassVisitor::visit(FormalNode &node) {
    //ExpressionNode* exp = node.exp();
    //std::vector<ExpressionNode*>* body = node.body();
    std::string id = node.id();
    Type type = node.type();
    std::string parent;
    Type method;

    if (currentClass == "Main" && currentMethod == "main")
        push_error(node.getLocation(), "semantic error: Main.main() should have no arguments");

    if (formals[currentClass][currentMethod].count(node.id()) == 1) {
        push_error(node.getLocation(), "semantic error: redefinition of formal " + node.id());
    }
    // Deals with overriding error
    else {
        auto it = classes.find(currentClass);
        if (it != classes.end())
            parent = it->second;
        if (parent != "Object" && it != classes.end()) {
            // Parent found
            //std::cout << "PARENT: " << parent << std::endl;
            auto it3 = methods[parent].find(currentMethod);
            //if (it3 != methods[parent].end())
                //method = it3->second;
            //std::cout << "METHOD: " << currentMethod << std::endl;
            // Method found and formal not found in method or types do not match
            auto it2 = formals[parent][currentMethod].find(id);
            if (it3 != methods[parent].end() && (it2 == formals[parent][currentMethod].end() || (it2->second).getType() != type.getType()))
                push_error(node.getLocation(), "semantic error: overriding method " + currentMethod + " with different type");
            else
                formals[currentClass][currentMethod][id] = type;
        }
        else
            formals[currentClass][currentMethod][id] = type;
    }
    //std::cout << "----formal------:" << type.getType() << std::endl;
}

void SemanticAnalysis::FourthPassVisitor::visit(Root &node) {
    std::vector<ClassNode*> children = node.expr();

    std::cout << "[";
    vectorIterator(children, *this, true);
    std::cout << "]" << std::endl;
}

void SemanticAnalysis::FourthPassVisitor::visit(ClassNode &node) {
    currentClass = node.id();
    std::cout << "Class(" << node.id() << ", " << node.parent() << ", ";

    // class Main has no main method
    if (currentClass == "Main" && methods[currentClass].count("main") == 0)
        push_error(node.getLocation(), "semantic error: class Main has no main method");

    if (node.body() != nullptr)
        node.body()->accept(*this);
    else
        std::cout << "[], []";

    std::cout << ")";
}

void SemanticAnalysis::FourthPassVisitor::visit(ClassBodyNode &node) {
    std::vector<FieldNode*> fields = node.fields();
    std::vector<MethodNode*> methods = node.methods();
  
    std::cout << "[";
    vectorIterator(fields, *this, true);
    std::cout << "]" << ", " << "[";

    vectorIterator(methods, *this, true);
    std::cout << "]";
}

void SemanticAnalysis::FourthPassVisitor::visit(MethodNode &node) { 
    std::vector<FormalNode*>* formals = node.formals();
    std::vector<ExpressionNode*>* body = node.body();

    std::cout << "Method(" << node.id() << ", ";
    std::string id = node.id();
    currentMethod = node.id();

    std::string name = currentClass;
    std::string parent = classes[name];
    std::string tmp = name;

    std::cout << "[";
    if (formals != nullptr)
        vectorIterator(formals, *this, true);
    std::cout << "]" << ", " << node.toString() << ", ";
        
    std::cout << "[";
    if (body != nullptr) {
        //field-after-method
        auto field = fields[currentClass].find(getBlockType(body)->getValue());
        if (field != fields[currentClass].end()) {
            getBlockType(body)->setType(field->second);
            //node.setType(field->second);
        }

        vectorIterator(body, *this, true);

        if (getBlockType(body)->getValue() != "self" && getBlockType(body)->getType() == Type::CLASS) {

            // it will contain (classChild, classParent)
            name = getBlockType(body)->toString();
            tmp = name;
            auto it = classes.find(name); //classes[i] == parent ? Returns an iterator over i

            if(it == classes.end())
                push_error(node.getLocation(), "semantic error: cannot find " + node.id()
                + ", in type " + name);
           
            //From a class name, iterate over all the parents
            while (it != classes.end() && it->second != "Object") {
                tmp = it->second;
                parent = classes[tmp];
                it = classes.find(tmp);
            }

            /*if (tmp != node.toString())
                push_error(node.getLocation(), "semantic error: expected type " + node.toString()
                + ", but found type " + tmp); TO FIX*/
        }
            
        else {
            if (getBlockType(body)->toString() != node.toString()) {
                push_error(node.getLocation(), "semantic error: expected type " + node.toString()
                + ", but found type " + getBlockType(body)->toString());
            }
        }
    }

    auto it = classes.find(parent); //classes[i] == parent ? Returns an iterator over i
    //From a class name, iterate over all the parents
    while (parent != "Object" && it->second != "Object" && it != classes.end()) {
        tmp = it->second;
        parent = classes[tmp];
        it = classes.find(tmp);

        auto it2 = methods[tmp].find(id);
        if (it2 != methods[tmp].end() && node.getType() != (it2->second).getType()) {
            push_error(node.getLocation(), "semantic error: invalid override of method " + currentMethod);
            break;
        }
    }

    std::cout << "] : " << getBlockType(body)->toString() << ")";
}

void SemanticAnalysis::FourthPassVisitor::visit(FieldNode &node) {
    ExpressionNode* exp = node.exp();
    std::vector<ExpressionNode*>* body = node.body();

    std::cout << "Field(" << node.id() << ", " << node.toString();

    std::string name = currentClass;
    std::string parent = classes[name];
    std::string tmp = name;
    std::string id = node.id();

    // it will contain (classChild, classParent)
    auto it = classes.find(name); //classes[i] == parent ? Returns an iterator over i
    
    //From a class name, iterate over all the parents
    while (it->first != "Object" && it != classes.end()) {
        auto it2 = fields[parent].find(id);

        //std::cout << "\n class:" << "(" << tmp << " , " << parent << ")" << std::endl;
        //if (it2 != fields[parent].end())
            //std::cout << "\n field:" << "(" << it2->first + " , " << it->second << ")" << std::endl;

        if (it2 != fields[parent].end()) {
            push_error(node.getLocation(), "semantic error: redefinition of field " + node.id());
            break;
        }

        tmp = it->second;
        parent = classes[tmp];
        it = classes.find(tmp);
    }

    if (body != nullptr) {
        std::cout << ", [";
        vectorIterator(body, *this, true);
        std::cout << "] : " << node.toString();
        if (getBlockType(body)->toString() != node.toString()) {
            push_error(node.getLocation(), "semantic error: expected type " + node.toString()
                + ", but found type " + getBlockType(body)->toString());
        }
    }
    if (exp != nullptr) {
        std::cout << ", ";
        exp->accept(*this);
        if (exp->toString() != node.toString()) {
            push_error(node.getLocation(), "semantic error: expected type " + node.toString()
                + ", but found type " + exp->toString());
        }

        // Check wrong exp in initializer: should not have field neither method
        if (auto binary = dynamic_cast<BinaryOpNode*>(exp)) {
            std::string name;
            std::string tmp;
            std::string parent;

            name = currentClass;
            tmp = name;
            auto it = classes.find(name);
           
            //From a class name, iterate over all the parents
            while (it != classes.end() && tmp != "Object") {
                //std::cout << "--------" << binary->getRight()->getValue() << std::endl;
                if (fields[tmp].find(binary->getLeft()->getValueExp()) != fields[tmp].end()
                    || fields[tmp].find(binary->getRight()->getValueExp()) != fields[tmp].end())
                    push_error(node.getLocation(), "semantic error: cannot use class fields in field initializers");

                if (methods[tmp].find(binary->getLeft()->getValueExp()) != methods[tmp].end()
                    || methods[tmp].find(binary->getRight()->getValueExp()) != methods[tmp].end())
                    push_error(node.getLocation(), "semantic error: cannot use self in field initializer");

                //if (binary)

                tmp = it->second;
                parent = classes[tmp];
                if (parent == "")
                    break;
                it = classes.find(tmp);
            }
        }
    }
    std::cout << ")";
}

void SemanticAnalysis::FourthPassVisitor::visit(BinaryOpNode &node) {
    std::string op = node.op();
    std::cout << "BinOp(" << node.op() << ", ";
    node.getLeft()->accept(*this);
    std::cout << ", ";
    node.getRight()->accept(*this);
    std::cout << ")";

    if (node.getLeft()->toString() != node.getRight()->toString())
        //&& (op != "=" && op != "<" && op != "<=" && op != "and"))
        push_error(node.getLocation(), "semantic error: binary operation with different types");
    //else
        //node.setType(node.getLeft()->getType());
    std::cout << " : " << node.toString();
}

void SemanticAnalysis::FourthPassVisitor::visit(DataNode &node) {
    //Set the type according to its definition in formal
    /*if (node.toString() == "Object") {
        auto it = formals[currentClass][currentMethod].find(node.getValue());
        if (it != formals[currentClass][currentMethod].end())
            node.setType(it->second);
    }*/

    std::cout << node.getValue() << " : " << node.toString(); 
}

void SemanticAnalysis::FourthPassVisitor::visit(UnOpNode &node) { 
    std::cout << "UnOp(" << node.id() << ", ";
    //if (node.id() == "isnull" || node.id() == "not")
       // node.getExp()->setType(Type(Type::BOOL, node.getValue())); //to change later
    
    node.getExp()->accept(*this);

    if (node.id() == "isnull" && node.getExp()->getType() != Type::CLASS)
        push_error(node.getLocation(), "semantic error: expected type Object, but found type " + node.getExp()->toString());

    if (node.id() == "not" && node.getExp()->getType() != Type::BOOL)
        push_error(node.getLocation(), "semantic error: expected type bool, but found type " + node.getExp()->toString());

    if (node.id() == "minus" && node.getExp()->getType() != Type::INT32)
        push_error(node.getLocation(), "semantic error: expected type int32, but found type " + node.getExp()->toString());
    
    std::cout << ") : " << node.toString();
}

void SemanticAnalysis::FourthPassVisitor::visit(CallNode &node) { 
    std::vector<ExpressionNode*>* body = node.body();
    ExpressionNode* exp = node.getExp();

    std::cout << "Call(";
    if (exp == nullptr) {
        auto it = methods[currentClass].find(node.id());
        if (it != methods[currentClass].end())
            node.setType(it->second);
        else {
            std::string parent = "Object";

            auto it2 = classes.find(currentClass); //to change later (boucle)
            if (it2 != classes.end())
                parent = it2->second;
            if (parent != "Object" && it2 != classes.end()) {
                it = methods[parent].find(node.id());
                if (it != methods[parent].end())
                    node.setType(it->second);
                else
                    push_error(node.getLocation(), "semantic error: class " + currentClass + " has no method named " + node.id());
            }
        }

        std::cout << "self" << " : " << node.self().getValue();
    }
    else {


        //if (node.id() != "print") {
            auto it = methods[exp->getValue()].find(node.id());
            if (it != methods[exp->getValue()].end())
                node.setType(it->second);
            
            else {
                std::string parent = "Object";
                auto it2 = classes.find(exp->getValue()); //to change later
                if (it2 != classes.end())
                    parent = it2->second;
                if (it2 != classes.end() && parent != "Object") {
                    it = methods[parent].find(node.id());
                    if (it != methods[parent].end())
                        node.setType(it->second);
                }
                
                else {
                    // All classes have been checked and no method has been found.
                    if (exp->getType() == Type::CLASS)
                        push_error(node.getLocation(), "semantic error: class " + exp->getValue() + " has no method named " + node.id());
                }
            }
        //}

        //node.setType(Type::OBJECT_ID);
        exp->accept(*this);
    }
            
    std::cout << ", " << node.id();

    std::cout << ", [";
    if (body != nullptr) {
        vectorIterator(body, *this, true);

        //if (exp != nullptr) {
            std::string name;
            std::string tmp;
            std::string parent;

            if (exp != nullptr)
                name = exp->getValue();
            else
                name = currentClass;

            //name = exp->getValue();
            tmp = name;
            auto it = classes.find(name);
           
            //From a class name, iterate over all the parents
            while (it != classes.end() && tmp != "Object") {
                //auto it2 = formals[exp->getValue()].find(node.id());
                auto it2 = formals[tmp].find(node.id());
                auto& args = it2->second;
                if (it2 != formals[tmp].end() && args.size() > 0) {
            
                    // Extract types of args
                    //std::vector<Type> desiredTypes = {Type::UNIT, Type::BOOL, Type::INT32, Type::STRING, Type::OBJECT_ID, Type::CLASS};
                    std::vector<Type> extractedTypes;
                    for (auto it = args.begin(); it != args.end(); ++it)
                        extractedTypes.push_back(it->second);


                    if (body->size() != args.size())
                        push_error(node.getLocation(), "semantic error: method " + node.id() + " of class " + exp->getValue() + " expects " + std::to_string(args.size()) + " arguments, but " + std::to_string(body->size()) + " were provided");
                    else {
                        // See if one arg is the expected type declared in the corresponding method
                        int i = 0;
                        for (auto exp : *body) {
                            //Type::BaseType arg_type = formals[exp->getValue()][node.id()][i].getType();
                            //std::string arg = formals[exp->getValue()][node.id()][i].toString();
                            Type t = extractedTypes.back();
                            if (exp->getType() != t.getType())
                                push_error(exp->getLocation(), "semantic error: expected type " + extractedTypes[i].toString() + ", but found type " + exp->toString());
                
                            extractedTypes.erase(extractedTypes.end());
                        }
                    }
                }
                tmp = it->second;
                parent = classes[tmp];
                if (parent == "")
                    break;
                it = classes.find(tmp);
            }
        //}
    }
    std::cout << "]) : " << node.toString();

}

void SemanticAnalysis::FourthPassVisitor::visit(AssignNode &node) {
    std::cout << "Assign(" << node.id() << ", ";
    node.getExp()->accept(*this);

    // Look whether the exp is declared in a field, format or let
    if (fields[currentClass].find(node.id()) == fields[currentClass].end()
        && formals[currentClass][currentMethod].find(node.id()) == formals[currentClass][currentMethod].end()
        && lets[currentClass][currentMethod].find(node.id()) == lets[currentClass][currentMethod].end()) {
        push_error(node.getLocation(), "semantic error: use of unbound variable " + node.id());
    }
    std::cout << ")" << " : " << node.toString(); 
}

void SemanticAnalysis::FourthPassVisitor::visit(LetNode &node) { 
    std::vector<ExpressionNode*>* body = node.body();
    std::vector<ExpressionNode*>* body_assign = node.body_assign();
    std::cout << "Let(" << node.id() << ", " << node.toString();

    lets[currentClass][currentMethod][node.id()] = node.getType();

    /*if (node.toString() == "object") {
        auto it = formals[currentClass][currentMethod].find(node.getValue());
        if (it != formals[currentClass][currentMethod].end())
            node.setType(it->second);
    }*/

    if (body_assign != nullptr) {
        if (getBlockType(body_assign)->toString() != node.toString()) {
            push_error(node.getLocation(), "semantic error: expected type " + node.toString()
                + ", but found type " + getBlockType(body_assign)->toString());
        }
        std::cout << ", [";
        vectorIterator(body_assign, *this, true);
        std::cout << "]";
    }

    if (node.exp_assign() != nullptr) {
        std::cout << ", ";
        
        node.exp_assign()->setType(Type(node.getType(), node.getValue()));
        node.exp_assign()->accept(*this);
    }

    if (node.exp() != nullptr) {
        if (node.getType() == Type::CLASS && classes.find(node.toString()) == classes.end())
            push_error(node.getLocation(), "semantic error: use of undefined type " + node.toString());
        std::cout << ", ";
        node.exp()->accept(*this);
        node.setType(Type(node.exp()->getType(), node.exp()->getValue()));
    }

    if (body != nullptr) {
        node.setType(getBlockType(body)->getType());
        if (getBlockType(body)->toString() != node.toString()) {
            push_error(node.getLocation(), "semantic error: expected type " + node.toString()
                + ", but found type " + getBlockType(body)->toString());
        }
        std::cout << ", [";
        vectorIterator(body, *this, true);
        std::cout << "] : " << getBlockType(body)->toString();
    }
    std::cout << ")" << " : " << node.toString();
}

void SemanticAnalysis::FourthPassVisitor::visit(IfNode &node) {
    std::vector<ExpressionNode*>* thenBlock = node.getThenBlock();
    std::vector<ExpressionNode*>* elseBlock = node.getElseBlock();

    std::cout << "If(";
    node.getCondExp()->accept(*this);
    std::cout << ", ";

    if (thenBlock != nullptr) {
        std::cout << "[";
        vectorIterator(thenBlock, *this, true);
        //thenBlock.setType(getBlockType(thenBlock)->getType());
        std::cout << "]" << " : " << getBlockType(thenBlock)->toString();
    }
    else
        node.getThenExp()->accept(*this);

    if (elseBlock != nullptr) {
        std::cout << ", [";
        vectorIterator(elseBlock, *this, true);
        //elseBlock.setType(getBlockType(elseBlock)->getType());
        std::cout << "]" << " : " << getBlockType(elseBlock)->toString();
        node.setType(Type(getBlockType(elseBlock)->getType(), getBlockType(elseBlock)->getValue()));
    }
    else {
        if (node.getElseExp() != nullptr) {
            std::cout << ", ";
            node.getElseExp()->accept(*this);
            /*if (node.getThenExp()->getType() != node.getElseExp()->getType())
                push_error(node.getElseExp()->getLocation(), "semantic error: expected type " 
                + node.getThenExp()->toString() + " but found type " + node.getElseExp()->toString());*/

            node.setType(Type(node.getElseExp()->getType(), node.getElseExp()->getValue()));
        }
    }
    std::cout << ")" << " : " << node.toString();
}

void SemanticAnalysis::FourthPassVisitor::visit(WhileNode &node) { 
    std::cout << "While(";
    node.getCondExp()->accept(*this);
    if (node.getCondExp()->getType() != Type::BOOL) {
        push_error(node.getLocation(), "semantic error: expected type bool, but found type "
        + node.getCondExp()->toString());
    }
        
    std::cout << ", ";
    if (node.getBodyBlock() != nullptr) {
        std::cout << "[";
        vectorIterator(node.getBodyBlock(), *this, true);
        /*if (getBlockType(node.getBodyBlock())->toString() != node.toString()) {
            push_error(node.getLocation(), "semantic error: expected type " + node.toString()
            + ", but found type " + getBlockType(node.getBodyBlock())->toString());
        }*/
        std::cout << "] : " << "bool"; //to change later
    }
    else {
        node.getBodyExp()->accept(*this);
        /*if (node.getBodyExp()->toString() != node.toString()) {
                push_error(node.getLocation(), "semantic error: expected type " + node.toString()
                + ", but found type " + node.getBodyExp()->toString());
        }*/
    }
    std::cout << ")" << " : " << node.toString();
}

void SyntaxAnalysis::EvalVisitor::visit(Root &node) {
    std::vector<ClassNode*> children = node.expr();

    std::cout << "[";
    vectorIterator(children, *this);
    std::cout << "]" << std::endl;
}

void SyntaxAnalysis::EvalVisitor::visit(ClassNode &node) {
    std::cout << "Class(" << node.id() << ", " << node.parent() << ", ";

    if (node.body() != nullptr)
        node.body()->accept(*this);
    else
        std::cout << "[], []";

    std::cout << ")";
}

void SyntaxAnalysis::EvalVisitor::visit(ClassBodyNode &node) {
    std::vector<FieldNode*> fields = node.fields();
    std::vector<MethodNode*> methods = node.methods();
  
    std::cout << "[";
    vectorIterator(fields, *this);
    std::cout << "]" << ", " << "[";

    vectorIterator(methods, *this);
    std::cout << "]";
}

void SyntaxAnalysis::EvalVisitor::visit(MethodNode &node) { 
    std::vector<FormalNode*>* formals = node.formals();
    std::vector<ExpressionNode*>* body = node.body();

    std::cout << "Method(" << node.id() << ", ";

    std::cout << "[";
    if (formals != nullptr)
        vectorIterator(formals, *this);
    std::cout << "]" << ", " << node.toString() << ", ";
        
    std::cout << "[";
    if (body != nullptr) {
        vectorIterator(body, *this);
    }
    std::cout << "])";
}

void SyntaxAnalysis::EvalVisitor::visit(FieldNode &node) {
    ExpressionNode* exp = node.exp();
    std::vector<ExpressionNode*>* body = node.body();

    std::cout << "Field(" << node.id() << ", " << node.toString();

    if (body != nullptr) {
        std::cout << ", [";
        vectorIterator(body, *this);
        std::cout << "]";
    }
    if (exp != nullptr) {
        std::cout << ", ";
        exp->accept(*this);
    }
    std::cout << ")";
}

void SyntaxAnalysis::EvalVisitor::visit(BinaryOpNode &node) {
    std::cout << "BinOp(" << node.op() << ", ";
    node.getLeft()->accept(*this);
    std::cout << ", ";
    node.getRight()->accept(*this);
    std::cout << ")";
}

void SyntaxAnalysis::EvalVisitor::visit(DataNode &node) {
    std::cout << node.getValue();
}

void SyntaxAnalysis::EvalVisitor::visit(UnOpNode &node) { 
    std::cout << "UnOp(" << node.id() << ", ";
    node.getExp()->accept(*this);
    std::cout << ")";
}

void SyntaxAnalysis::EvalVisitor::visit(CallNode &node) { 
    std::vector<ExpressionNode*>* body = node.body();
    ExpressionNode* exp = node.getExp();

    std::cout << "Call(";
    if (exp == nullptr)
        std::cout << "self";
    else
        exp->accept(*this);
            
    std::cout << ", " << node.id();

    std::cout << ", [";
    if (body != nullptr)
        vectorIterator(body, *this);
    std::cout << "])";
}

void SyntaxAnalysis::EvalVisitor::visit(AssignNode &node) {
    std::cout << "Assign(" << node.id() << ", ";
    node.getExp()->accept(*this);
    std::cout << ")";
}

void SyntaxAnalysis::EvalVisitor::visit(LetNode &node) { 
    std::vector<ExpressionNode*>* body = node.body();
    std::vector<ExpressionNode*>* body_assign = node.body_assign();
    std::cout << "Let(" << node.id() << ", " << node.toString();

    if (body_assign != nullptr) {
        std::cout << ", [";
        vectorIterator(body_assign, *this);
        std::cout << "]";
    }

    if (node.exp_assign() != nullptr) {
        std::cout << ", ";
        node.exp_assign()->accept(*this);
    }

    if (node.exp() != nullptr) {
        std::cout << ", ";
        node.exp()->accept(*this);
    }

    if (body != nullptr) {
        std::cout << ", [";
        vectorIterator(body, *this);
        std::cout << "]";
    }
    std::cout << ")";
}

void SyntaxAnalysis::EvalVisitor::visit(IfNode &node) {
    std::vector<ExpressionNode*>* thenBlock = node.getThenBlock();
    std::vector<ExpressionNode*>* elseBlock = node.getElseBlock();

    std::cout << "If(";
    node.getCondExp()->accept(*this);
    std::cout << ", ";

    if (thenBlock != nullptr) {
        std::cout << "[";
        vectorIterator(thenBlock, *this);
        std::cout << "]";
    }
    else
        node.getThenExp()->accept(*this);

    if (elseBlock != nullptr) {
        std::cout << ", [";
        vectorIterator(elseBlock, *this);
        std::cout << "]";
    }
    else {
        if (node.getElseExp() != nullptr) {
            std::cout << ", ";
            node.getElseExp()->accept(*this);
        }
    }
    std::cout << ")";
}

void SyntaxAnalysis::EvalVisitor::visit(WhileNode &node) { 
    std::cout << "While(";
    node.getCondExp()->accept(*this);
    std::cout << ", ";
    if (node.getBodyBlock() != nullptr) {
        std::cout << "[";
        vectorIterator(node.getBodyBlock(), *this);
        std::cout << "]";
    }
    else
        node.getBodyExp()->accept(*this);

    std::cout << ")";
}
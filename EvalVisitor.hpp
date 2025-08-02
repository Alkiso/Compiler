/**
 * EvalVisitor - presentation of the evaluation of the visitor node: signature
 */
#ifndef EVALVISITOR_H
#define EVALVISITOR_H

#include <map>
#include <sstream>
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include "ASTNode.hpp"
#include "Root.hpp"
#include "DataNode.hpp"
#include "FieldNode.hpp"
#include "FormalNode.hpp"
#include "MethodNode.hpp"
#include "ClassNode.hpp"
#include "ClassBodyNode.hpp"
//#include "driver.hpp"
//#include "parser.hpp"

class SyntaxAnalysis {
public:
    SyntaxAnalysis(Root *root) : AST(root) {}

    void analyse() {
        EvalVisitor eval;
        AST->accept(eval);
    }

    //std::string getOutputAST() { return output.str(); }

private:
    Root *AST;

    template <typename T1, typename T2>
    // Iterate over all the nodes in v
    static void vectorIterator(std::vector<T1> v, T2 obj) {
        for (auto it = v.begin(); it != v.end(); ++it) {
            (*it)->accept(obj);
            if (it != v.end()-1)
                std::cout << ", ";
                //output << ",";
        }
    }
    // Iterate over all the nodes in *v
    template <typename T1, typename T2>
    static void vectorIterator(std::vector<T1>* v, T2 obj) {
        for (auto it = v->begin(); it != v->end(); ++it) {
            (*it)->accept(obj);
            if (it != v->end()-1)
                //output << ",";
                std::cout << ", ";
        }
    }

    class EvalVisitor : public ASTVisitor {
    public:
        void visit(Root &node) override;
        void visit(ClassNode &node) override;
        void visit(ClassBodyNode &node) override;
        void visit(MethodNode &node) override;
        void visit(FieldNode &node) override;
        void visit(BinaryOpNode &node) override;
        void visit(DataNode &node) override;
        void visit(UnOpNode &node) override;
        void visit(CallNode &node) override;
        void visit(AssignNode &node) override;
        void visit(LetNode &node) override;
        void visit(IfNode &node) override;
        void visit(WhileNode &node) override;
        void visit(ExpressionNode& node [[maybe_unused]]) override {}
        void visit(NewNode &node) override { std::cout << "New(" << node.toString() << ")"; }
        void visit(FormalNode &node) override { std::cout << node.id() << " : " << node.toString(); }
    };

};

class SemanticAnalysis {
public:
    SemanticAnalysis(Root *root) : AST(root) {}

    int analyse() {
        // First pass: record classes & their parents
        FirstPassVisitor fpv;
        AST->accept(fpv);
        //std::cout << "First pass OK" << std::endl;

        // Second pass: class hierarchy and cycle detection
        SecondPassVisitor spv;
        AST->accept(spv);
        //std::cout << "Second pass OK" << std::endl;

        // Third pass: record types of methods & fields for each class
        ThirdPassVisitor tpv;
        AST->accept(tpv);
        //std::cout << "Third pass OK" << std::endl;

        // Fourth pass: complete typechecking
        FourthPassVisitor fhpv;
        AST->accept(fhpv);
        //std::cout << "Fourth pass OK" << std::endl;

        // Print any errors found
        for (const auto& error : errors)
            std::cerr << error << std::endl;
        
        if (errors.size() > 0)
            return 1;

        return 0;
    }

    //std::vector<std::string> getOutputAST() { return output; }

private:
    Root *AST;
    static std::vector<std::string> errors;

    static void push_error(const VSOP::location &l, const std::string& m) {
        const VSOP::position &pos = l.begin;

        std::ostringstream oss;
        oss << *(pos.filename) << ":" << pos.line << ":" << pos.column << ": " << m << ".";
        std::string result = oss.str();

        errors.push_back(result); 
        
    }

    static bool detectCycle(const std::string& name, const std::string& parent, std::unordered_map<std::string, std::string>& classes, std::unordered_set<std::string>& visited) {
        // Check if this node has already been visited
        if (visited.count(name) > 0) {
            return true;
        }
        visited.insert(name);

        // Check if the parent of this node is already visited
        if (visited.count(parent) > 0) {
            return true;
        }

        auto it = classes.find(parent);
        if (it == classes.end()) {
            // Parent class not found, assume no cycle
            return false;
        }

        std::string grandParent = it->second;
        if (grandParent == "Object") {
            // Reached the top of the hierarchy, assume no cycle
            return false;
        }

        //auto it = classes.find(parent);
        //std::string tmp = it->second;
        //parent = classes[tmp];
        //it = classes.find(tmp);

        // Recursively check the grandparent class
        return detectCycle(parent, grandParent, classes, visited);
    }
    

    template <typename T1, typename T2>
    // Iterate over all the nodes in v (classes, fields, methods)
    static void vectorIterator(std::vector<T1> v, T2 obj, bool print) {
        for (auto it = v.begin(); it != v.end(); ++it) {
            (*it)->accept(obj);
            if (print && it != v.end()-1)
                std::cout << ", ";
        }
    }
    // Iterate over all the nodes in *v (expressions)
    template <typename T1, typename T2>
    static void vectorIterator(std::vector<T1>* v, T2 obj, bool print) {
        for (auto it = v->begin(); it != v->end(); ++it) {
            (*it)->accept(obj);
            if (print && it != v->end()-1)
                std::cout << ", ";

            //if (print && it == v->end()-1 && !dynamic_cast<DataNode*>(*it))
              //  std::cout << " : " << (*it)->toString();
        }
    }
    template <typename T>
    static auto getBlockType(std::vector<T>* v) {
        auto it = v->begin();
        for (it = v->begin(); it != v->end(); ++it) {
            if (it == v->end()-1)
                break;
        }
        return (*it);
    }

    class FirstPassVisitor : public ASTVisitor {
    public:
        void visit(Root &node) override;
        void visit(ClassNode &node) override;
        void visit(ClassBodyNode &node [[maybe_unused]]) override {}
        void visit(MethodNode &node [[maybe_unused]]) override {}
        void visit(FieldNode &node [[maybe_unused]]) override {}
        void visit(BinaryOpNode &node [[maybe_unused]]) override {}
        void visit(DataNode &node [[maybe_unused]]) override {}
        void visit(UnOpNode &node [[maybe_unused]]) override {}
        void visit(CallNode &node [[maybe_unused]]) override {}
        void visit(AssignNode &node [[maybe_unused]]) override {}
        void visit(LetNode &node [[maybe_unused]]) override {}
        void visit(IfNode &node [[maybe_unused]]) override {}
        void visit(WhileNode &node [[maybe_unused]]) override {}
        void visit(ExpressionNode& node [[maybe_unused]]) override {}
        void visit(NewNode &node [[maybe_unused]]) override {}
        void visit(FormalNode &node [[maybe_unused]]) override {}
    };

    class SecondPassVisitor : public ASTVisitor {
    public:
        void visit(Root &node) override;
        void visit(ClassNode &node) override;
        void visit(ClassBodyNode &node [[maybe_unused]]) override {}
        void visit(MethodNode &node [[maybe_unused]]) override {}
        void visit(FieldNode &node [[maybe_unused]]) override {}
        void visit(BinaryOpNode &node [[maybe_unused]]) override {}
        void visit(DataNode &node [[maybe_unused]]) override {}
        void visit(UnOpNode &node [[maybe_unused]]) override {}
        void visit(CallNode &node [[maybe_unused]]) override {}
        void visit(AssignNode &node [[maybe_unused]]) override {}
        void visit(LetNode &node [[maybe_unused]]) override {}
        void visit(IfNode &node [[maybe_unused]]) override {}
        void visit(WhileNode &node [[maybe_unused]]) override {}
        void visit(ExpressionNode& node [[maybe_unused]]) override {}
        void visit(NewNode &node [[maybe_unused]]) override {}
        void visit(FormalNode &node [[maybe_unused]]) override {}
    };

    class ThirdPassVisitor : public ASTVisitor {
    public:
        void visit(Root &node) override;
        void visit(ClassNode &node) override;
        void visit(ClassBodyNode &node) override;
        void visit(MethodNode &node) override;
        void visit(FieldNode &node) override;
        void visit(BinaryOpNode &node [[maybe_unused]]) override {}
        void visit(DataNode &node [[maybe_unused]]) override {}
        void visit(UnOpNode &node [[maybe_unused]]) override {}
        void visit(CallNode &node [[maybe_unused]]) override {}
        void visit(AssignNode &node [[maybe_unused]]) override {}
        void visit(LetNode &node [[maybe_unused]]) override {}
        void visit(IfNode &node [[maybe_unused]]) override {}
        void visit(WhileNode &node [[maybe_unused]]) override {}
        void visit(ExpressionNode& node [[maybe_unused]]) override {}
        void visit(NewNode &node [[maybe_unused]]) override {}
        void visit(FormalNode &node) override;
    };

    class FourthPassVisitor : public ASTVisitor {
    public:
        void visit(Root &node) override;
        void visit(ClassNode &node) override;
        void visit(ClassBodyNode &node) override;
        void visit(MethodNode &node) override;
        void visit(FieldNode &node) override;
        void visit(BinaryOpNode &node) override;
        void visit(DataNode &node) override;
        void visit(UnOpNode &node) override;
        void visit(CallNode &node) override;
        void visit(AssignNode &node) override;
        void visit(LetNode &node) override;
        void visit(IfNode &node) override;
        void visit(WhileNode &node) override;
        void visit(ExpressionNode& node [[maybe_unused]]) override {}
        void visit(NewNode &node) override { std::cout << "New(" << node.toString() << ")" << " : " << node.toString(); }
        void visit(FormalNode &node) override { std::cout << node.id() << " : " << node.toString(); }
    };

};

#endif

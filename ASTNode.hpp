/**
 * ASTNode - Abstract presentation of an AST node
 */
#ifndef ASTNODE_H
#define ASTNODE_H

#include "ASTVisitor.hpp"
#include "location.hh"
//#include "parser.hpp"
//#include "driver.hpp"

#include <string>
#include <iostream>

class Type {
public:
    enum BaseType {
        UNIT,
        BOOL,
        INT32,
        STRING,
        OBJECT_ID,
        CLASS
    };

    Type() {}
    Type(BaseType t) : type(t) {}
    Type(BaseType t, const std::string& v) : type(t), value(v) {}
    Type(BaseType t, VSOP::location l) : type(t), location_(l) {}
    Type(BaseType t, const std::string& v, VSOP::location l) : type(t), value(v), location_(l) {}
    
    BaseType getType() const { return type; }
    const std::string& getValue() const { return value; }
    VSOP::location getLocation() const { return location_; }

    std::string toString() const {
        switch (type) {
            case Type::UNIT:
                return "unit";
            case Type::BOOL:
                return "bool";
            case Type::INT32:
                return "int32";
            case Type::STRING:
                return "string";
            case Type::OBJECT_ID:
                return "Object";
            case Type::CLASS:
                return value;

            default:
                return "unknown";
        }
    }

private:
    BaseType type;
    std::string value;
    VSOP::location location_;
};


class ASTNode {
public:
    ASTNode() {}
    ASTNode(Type type) : type(type.getType()), value(type.getValue()) {}
    ASTNode(VSOP::location l) : location_(l) {}
    ASTNode(Type type, VSOP::location l) : type(type.getType()), value(type.getValue()), location_(l) {}
    ASTNode(Type type, const std::string& value, VSOP::location l) : type(type.getType()), value(value), location_(l) {}
    //destructor
    virtual ~ASTNode() {}
    /**
     * Accept the visit of the visitor
     * @param visitor the visitor
     */
    virtual void accept(ASTVisitor &visitor) = 0;

    Type::BaseType getType() const { return type; }
    std::string getValue() const { return value; }
    VSOP::location getLocation() const { return location_; }

    void setType(Type t) { type = t.getType(); value = t.getValue(); }
    //void setValue(std::string t) { value = t; }
    //void setType(Type::BaseType t) { type = t; }

    std::string toString() const {
        switch (type) {
            case Type::UNIT:
                return "unit";
            case Type::BOOL:
                return "bool";
            case Type::INT32:
                return "int32";
            case Type::STRING:
                return "string";
            case Type::OBJECT_ID:
                return "Object";
            case Type::CLASS:
                return value;

            default:
                return "unknown";
        }
    }

private:
    Type::BaseType type;
    std::string value;
    VSOP::location location_;

};

#endif

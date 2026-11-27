#include <iostream>
#include <vector>
#include <cmath>
#include <cstddef>
#include <string>

class Expression{
    public:
        virtual ~Expression(){
            for(Expression* operand: operands){
                delete operand;
            }
        }
        virtual void add_operand(Expression* expr){
            operands.push_back(expr);
        }
        virtual double eval() const = 0;
    
        protected:
            std::vector<Expression*> operands;

};

class Number : public Expression{
    public:
        explicit Number(double numb) : value(numb) {}    
        void add_operand(Expression* expr) override{
        }

        double eval() const override{
            return value;
        }
    private:
        double value;
};

class Add : public Expression{
    public:
        Add() = default;

        double eval() const override{
            double sum = 0;
            for(Expression* op: operands){
                sum += op->eval();
            }
            return sum;
        }
};

class Sub : public Expression{
    public:
        Sub() = default;

        double eval() const override{
            if(operands.size() == 0) return std::nan(""); 
            if(operands.size() == 1) return -operands[0]->eval();
            double sum = operands[0]->eval();
            for (size_t i = 1; i < operands.size(); ++i) {
                sum -= operands[i]->eval();
            }
            return sum;
        }
};

class Mul : public Expression{
    public:
        Mul() = default;

        double eval() const override{
            double sum = 1;
            for(Expression* op: operands){
                sum *= op->eval();
            }
            return sum;
        }
};

class Div : public Expression{
    public:
        Div() = default;

        double eval() const override{
            if(operands.size() == 0) return std::nan(""); 
            double first = operands[0]->eval();
            if(operands.size() == 1) return (std::abs(first) < 1e-9) ? std::nan("") : 1/first;

            double sum = first;
            for (size_t i = 1; i < operands.size(); ++i) {
                double val = operands[i]->eval(); 
                if(std::abs(val) < 1e-9) return std::nan("");
                sum /= val;
            }
            
            return sum;
        }
};

class Invalid : public Expression{
    public:
        Invalid() = default;
        void add_operand(Expression* expr) override{}
        double eval() const override{
            return std::nan("");
        }
};

int main(){
    std::vector<Expression*> expressions;
    std::vector<int> fold_indices;

    std::string exprLine;
    getline(std::cin, exprLine);
    Expression* ptr;

    for(int i = 0; i < exprLine.length(); i++){
        char ch = exprLine[i];
        switch(ch){
            case ' ':
            case '\t':
                i++;
                break;
            case '(':
                
        }
    }



    return 0;
}
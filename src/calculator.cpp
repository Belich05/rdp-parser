//
// Created by shiot on 11/11/2026.
//
#include <iostream>
#include "calculator.h"
#include <sstream>
#include <stdexcept>
#include <vector>
#include <charconv>
#include <string_view>
#include <optional>
#include "calculator.h"
#include <memory>
#include <cmath>
#include <array>
#include "Operations.h"

namespace{
    double substr(double a, double b)      { return a - b; }
    double add(double a, double b)      { return a + b; }
    double divide(double a, double b)      { return a / b; }
    double multiply(double a, double b)      { return a * b; }
    double power(double a, double b)        { return std::pow(a,b); }

    using BinOp = double (*)(double, double);
    struct OpInfo{

        char symbol;
        BinOp apply;
        int level;
    };
    const std::array<OpInfo, 5> op = {
            OpInfo{'+', add, 0},
            OpInfo{'*', multiply, 0},
            OpInfo{'-', substr, 1},
            OpInfo{'/', divide, 1},
            OpInfo{'^', power, 2}
    };

    inline const OpInfo* findOperatorIfExists(char v){
        for (const auto& item :op){
            if(item.symbol ==v){
                return &item;
            }
        }

        return nullptr;
    }
    double doOperation(double a, const OpInfo* operation, double b){
        return operation->apply(a,b);
    }
    double getOperationLevel(const OpInfo* operation){
        return operation->level;

    }
};



class Expression{
public:
    Expression(){
    };
    virtual double get_res()const =0;
    virtual ~Expression(){};

public:

};

class Number: public Expression {
    const double m_val;
public:
    Number(const std::string& v): m_val{std::stod(v)}{
    }
    Number(const double& v): m_val{v}{
    }
    virtual ~Number(){
        std::cout<< "deleted Number "<< m_val<<std::endl;
    }
    double get_res()const override{
        return m_val;
    }

};
class Operation: public Expression {
    const std::unique_ptr<Expression> left_expr;
    const OpInfo* opr;
    const std::unique_ptr<Expression> right_expr;
public:
    Operation(std::unique_ptr<Expression>l_e, const OpInfo& opr, std::unique_ptr<Expression> r_op) :
            left_expr(std::move(l_e)), opr{&opr}, right_expr(std::move(r_op)) {

    }

    ~Operation() {
        std::cout << "deleted operation " << opr->symbol << std::endl;
    }

    Operation &operator=(const Operation &op) = delete;

    Operation(Operation &op) = delete;


    double get_res() const override {
        if(!opr)
            throw std::runtime_error("non-existnt operand!");

        auto op_result = doOperation(left_expr->get_res(), opr, right_expr->get_res());

        return op_result;

    };

};


std::unique_ptr<Expression> additive(std::vector<std::string_view> &tokens, size_t &i);


std::unique_ptr<Expression> create_num(std::vector<std::string_view> &tokens, size_t &i){
    std::unique_ptr<Expression> exp{};
    if(i<tokens.size() && std::isdigit(tokens[i][0])){
        double val =0;
        auto  [_,er] = std::from_chars(tokens[i].data(), tokens[i].data()+tokens[i].size(), val);
        if(er==std::errc()){
            i++;
            exp = std::make_unique<Number>(val);
            return exp;
        }
        else{
            throw std::runtime_error("number is failed to create!");
        }
    }
    else if(i<tokens.size() && tokens[i][0]=='('){
        i++;
        exp = additive(tokens, i);
        if(i<tokens.size() && tokens[i][0] == ')'){
            i++;
            return exp;
        }
        else{throw std::runtime_error("brace isnt closed!");}

        return exp;
    }
    else{
        throw std::runtime_error("number expected is not digit!");

    }
    return nullptr;
}
std::unique_ptr<Expression> power(std::vector<std::string_view> &tokens, size_t &i){
    std::unique_ptr<Expression> left = create_num(tokens, i);

    if (i<tokens.size() ){
        const OpInfo* sign = findOperatorIfExists(tokens[i][0]);

        if(sign!=nullptr && getOperationLevel(sign) == 2){
            i++;
            std::unique_ptr<Expression> right{};
            right = power(tokens, i);
            std::unique_ptr<Expression> exp = std::make_unique<Operation>(std::move(left), *sign, std::move(right));
            return exp;
    }

    }
    return left;

}


std::unique_ptr<Expression> multiplicative(std::vector<std::string_view> &tokens, size_t &i){
    std::unique_ptr<Expression> left = power(tokens, i);
    while( i<tokens.size() ){
        const OpInfo* sign = findOperatorIfExists(tokens[i][0]);

        if(!sign || getOperationLevel(sign) !=1) {
            break;
        }
        i++;

        std::unique_ptr<Expression> right{};
        right = power(tokens, i);
        left = std::make_unique<Operation>(std::move(left), *sign, std::move(right));


    }
    return left;
}
std::unique_ptr<Expression> additive(std::vector<std::string_view> &tokens, size_t &i) {
    std::unique_ptr<Expression> left = multiplicative(tokens, i);

    while (i<tokens.size() ) {
        const OpInfo* sign = findOperatorIfExists(tokens[i][0]);
        if(!sign || getOperationLevel(sign)!=0){
            break;
        };
        i++;
        std::unique_ptr<Expression> right{};
        right = multiplicative(tokens, i);
        left = std::make_unique<Operation>(std::move(left), *sign, std::move(right));
    }
    return left;

}

std::unique_ptr<Expression> make_tree(std::vector<std::string_view>& tokens){
        size_t i=0;
        std::unique_ptr<Expression> left=nullptr;
        if(tokens.size()>0 && !tokens.empty()){

            left = additive(tokens, i);
            if(i <tokens.size()){
                throw std::runtime_error("wrong symbol input!");
            }
        }
        else{

            throw std::runtime_error("empty input!");
        }

        return left;
    }


std::vector<std::string_view> tokenize(const std::string_view in){
    std::vector<std::string_view> out;
    size_t start =0;
    while(start!=in.size()){

        if(in[start] ==' '){start++; continue;}


        else if(in[start]=='(' || in[start] == ')' || findOperatorIfExists(in[start])){
            out.push_back(in.substr(start, 1));
            start++;
            continue;
        }

        if(std::isdigit(in[start])) {
            size_t word_end = start;
            while (word_end<in.size()&& std::isdigit(static_cast<unsigned char>(in[word_end])) && in[word_end]!=' ') {
                word_end++;
            }
            if(word_end<in.size() && in[word_end]=='.'){
                word_end++;
                while (word_end<in.size() && std::isdigit(static_cast<unsigned char>(in[word_end])) ) {
                    word_end++;
                }
            }


            out.push_back(in.substr(start, word_end-start));
            start= word_end;
        }

    }

    return out;
}

double run_process(std::string_view input){
    std::vector<std::string_view> tokens= tokenize(input);
    const std::unique_ptr<Expression> exp = make_tree(tokens);
    double result = exp->get_res();

    return result;

}
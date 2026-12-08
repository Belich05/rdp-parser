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
    double term(double a, double b)         { return std::fmod(a, b);}
    double unaryMinus(double a){return 0-a;}

    using BinOp = double (*)(double, double);
    using UnOp = double (*)(double);
    struct BinOpInfo{

        char symbol;
        BinOp apply;
        int level;
    };
    struct UnOpInfo{
        char symbol;
        UnOp apply;
        int level;

    };
    const std::array<BinOpInfo, 6> bin_op_list = {
            BinOpInfo{'+', add, 0},
            BinOpInfo{'-', substr, 0},
            BinOpInfo{'*', multiply, 1},
            BinOpInfo{'/', divide, 1},
            BinOpInfo{'%', term, 1},
            BinOpInfo{'^', power, 2}};
    const std::array<UnOpInfo, 1> uop_list = {
            UnOpInfo{'-', unaryMinus, 0}
    };


    inline const UnOpInfo* findUnOperatorIfExists(char v){
        for (const auto& item :uop_list){
            if(item.symbol ==v){
                return &item;
            }
        }

        return nullptr;
    }

    inline const BinOpInfo* findBinOperatorIfExists(char v){
        for (const auto& item :bin_op_list){
            if(item.symbol ==v){
                return &item;
            }
        }

        return nullptr;
    }
    double doBinaryOperation(double a, const BinOpInfo* operation, double b){
        return operation->apply(a,b);
    }
    double doUnaryOperation(double a, const UnOpInfo* operation){
        return operation->apply(a);
    }

    double getOperationLevel(const BinOpInfo* operation){
        return operation->level;

    }
    double getUnaryOperationLevel(const UnOpInfo* operation){
        return operation->level;

    }

};



class Expression{
public:
    Expression(){
    };
    virtual double get_res()const =0;
    virtual ~Expression()=default;

public:

};

class Number: public Expression {
    const double m_val;
public:
    Number(const std::string& v): m_val{std::stod(v)}{
    }
    Number(const double& v): m_val{v}{
    }
    double get_res()const override{
        return m_val;
    }

};
class UnaryOperation: public Expression {
    const std::unique_ptr<Expression> expr;
    const UnOpInfo* opr;
public:
    UnaryOperation(std::unique_ptr<Expression> e, const UnOpInfo& o):expr{std::move(e)}, opr{&o}{

    }


    double get_res()const override{
        auto op_result = doUnaryOperation(expr->get_res(),opr);

        return op_result;
    }

};

class Operation: public Expression {
    const std::unique_ptr<Expression> left_expr;
    const BinOpInfo* opr;
    const std::unique_ptr<Expression> right_expr;
public:
    Operation(std::unique_ptr<Expression>l_e, const BinOpInfo& opr, std::unique_ptr<Expression> r_op) :
            left_expr(std::move(l_e)), opr{&opr}, right_expr(std::move(r_op)) {

    }

    Operation &operator=(const Operation &op) = delete;

    Operation(Operation &op) = delete;


    double get_res() const override {

        auto op_result = doBinaryOperation(left_expr->get_res(), opr, right_expr->get_res());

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
            throw TokenError("number is failed to create!", i);
        }
    }
    else if(i<tokens.size() && tokens[i][0]=='('){
        i++;
        exp = additive(tokens, i);
        if(i<tokens.size() && tokens[i][0] == ')'){
            i++;
            return exp;
        }
        else{throw TokenError("brace isnt closed!", i);}

        return exp;
    }
    else{
        throw TokenError("number expected is not digit!", i);

    }
    return nullptr;
}
std::unique_ptr<Expression> unary(std::vector<std::string_view> &tokens, size_t &i);
std::unique_ptr<Expression> power(std::vector<std::string_view> &tokens, size_t &i){
    std::unique_ptr<Expression> left = create_num(tokens, i);
    
    if (i<tokens.size() ){
        const BinOpInfo* sign = findBinOperatorIfExists(tokens[i][0]);
        
        if(sign!=nullptr && getOperationLevel(sign) == 2){
            i++;
            std::unique_ptr<Expression> right{};
            right = unary(tokens, i);
            std::unique_ptr<Expression> exp = std::make_unique<Operation>(std::move(left), *sign, std::move(right));
            return exp;
    }

    }
    return left;

}
std::unique_ptr<Expression> unary(std::vector<std::string_view> &tokens, size_t &i){

    if (i<tokens.size() ){
        const UnOpInfo* sign = findUnOperatorIfExists(tokens[i][0]);

        if(sign!=nullptr &&  getUnaryOperationLevel(sign) == 0){
            i++;
            std::unique_ptr<Expression> right{};
            right = unary(tokens, i);
            std::unique_ptr<Expression> exp = std::make_unique<UnaryOperation>(std::move(right), *sign);
            return exp;
        }

    }
    std::unique_ptr<Expression> left = power(tokens, i);

    return left;

}


std::unique_ptr<Expression> multiplicative(std::vector<std::string_view> &tokens, size_t &i){
    std::unique_ptr<Expression> left = unary(tokens, i);
    while( i<tokens.size() ){
        const BinOpInfo* sign = findBinOperatorIfExists(tokens[i][0]);

        if(!sign || getOperationLevel(sign) !=1) {
            break;
        }
        i++;

        std::unique_ptr<Expression> right{};
        right = unary(tokens, i);
        left = std::make_unique<Operation>(std::move(left), *sign, std::move(right));


    }
    return left;
}
std::unique_ptr<Expression> additive(std::vector<std::string_view> &tokens, size_t &i) {
    std::unique_ptr<Expression> left = multiplicative(tokens, i);

    while (i<tokens.size() ) {
        const BinOpInfo* sign = findBinOperatorIfExists(tokens[i][0]);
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
        if(!tokens.empty()){

            left = additive(tokens, i);
            if(i <tokens.size()){
                throw TokenError("wrong symbol input!", i);
            }
        }
        else{

            throw TokenError("empty input!", i);
        }

        return left;
    }


std::vector<std::string_view> tokenize(const std::string_view in){
    std::vector<std::string_view> out;
    size_t start =0;
    while(start!=in.size()){

        if(in[start] ==' '){start++; continue;}


        else if(in[start]=='(' || in[start] == ')' || findBinOperatorIfExists(in[start])){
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
        else{
            throw ParseError(std::string("wrong input"), start);
        }

    }

    return out;
}

double run_process(std::string_view input){
    std::vector<std::string_view> tokens= tokenize(input);
    try{
        const std::unique_ptr<Expression> exp = make_tree(tokens);
        return exp->get_res();
    }
    catch(const TokenError& e){
        std::size_t pos = e.index() < tokens.size()
                          ? tokens[e.index()].data() - input.data(): input.size();
        throw ParseError(e.what(), pos);

    }


}
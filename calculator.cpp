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
    const Expression *left_expr;
    char opr;
    const Expression *right_expr;
public:
    Operation(const Expression *l_e, char o, const Expression *r_op) :
            left_expr(l_e), opr{o}, right_expr(r_op) {

    }

    ~Operation() {
        delete left_expr;
        delete right_expr;
        std::cout << "deleted operation " << opr << std::endl;
    }

    Operation &operator=(const Operation &op) = delete;

    Operation(Operation &op) = delete;

    enum class OperationCases : char {
        add = '+',
        multiply = '*',
        substr = '-',
        division = '/'

    };

    double get_res() const override {
        OperationCases oper_type{opr};
        switch (oper_type) {
            case (OperationCases::add): {
                return left_expr->get_res() + right_expr->get_res();
            }
            case (OperationCases::multiply): {
                return left_expr->get_res() * right_expr->get_res();
            }
            case (OperationCases::substr): {
                return left_expr->get_res() - right_expr->get_res();
            }
            case (OperationCases::division): {
                return left_expr->get_res() / right_expr->get_res();
            }
            default: {

                throw std::invalid_argument("non existent operand!");
            }


        };

    };

    static bool is_operator(char token) {
        switch (static_cast<Operation::OperationCases>(token)) {
            case (OperationCases::add):
            case (OperationCases::multiply):
            case (OperationCases::substr):
            case (OperationCases::division):

                return true;
            default:
                return false;

        }
    }
};
Expression* product(std::vector<std::string_view> &tokens, size_t &i);

Expression* create_num(std::vector<std::string_view> &tokens, size_t &i){
    Expression* exp{nullptr};
    if(i<tokens.size() && std::isdigit(tokens[i][0])){
        double val =0;
        auto  [_,er] = std::from_chars(tokens[i].data(), tokens[i].data()+tokens[i].size(), val);
        if(er==std::errc()){
            i++;
            exp = new Number{val};
            return exp;
        }
        else{
            delete exp;
            throw std::runtime_error("number is failed to create!");
        }
    }
    else if(i<tokens.size() && tokens[i][0]=='('){
        i++;
        exp = product(tokens, i);
        if(i<tokens.size() && tokens[i][0] == ')'){
            i++;
            return exp;
        }
        else{delete exp; throw std::runtime_error("brace isnt closed!");}

        return exp;
    }
    else{delete exp;
        throw std::runtime_error("number expected is not digit!");

    }
    return nullptr;
}
Expression* multiplication(std::vector<std::string_view> &tokens, size_t &i){
    Expression* left = create_num(tokens, i);
    if (i<tokens.size() && tokens[i][0] == '*'){
        i++;
        Expression* right{};
        try{
            right = multiplication(tokens, i);
            Expression *exp = new Operation{left, '*', right};
            return exp;
        }
        catch(std::exception &e){
            delete left;
            throw e;

        }
    }
    return left;
}
Expression* product(std::vector<std::string_view> &tokens, size_t &i) {
    Expression* left = multiplication(tokens, i);

    if (i<tokens.size() && tokens[i][0] == '+') {
        i++;
        Expression* right{};
        try{
            right = product(tokens, i);
            Expression *exp = new Operation{left, '+', right};
            return exp;

        }
        catch(std::exception&){
            delete left;
            throw;
        }

    }
    return left;

}

Expression* make_tree(std::vector<std::string_view>& tokens){
        size_t i=0;
        Expression* left=nullptr;
        if(tokens.size()>0 && !tokens.empty()){

            left = product(tokens, i);
            if(i <tokens.size()){
                delete left;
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


        else if(in[start]=='(' || in[start] == ')' ||Operation::is_operator(in[start])){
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



int main(){

    std::string input {" 2+"};
    std::istringstream ss{input};
    std::string str{};
    std::getline(ss, str);
    try{

        std::vector<std::string_view> tokens= tokenize(input);
        const Expression* exp = make_tree(tokens);

        std::cout<<exp->get_res()<<std::endl;

        delete exp;
    }
    catch(const std::exception& e){
        std::cerr<<"ERROR:"<< e.what();
        return 1;

    }


    return 0;
}
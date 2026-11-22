//
// Created by shiot on 11/19/2026.
//

#include "test_core.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include "calculator.h"

struct Case{
    const char* expression; double expected;
};
TEST(Calc, Priority){

    const Case cases[]{
            {"2*3+4", 10.0},
            {"2+3*4", 14.0},
            {"2+3*4+5", 19.0},
            {"2*3+4*5", 26.0}
    };
    for(const auto& c : cases){
        SCOPED_TRACE(c.expression);
        EXPECT_DOUBLE_EQ(run_process(c.expression), c.expected);
    }
}
TEST(Calc, ChainSameOperator){
    const Case cases[]{
            {"2*3*4*5", 120.0},
            {"2+3+4+5", 14.0}


    };
    for(const auto c : cases){
        SCOPED_TRACE(c.expression);
        EXPECT_DOUBLE_EQ(run_process(c.expression), c.expected);
    }


}
TEST(Calc, ParenthesesExpression){
    const Case cases[]{
            {"(2*3)", 6},
            {"(2+3)", 5},
            {"(2+3)*4", 20},
            {"4*(5+6)", 44},
            {"(2+3)*(4+5)", 45},
            {"(2+3)*(4+5)*2", 90},
            {"(2*3)+(4*5)", 26},
            {"((2+3)*(4+5))+6", 51},
            {"((2*3)+(4*5))*6", 156},
            {"6*((2*3)+(4*5))", 156},
            {"6*((2*3)+(4*5))+6", 162},
            {"(44)", 44},
    };
    for(const auto c : cases){
        SCOPED_TRACE(c.expression);
        EXPECT_DOUBLE_EQ(run_process(c.expression), c.expected);
    }

}
TEST(Calc, MissingOperand){
    const Case throwCases[]{
            {"2++3"},
            {"2*+3"},
            {"2+*3"},
            {"*2+3"},
            {"*2+3+"},
            {"2+3+"},
            {"2++*3"},
            {"+2"},
            {"*2"},
            {"()"}
    };
    for(const auto c : throwCases){
        SCOPED_TRACE(c.expression);
        EXPECT_THROW(run_process(c.expression), std::runtime_error);
    }
}
TEST(Calc, Repro) {
    EXPECT_THROW(run_process("2*+3"), std::runtime_error);
}

TEST(Calc, MissingOperator) {
    const Case throwCases[]{
            {"2 3"},
            {"2 3 4"},
            {"(2 3)"},
            {"2 (3)"},
            {"2* (3 2)"}
    };
    for (const auto c: throwCases) {
        SCOPED_TRACE(c.expression);
        EXPECT_THROW(run_process(c.expression), std::runtime_error);
    }

}

    TEST(Calc, UnbalancedParens){
    const Case throwCases[]{
            {"2)"},
            {"2))"},
            {"2+3("},
            {"(2+3"},
            {")2"},
            {"("},
            {")"},
            {"(("},
            {")2+3("},
            {"((2+3)"},
            {"((2+3)))"},
            {"((2+3)("}
    };
    for(const auto c : throwCases){
        SCOPED_TRACE(c.expression);
        EXPECT_THROW(run_process(c.expression), std::runtime_error);

    }
}
TEST(Calc, WrongOutput){
    const Case cases[]{
            {"2 + 3", 5},
            {" 2 ", 2},
            {" ( 2 ) ", 2},
            {" 2 * 3 ", 6},
    };
    for(const auto c : cases){
        SCOPED_TRACE(c.expression);
        EXPECT_DOUBLE_EQ(run_process(c.expression), c.expected);
    }
    const Case throwCases[]{
            {" "},
            {""}
    };
    for(const auto c : throwCases){
        SCOPED_TRACE(c.expression);
        EXPECT_THROW(run_process(c.expression), std::runtime_error);
    }
}
TEST(Calc, OutOfScopeNum){
    std::string huge_num(400, '9');
    const Case throwCases[]{
            {huge_num.c_str()}
    };
    for(const auto c : throwCases){
        SCOPED_TRACE(c.expression);
        EXPECT_THROW(run_process(c.expression), std::runtime_error);
    }
}

TEST(Calc, DISABLED_UnknownOperand){
    const Case throwCases[]{
            {"2*a"},
            {"a+2"},
            {"a+d"},
            {"&a3"},
            {"3as"},
            {"3*3a"},
            {"a"}
    };
    for(const auto c : throwCases){
        SCOPED_TRACE(c.expression);
        EXPECT_THROW(run_process(c.expression), std::runtime_error);
    }

}
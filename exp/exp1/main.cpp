#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "stack.hpp"

namespace {

bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

int precedence(char op) {
    if (op == 'u') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

bool is_left_associative(char op) { return op != 'u'; }

bool apply_operator(mystl::stack<double>& values, mystl::stack<char>& operators,
                    bool unary, std::string& error) {
    if (operators.empty()) {
        error = "缺少运算符";
        return false;
    }
    char op = operators.top();
    operators.pop();
    if (unary) {
        if (values.empty()) {
            error = "缺少操作数";
            return false;
        }
        double a = values.top();
        values.pop();
        values.push(op == 'u' ? -a : a);
        return true;
    }
    if (values.size() < 2) {
        error = "缺少操作数";
        return false;
    }
    double b = values.top();
    values.pop();
    double a = values.top();
    values.pop();
    double result = 0.0;
    if (op == '+') result = a + b;
    else if (op == '-') result = a - b;
    else if (op == '*') result = a * b;
    else if (op == '/') {
        if (b == 0.0) {
            error = "除零错误";
            return false;
        }
        result = a / b;
    } else {
        error = "非法运算符";
        return false;
    }
    values.push(result);
    return true;
}

bool reduce_for_operator(mystl::stack<double>& values, mystl::stack<char>& operators,
                         char incoming, std::string& error) {
    while (!operators.empty() && operators.top() != '(') {
        char top = operators.top();
        int top_precedence = precedence(top);
        int incoming_precedence = precedence(incoming);
        if (top_precedence < incoming_precedence ||
            (top_precedence == incoming_precedence && !is_left_associative(incoming))) {
            break;
        }
        if (!apply_operator(values, operators, top == 'u', error)) return false;
    }
    return true;
}

bool evaluate(const std::string& expression, double& result, std::string& error) {
    mystl::stack<double> values;
    mystl::stack<char> operators;
    std::size_t index = 0;
    const std::size_t n = expression.size();
    bool expect_operand = true;
    bool saw_token = false;

    while (index < n) {
        char c = expression[index];
        if (is_space(c) || (index == 0 && static_cast<unsigned char>(c) == 0xEF)) {
            if (index == 0 && static_cast<unsigned char>(c) == 0xEF &&
                n >= 3 && static_cast<unsigned char>(expression[1]) == 0xBB &&
                static_cast<unsigned char>(expression[2]) == 0xBF) {
                index += 3;
            } else {
                ++index;
            }
            continue;
        }
        if ((c >= '0' && c <= '9') || c == '.') {
            if (!expect_operand) {
                error = "缺少运算符";
                return false;
            }
            double value = 0.0;
            double fraction = 0.1;
            bool have_digit = false;
            bool have_dot = false;
            while (index < n) {
                char digit = expression[index];
                if (digit >= '0' && digit <= '9') {
                    have_digit = true;
                    if (have_dot) {
                        value += (digit - '0') * fraction;
                        fraction *= 0.1;
                    } else {
                        value = value * 10.0 + (digit - '0');
                    }
                    ++index;
                } else if (digit == '.') {
                    if (have_dot) {
                        error = "数字格式错误";
                        return false;
                    }
                    have_dot = true;
                    ++index;
                } else {
                    break;
                }
            }
            if (!have_digit) {
                error = "非法字符";
                return false;
            }
            values.push(value);
            expect_operand = false;
            saw_token = true;
            continue;
        }
        if (c == '(') {
            if (!expect_operand) {
                error = "缺少运算符";
                return false;
            }
            operators.push(c);
            ++index;
            saw_token = true;
            continue;
        }
        if (c == ')') {
            if (expect_operand) {
                error = "缺少操作数";
                return false;
            }
            while (!operators.empty() && operators.top() != '(') {
                char top = operators.top();
                if (!apply_operator(values, operators, top == 'u', error)) return false;
            }
            if (operators.empty()) {
                error = "括号不匹配";
                return false;
            }
            operators.pop();
            ++index;
            saw_token = true;
            expect_operand = false;
            continue;
        }
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (expect_operand) {
                if (c == '*') {
                    error = "缺少操作数";
                    return false;
                }
                if (c == '/') {
                    error = "缺少操作数";
                    return false;
                }
                if (c == '-') operators.push('u');
                ++index;
                saw_token = true;
                expect_operand = true;
                continue;
            }
            if (!reduce_for_operator(values, operators, c, error)) return false;
            operators.push(c);
            ++index;
            saw_token = true;
            expect_operand = true;
            continue;
        }
        error = "非法字符";
        return false;
    }

    if (!saw_token) {
        error = "空表达式";
        return false;
    }
    if (expect_operand) {
        error = "缺少操作数";
        return false;
    }
    while (!operators.empty()) {
        if (operators.top() == '(') {
            error = "括号不匹配";
            return false;
        }
        char top = operators.top();
        if (!apply_operator(values, operators, top == 'u', error)) return false;
    }
    if (values.size() != 1) {
        error = "缺少运算符";
        return false;
    }
    result = values.top();
    return true;
}

void process_line(const std::string& line, bool show_expression) {
    double value = 0.0;
    std::string error;
    bool ok = evaluate(line, value, error);
    if (show_expression) {
        std::cout << "表达式: " << line << '\n';
        if (ok) {
            std::cout << "结果: " << std::setprecision(12) << value << '\n';
        } else {
            std::cout << "错误: " << error << '\n';
        }
    } else {
        if (ok) {
            std::cout << std::setprecision(12) << value << '\n';
        } else {
            std::cout << "错误: " << error << '\n';
        }
    }
}

void run_demo() {
    std::cout << "实验一 表达式计算器（演示）\n";
    const char* lines[] = {
        "2 + 3 * (4 - 1)",
        "8 / 4 / 2",
        "10.5 + 0.5",
        "2 * -(3 + 4)",
        "1 / (2 - 2)",
        "(1 + 2",
        "3 +",
        "2 + a"
    };
    for (const char* line : lines) {
        process_line(line, true);
        std::cout << "---\n";
    }
}

}  // namespace

int main(int argc, char** argv) {
    if (argc >= 2 && std::string(argv[1]) == "-i") {
        std::string line;
        std::cout << "逐行输入表达式，空行结束：\n";
        while (std::getline(std::cin, line)) {
            if (line.empty()) break;
            process_line(line, false);
        }
        return 0;
    }
    if (argc >= 2) {
        std::ifstream input(argv[1]);
        if (!input) {
            std::cerr << "无法打开文件: " << argv[1] << '\n';
            return 1;
        }
        std::string line;
        while (std::getline(input, line)) {
            process_line(line, false);
        }
        return 0;
    }
    run_demo();
    return 0;
}

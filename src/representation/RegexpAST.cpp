#include "representation/RegexpAST.hpp"
#include <stdexcept>
#include <iostream>

std::unique_ptr<ASTNode> ASTNode::make_string_node(std::string val) {
    auto node = std::make_unique<ASTNode>();
    node->type = NodeType::string;
    node->string_value = std::move(val);
    return node;
}

std::unique_ptr<ASTNode> ASTNode::make_iteration_node(std::unique_ptr<ASTNode> child) {
    auto node = std::make_unique<ASTNode>();
    node->type = NodeType::iteration;
    node->child = std::move(child);
    return node;
}

std::unique_ptr<ASTNode> ASTNode::make_disjunction_node(ASTNode_vec branches) {
    auto node = std::make_unique<ASTNode>();
    node->type = NodeType::disjunction;
    node->childs = std::move(branches);
    return node;
}

std::unique_ptr<ASTNode> ASTNode::make_conjunction_node(ASTNode_vec sequence) {
    auto node = std::make_unique<ASTNode>();
    node->type = NodeType::conjunction;
    node->childs = std::move(sequence);
    return node;
}

RegexpParser::RegexpParser(std::string_view input) : input_(input), pos_(0) {}

std::unique_ptr<ASTNode> RegexpParser::parse() {
    auto root = parse_expression();
    if (pos_ < input_.size()) {
        auto message = "Parser error: unexpected symbol in the end of expression: '" + std::string(1, input_[pos_]) + "'";
        std::cerr << message << std::endl;
        throw std::runtime_error(message);
    }
    return root;
}

void RegexpParser::move(size_t symbols) {
    pos_ += symbols;
}

char RegexpParser::peek() const {
    return (pos_ < input_.size()) ? input_[pos_] : '\0';
}

char RegexpParser::get() {
    return (pos_ < input_.size()) ? input_[pos_++] : '\0';
}

bool RegexpParser::is_letter(char c) const {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           c == '_';
}

std::unique_ptr<ASTNode> RegexpParser::parse_expression() {
    ASTNode_vec branches;
    branches.push_back(parse_sequence());

    while (peek() == '|') {
        move();
        branches.push_back(parse_sequence());
    }

    if (branches.size() == 1) {
        return std::move(branches.front());
    }
    return ASTNode::make_disjunction_node(std::move(branches));
}

std::unique_ptr<ASTNode> RegexpParser::parse_sequence() {
    ASTNode_vec seq;
    std::string current_str = "";

    auto push_current_str = [&]() {
        if (!current_str.empty()) {
            seq.push_back(ASTNode::make_string_node(current_str));
            current_str = "";
        }
    };

    while (pos_ < input_.size() && peek() != '|' && peek() != ')') {
        if (std::isspace(peek())) {
            move();
        }
        else if (peek() == '&') {
            push_current_str();
            move();
        }
        else if (peek() == '*') {
            push_current_str();
            move();
            seq.push_back(ASTNode::make_iteration_node(parse_transition()));
        }
        else if (peek() == '(') {
            push_current_str();
            move();
            auto expr = parse_expression();
            if (get() != ')') {
                auto message = "Parsing error: closing bracket ')' was expected";
                std::cerr << message << std::endl;
                throw std::runtime_error(message);
            }
            seq.push_back(std::move(expr));
        }
        else if (is_letter(peek())) {
            current_str += get();
        }
        else {
            auto message = "Parsing error: unexpected symbol '" + std::string(1, peek()) + "'";
            std::cerr << message << std::endl;
            throw std::runtime_error(message);
        }
    }

    push_current_str();

    if (seq.empty()) {
        auto message = "Parsing error: empty sequence detected";
        std::cerr << message << std::endl;
        throw std::runtime_error(message);
    }

    if (seq.size() == 1) {
        return std::move(seq.front());
    }
    return ASTNode::make_conjunction_node(std::move(seq));
}

std::unique_ptr<ASTNode> RegexpParser::parse_transition() {
    while (std::isspace(peek())) move();

    if (peek() == '(') {
        move();
        auto expr = parse_expression();
        if (get() != ')') {
            auto message = "Expected closing bracket ')' after expression end";
            std::cerr << message << std::endl;
            throw std::runtime_error(message);
        }
        return expr;
    }
    else if (is_letter(peek())) {
        std::string name;
        while (pos_ < input_.size() && is_letter(peek())) {
            name += get();
        }
        return ASTNode::make_string_node(name);
    }

    auto message = "Parsing error: expected letter or bracket after iteration symbol '*'";
    std::cerr << message << std::endl;
    throw std::runtime_error(message);
}


void print_ast(const ASTNode* node, size_t depth) {
    if (!node) return;
    std::string indent(depth * 4, ' ');

    if (node->type == NodeType::string) {
        std::cout << indent << "String: \"" << node->string_value << "\"\n";
    }
    else if (node->type == NodeType::iteration) {
        std::cout << indent << "Iteration (*):\n";
        print_ast(node->child.get(), depth + 1);
    }
    else if (node->type == NodeType::disjunction) {
        std::cout << indent << "Disjunction (|) [" << node->childs.size() << " branches]:\n";
        for (size_t i = 0; i < node->childs.size(); ++i) {
            std::cout << indent << "  Branch " << i + 1 << ":\n";
            print_ast(node->childs[i].get(), depth + 1);
        }
    }
    else if (node->type == NodeType::conjunction) {
        std::cout << indent << "Conjunction (&) [" << node->childs.size() << " items]:\n";
        for (size_t i = 0; i < node->childs.size(); ++i) {
            std::cout << indent << "  Item " << i + 1 << ":\n";
            print_ast(node->childs[i].get(), depth + 1);
        }
    }
}
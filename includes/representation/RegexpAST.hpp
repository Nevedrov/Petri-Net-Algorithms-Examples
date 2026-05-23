#ifndef PETRINETTOOLS_REGEXP_AST_HPP
#define PETRINETTOOLS_REGEXP_AST_HPP

#include <memory>
#include <vector>
#include <string>
#include <string_view>

enum class NodeType {
    string,
    conjunction,
    disjunction,
    iteration
};

struct ASTNode;
using ASTNode_t = std::unique_ptr<ASTNode>;
using ASTNode_vec = std::vector<std::unique_ptr<ASTNode>>;

struct ASTNode {
    NodeType type;
    std::string string_value;
    std::unique_ptr<ASTNode> child;
    ASTNode_vec childs;

    static std::unique_ptr<ASTNode> make_string_node(std::string val);
    static std::unique_ptr<ASTNode> make_iteration_node(std::unique_ptr<ASTNode> child);
    static std::unique_ptr<ASTNode> make_disjunction_node(ASTNode_vec branches);
    static std::unique_ptr<ASTNode> make_conjunction_node(ASTNode_vec sequence);
};

class RegexpParser {
    std::string_view input_;
    size_t pos_;

    void move(size_t symbols = 1);
    char peek() const;
    char get();
    bool is_letter(char c) const;

    std::unique_ptr<ASTNode> parse_expression();
    std::unique_ptr<ASTNode> parse_sequence();
    std::unique_ptr<ASTNode> parse_transition();

public:
    explicit RegexpParser(std::string_view input);

    std::unique_ptr<ASTNode> parse();
};

void print_ast(const ASTNode& node, size_t depth = 0);

#endif //PETRINETTOOLS_REGEXP_AST_HPP

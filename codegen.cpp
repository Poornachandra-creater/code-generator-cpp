// ============================================================
//          CODE GENERATOR - COMPILER DESIGN PROJECT
//          Beginner Project in C++
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
using namespace std;

// ============================================================
// STAGE 1: LEXER (Tokenizer)
// CONCEPT: A token is the smallest meaningful unit in code.
// Example: "a = 5 + 3 * 2"
// Tokens:  [ID:a] [ASSIGN] [NUM:5] [PLUS] [NUM:3] [MUL] [NUM:2]
// ============================================================

enum TokenType { NUMBER, IDENT, PLUS, MINUS, STAR, SLASH, ASSIGN, LPAREN, RPAREN, END };

struct Token {
    TokenType type;
    string value;
};

class Lexer {
    string input;
    int pos;
public:
    Lexer(const string& src) : input(src), pos(0) {}

    void skipSpaces() {
        while (pos < (int)input.size() && input[pos] == ' ') pos++;
    }

    Token nextToken() {
        skipSpaces();
        if (pos >= (int)input.size()) return {END, ""};
        char c = input[pos];

        // Read full number e.g. "123"
        if (isdigit(c)) {
            string num = "";
            while (pos < (int)input.size() && isdigit(input[pos])) num += input[pos++];
            return {NUMBER, num};
        }

        // Read full identifier e.g. "result"
        if (isalpha(c)) {
            string id = "";
            while (pos < (int)input.size() && isalnum(input[pos])) id += input[pos++];
            return {IDENT, id};
        }

        pos++;
        switch (c) {
            case '+': return {PLUS,   "+"};
            case '-': return {MINUS,  "-"};
            case '*': return {STAR,   "*"};
            case '/': return {SLASH,  "/"};
            case '=': return {ASSIGN, "="};
            case '(': return {LPAREN, "("};
            case ')': return {RPAREN, ")"};
            default:  throw runtime_error(string("Unknown character: ") + c);
        }
    }

    vector<Token> tokenize() {
        vector<Token> tokens;
        Token t;
        do { t = nextToken(); tokens.push_back(t); } while (t.type != END);
        return tokens;
    }
};

// ============================================================
// STAGE 2: PARSER — Builds AST (Abstract Syntax Tree)
// CONCEPT: AST shows the structure of an expression as a tree.
//
// "5 + 3 * 2"  →      +
//                     / \
//                    5   *
//                       / \
//                      3   2
//
// Grammar (handles operator precedence):
//   assignment → IDENT = expr
//   expr       → term  ((+ | -) term)*
//   term       → factor((* | /) factor)*
//   factor     → NUMBER | IDENT | ( expr )
// ============================================================

struct ASTNode {
    string type;    // "NUM", "VAR", "BINOP", "ASSIGN"
    string value;   // operator or literal value
    ASTNode* left;
    ASTNode* right;
    ASTNode(string t, string v) : type(t), value(v), left(nullptr), right(nullptr) {}
    ASTNode(string t, string v, ASTNode* l, ASTNode* r) : type(t), value(v), left(l), right(r) {}
};

class Parser {
    vector<Token> tokens;
    int pos;
public:
    Parser(const vector<Token>& toks) : tokens(toks), pos(0) {}

    Token peek()    { return tokens[pos]; }
    Token consume() { return tokens[pos++]; }
    Token expect(TokenType t) {
        if (tokens[pos].type != t) throw runtime_error("Unexpected token: " + tokens[pos].value);
        return consume();
    }

    // assignment → IDENT = expr
    ASTNode* parseAssignment() {
        Token varToken = expect(IDENT);
        expect(ASSIGN);
        ASTNode* rhs = parseExpr();
        return new ASTNode("ASSIGN", "=", new ASTNode("VAR", varToken.value), rhs);
    }

    // expr → term ((+ | -) term)*   [LOW priority]
    ASTNode* parseExpr() {
        ASTNode* left = parseTerm();
        while (peek().type == PLUS || peek().type == MINUS) {
            Token op = consume();
            ASTNode* right = parseTerm();
            left = new ASTNode("BINOP", op.value, left, right);
        }
        return left;
    }

    // term → factor ((* | /) factor)*   [HIGH priority]
    ASTNode* parseTerm() {
        ASTNode* left = parseFactor();
        while (peek().type == STAR || peek().type == SLASH) {
            Token op = consume();
            ASTNode* right = parseFactor();
            left = new ASTNode("BINOP", op.value, left, right);
        }
        return left;
    }

    // factor → NUMBER | IDENT | ( expr )
    ASTNode* parseFactor() {
        Token t = peek();
        if (t.type == NUMBER) { consume(); return new ASTNode("NUM", t.value); }
        if (t.type == IDENT)  { consume(); return new ASTNode("VAR", t.value); }
        if (t.type == LPAREN) {
            consume();
            ASTNode* node = parseExpr();
            expect(RPAREN);
            return node;
        }
        throw runtime_error("Unexpected token in factor: " + t.value);
    }
};

// ============================================================
// STAGE 3: CODE GENERATOR
// CONCEPT: Walks the AST recursively and emits instructions.
//
//   NUM node  → emit "MOV R1, 5"       → return R1
//   VAR node  → emit "MOV R1, a"       → return R1
//   BINOP (+) → generate left  → R1
//              generate right → R2
//              emit "ADD R1, R2"        → return R1
//   ASSIGN    → generate RHS → R3
//              emit "STORE a, R3"
// ============================================================

class CodeGenerator {
    vector<string> code;
    int regCount;
public:
    CodeGenerator() : regCount(0) {}

    string newReg() { return "R" + to_string(++regCount); }
    void emit(const string& instr) { code.push_back(instr); }

    string generate(ASTNode* node) {
        // Leaf: number literal
        if (node->type == "NUM") {
            string reg = newReg();
            emit("MOV " + reg + ", " + node->value);
            return reg;
        }
        // Leaf: variable
        if (node->type == "VAR") {
            string reg = newReg();
            emit("MOV " + reg + ", " + node->value);
            return reg;
        }
        // Internal: binary operation
        if (node->type == "BINOP") {
            string lReg = generate(node->left);
            string rReg = generate(node->right);
            if (node->value == "+") emit("ADD " + lReg + ", " + rReg);
            if (node->value == "-") emit("SUB " + lReg + ", " + rReg);
            if (node->value == "*") emit("MUL " + lReg + ", " + rReg);
            if (node->value == "/") emit("DIV " + lReg + ", " + rReg);
            return lReg;
        }
        // Assignment
        if (node->type == "ASSIGN") {
            string varName   = node->left->value;
            string resultReg = generate(node->right);
            emit("STORE " + varName + ", " + resultReg);
            return resultReg;
        }
        throw runtime_error("Unknown AST node: " + node->type);
    }

    void printCode() {
        cout << "\n  +-----------------------------+" << endl;
        cout << "  |   Generated Assembly Code   |" << endl;
        cout << "  +-----------------------------+" << endl;
        for (int i = 0; i < (int)code.size(); i++)
            cout << "  " << i+1 << ".  " << code[i] << endl;
        cout << endl;
    }
};

// ============================================================
// BONUS: Visual AST Printer
// ============================================================
void printAST(ASTNode* node, string indent = "", bool last = true) {
    if (!node) return;
    cout << indent << (last ? "└── " : "├── ");
    cout << "[" << node->type << ": " << node->value << "]" << endl;
    string newIndent = indent + (last ? "    " : "|   ");
    if (node->left)  printAST(node->left,  newIndent, !node->right);
    if (node->right) printAST(node->right, newIndent, true);
}

// ============================================================
// MAIN: Ties all 3 stages together
//   Input String → Lexer → Parser → Code Generator → Output
// ============================================================
int main() {
    cout << "============================================" << endl;
    cout << "   Code Generator - Compiler Design (C++)  " << endl;
    cout << "============================================" << endl;
    cout << "Operators: + - * / ( )" << endl;
    cout << "Format:    variable = expression" << endl;
    cout << "Examples:" << endl;
    cout << "  a = 5 + 3" << endl;
    cout << "  b = a * 2 - 4" << endl;
    cout << "  c = (a + b) * 3" << endl;
    cout << "============================================" << endl;

    string input;
    while (true) {
        cout << "\nEnter expression (or 'quit' to exit): ";
        getline(cin, input);
        if (input == "quit" || input == "exit") break;
        if (input.empty()) continue;

        try {
            // STAGE 1: LEXER
            cout << "\n--- Stage 1: Lexer (Tokens) ---" << endl;
            Lexer lexer(input);
            vector<Token> tokens = lexer.tokenize();
            cout << "  Tokens: ";
            for (auto& t : tokens) { if (t.type == END) break; cout << "[" << t.value << "] "; }
            cout << endl;

            // STAGE 2: PARSER
            cout << "\n--- Stage 2: Parser (AST) ---" << endl;
            Parser parser(tokens);
            ASTNode* ast = parser.parseAssignment();
            cout << "  Abstract Syntax Tree:" << endl;
            cout << "  "; printAST(ast, "  ", true);

            // STAGE 3: CODE GENERATOR
            cout << "\n--- Stage 3: Code Generator ---";
            CodeGenerator codeGen;
            codeGen.generate(ast);
            codeGen.printCode();

        } catch (exception& e) {
            cout << "\n  [ERROR] " << e.what() << endl;
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}

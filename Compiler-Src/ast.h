#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h" // This include is critical to define SymbolType

/**
 * @brief Enum to identify the type of an AST node.
 */
typedef enum {
    STMT_LIST_NODE,     /**< Represents a list of statements. */
    VAR_DECL_NODE,      /**< Represents a variable declaration. */
    CONST_DECL_NODE,    /**< Represents a constant declaration. */
    IF_NODE,            /**< Represents an if-statement. */
    WHILE_NODE,         /**< Represents a while loop. */
    FOR_NODE,           /**< Represents a for loop. */
    RETURN_NODE,        /**< Represents a return statement. */
    BREAK_NODE,         /**< Represents a break statement. */
    CONTINUE_NODE,      /**< Represents a continue statement. */
    BLOCK_NODE,         /**< Represents a block of code (scoped). */
    PRINT_NODE,         /**< Represents a print statement. */
    BINARY_OP_NODE,     /**< Represents a binary operation. */
    UNARY_OP_NODE,      /**< Represents a unary operation. */
    LITERAL_NODE,       /**< Represents a literal value (int, double, bool). */
    IDENTIFIER_NODE,    /**< Represents an identifier (variable name). */
    CALL_NODE,          /**< Represents a function call. */
    EXPR_LIST_NODE      /**< Represents a list of expressions. */
} NodeType;

/**
 * @brief Enum for literal types supported by the language.
 */
typedef enum {
    LIT_INT,    /**< Integer literal. */
    LIT_DUB,    /**< Double (floating point) literal. */
    LIT_BOOL    /**< Boolean literal. */
} LiteralType;

/**
 * @brief Enum for all operators supported by the language.
 */
typedef enum {
    // Binary Operators
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOD,
    OP_EQ, OP_NEQ, OP_LT, OP_GT, OP_LTE, OP_GTE,
    OP_AND, OP_OR,
    // Assignment Operators
    OP_ASSIGN, OP_ADD_ASSIGN, OP_SUB_ASSIGN, OP_MUL_ASSIGN, OP_DIV_ASSIGN, OP_MOD_ASSIGN,
    // Unary Operators
    OP_NEG, OP_NOT, OP_POST_INC, OP_POST_DEC
} OperatorType;

/**
 * @brief The generic base struct for all AST nodes.
 *
 * All specific node types effectively inherit from this by including it
 * as their first member (or by mimicking its layout).
 */
typedef struct ASTNode {
    NodeType type;              /**< The type of this AST node. */
    struct ASTNode *next;       /**< Pointer to the next node in a list (e.g., statements). */
    SymbolType computed_type;   /**< The data type resulting from evaluating this node (filled during semantic analysis). */
} ASTNode;

/**
 * @brief Node for literals (numbers, booleans).
 */
typedef struct LiteralNode {
    ASTNode base;               /**< Base AST node. */
    LiteralType literal_type;   /**< Specific type of the literal. */
    union {
        int int_val;            /**< Value if integer. */
        double dub_val;         /**< Value if double. */
        int bool_val;           /**< Value if boolean. */
    } value;                    /**< Union holding the literal's value. */
} LiteralNode;

/**
 * @brief Node for identifiers (variable names).
 */
typedef struct IdentifierNode {
    ASTNode base;   /**< Base AST node. */
    char *name;     /**< The name of the identifier. */
} IdentifierNode;

/**
 * @brief Node for binary operations (e.g., a + b).
 */
typedef struct BinOpNode {
    ASTNode base;       /**< Base AST node. */
    OperatorType op;    /**< The operator being applied. */
    ASTNode *left;      /**< The left-hand operand. */
    ASTNode *right;     /**< The right-hand operand. */
} BinOpNode;

/**
 * @brief Node for unary operations (e.g., -a, !a).
 */
typedef struct UnaryOpNode {
    ASTNode base;       /**< Base AST node. */
    OperatorType op;    /**< The operator being applied. */
    ASTNode *operand;   /**< The operand. */
} UnaryOpNode;

/**
 * @brief Node for variable declarations (e.g., let x = 5).
 */
typedef struct VarDeclNode {
    ASTNode base;       /**< Base AST node. */
    char *name;         /**< The name of the variable being declared. */
    ASTNode *init_expr; /**< The initialization expression (optional, can be NULL). */
} VarDeclNode;

/**
 * @brief Node for if-statements.
 */
typedef struct IfNode {
    ASTNode base;       /**< Base AST node. */
    ASTNode *condition; /**< The condition expression. */
    ASTNode *if_body;   /**< The body executed if condition is true. */
    ASTNode *else_body; /**< The body executed if condition is false (optional, can be NULL). */
} IfNode;

/**
 * @brief Node for while loops.
 */
typedef struct WhileNode {
    ASTNode base;       /**< Base AST node. */
    ASTNode *condition; /**< The loop condition. */
    ASTNode *body;      /**< The loop body. */
} WhileNode;

/**
 * @brief Node for for loops.
 */
typedef struct ForNode {
    ASTNode base;       /**< Base AST node. */
    ASTNode *init;      /**< Initialization statement. */
    ASTNode *condition; /**< Loop termination condition. */
    ASTNode *update;    /**< Loop update statement (e.g., increment). */
    ASTNode *body;      /**< The loop body. */
} ForNode;

/**
 * @brief Node for function calls.
 */
typedef struct CallNode {
    ASTNode base;           /**< Base AST node. */
    ASTNode *function_name; /**< The name of the function being called. */
    ASTNode *arguments;     /**< The list of arguments passed to the function. */
} CallNode;

/**
 * @brief Node for return statements.
 */
typedef struct ReturnNode {
    ASTNode base;           /**< Base AST node. */
    ASTNode *return_expr;   /**< The expression to return (optional). */
} ReturnNode;

/**
 * @brief Node for print statements.
 */
typedef struct PrintNode {
    ASTNode base;           /**< Base AST node. */
    char *string_to_print;  /**< The string literal to print. */
} PrintNode;

// --- Helper Functions to Create Nodes (Implementations Included) ---

/**
 * @brief Creates a new binary operation node.
 *
 * @param op The operator type.
 * @param left The left operand node.
 * @param right The right operand node.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_bin_op_node(OperatorType op, ASTNode* left, ASTNode* right) {
    BinOpNode* node = (BinOpNode*) malloc(sizeof(BinOpNode));
    node->base.type = BINARY_OP_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->op = op;
    node->left = left;
    node->right = right;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new unary operation node.
 *
 * @param op The operator type.
 * @param operand The operand node.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_unary_op_node(OperatorType op, ASTNode* operand) {
    UnaryOpNode* node = (UnaryOpNode*) malloc(sizeof(UnaryOpNode));
    node->base.type = UNARY_OP_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->op = op;
    node->operand = operand;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new integer literal node.
 *
 * @param value The integer value.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_int_lit_node(int value) {
    LiteralNode* node = (LiteralNode*) malloc(sizeof(LiteralNode));
    node->base.type = LITERAL_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_INT;
    node->literal_type = LIT_INT;
    node->value.int_val = value;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new double literal node.
 *
 * @param value The double value.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_dub_lit_node(double value) {
    LiteralNode* node = (LiteralNode*) malloc(sizeof(LiteralNode));
    node->base.type = LITERAL_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_DUB;
    node->literal_type = LIT_DUB;
    node->value.dub_val = value;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new boolean literal node.
 *
 * @param value The boolean value (1 for true, 0 for false).
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_bool_lit_node(int value) {
    LiteralNode* node = (LiteralNode*) malloc(sizeof(LiteralNode));
    node->base.type = LITERAL_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_BOOL;
    node->literal_type = LIT_BOOL;
    node->value.bool_val = value;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new identifier node.
 *
 * @param name The name of the identifier.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_identifier_node(char* name) {
    IdentifierNode* node = (IdentifierNode*) malloc(sizeof(IdentifierNode));
    node->base.type = IDENTIFIER_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->name = strdup(name);
    return (ASTNode*) node;
}

/**
 * @brief Creates a new variable declaration node.
 *
 * @param name The name of the variable.
 * @param init_expr The initialization expression node.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_var_decl_node(char* name, ASTNode* init_expr) {
    VarDeclNode* node = (VarDeclNode*) malloc(sizeof(VarDeclNode));
    node->base.type = VAR_DECL_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->name = strdup(name);
    node->init_expr = init_expr;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new if-statement node.
 *
 * @param condition The condition expression node.
 * @param if_body The body to execute if true.
 * @param else_body The body to execute if false (can be NULL).
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_if_node(ASTNode* condition, ASTNode* if_body, ASTNode* else_body) {
    IfNode* node = (IfNode*) malloc(sizeof(IfNode));
    node->base.type = IF_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->condition = condition;
    node->if_body = if_body;
    node->else_body = else_body;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new while loop node.
 *
 * @param condition The condition expression node.
 * @param body The loop body.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_while_node(ASTNode* condition, ASTNode* body) {
    WhileNode* node = (WhileNode*) malloc(sizeof(WhileNode));
    node->base.type = WHILE_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->condition = condition;
    node->body = body;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new for loop node.
 *
 * @param init The initialization node.
 * @param condition The condition node.
 * @param update The update node.
 * @param body The loop body.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_for_node(ASTNode* init, ASTNode* condition, ASTNode* update, ASTNode* body) {
    ForNode* node = (ForNode*) malloc(sizeof(ForNode));
    node->base.type = FOR_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->init = init;
    node->condition = condition;
    node->update = update;
    node->body = body;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new function call node.
 *
 * @param name The name node of the function.
 * @param args The arguments node (list).
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_call_node(ASTNode* name, ASTNode* args) {
    CallNode* node = (CallNode*) malloc(sizeof(CallNode));
    node->base.type = CALL_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->function_name = name;
    node->arguments = args;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new simple statement node (e.g., break, continue).
 *
 * @param type The node type (BREAK_NODE or CONTINUE_NODE).
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_simple_stmt_node(NodeType type) {
    ASTNode* node = (ASTNode*) malloc(sizeof(ASTNode));
    node->type = type;
    node->next = NULL;
    node->computed_type = SYM_UNDEFINED;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new return statement node.
 *
 * @param expr The expression to return.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_return_node(ASTNode* expr) {
    ReturnNode* node = (ReturnNode*) malloc(sizeof(ReturnNode));
    node->base.type = RETURN_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->return_expr = expr;
    return (ASTNode*) node;
}

/**
 * @brief Creates a new print statement node.
 *
 * @param str The string literal to print.
 * @return ASTNode* Pointer to the created node.
 */
static inline ASTNode* new_print_node(char* str) {
    PrintNode* node = (PrintNode*) malloc(sizeof(PrintNode));
    node->base.type = PRINT_NODE;
    node->base.next = NULL;
    node->base.computed_type = SYM_UNDEFINED;
    node->string_to_print = str;
    return (ASTNode*) node;
}

#endif // AST_H

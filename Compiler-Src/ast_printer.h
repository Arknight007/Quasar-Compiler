#ifndef AST_PRINTER_H
#define AST_PRINTER_H

#include "ast.h"

/**
 * @brief Prints the Abstract Syntax Tree (AST) recursively.
 *
 * This function traverses the AST starting from the given root node and prints
 * a textual representation of the tree structure to standard output.
 * It uses indentation to show the hierarchy of nodes.
 *
 * @param node The root node of the AST (or subtree) to print.
 */
void print_ast(ASTNode* node);

#endif

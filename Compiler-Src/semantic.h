#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

/**
 * @brief Performs semantic analysis on the AST.
 *
 * This function traverses the AST to check for type correctness,
 * variable declarations, and other semantic rules. It annotates
 * the AST nodes with their computed types.
 *
 * @param ast_root The root of the Abstract Syntax Tree.
 */
void check_semantics(ASTNode* ast_root);

#endif

#ifndef SYMTAB_H
#define SYMTAB_H

/**
 * @brief Enum representing the data types of symbols.
 */
typedef enum {
    SYM_INT,        /**< Integer type. */
    SYM_DUB,        /**< Double (floating point) type. */
    SYM_BOOL,       /**< Boolean type. */
    SYM_UNDEFINED   /**< Undefined or void type. */
} SymbolType;

/**
 * @brief Structure representing a symbol in the symbol table.
 */
typedef struct Symbol {
    char *name;             /**< The name of the symbol (variable). */
    SymbolType type;        /**< The data type of the symbol. */
    struct Symbol *next;    /**< Pointer to the next symbol in the same scope (linked list). */
} Symbol;

/**
 * @brief Initializes the symbol table.
 *
 * Creates the initial global scope.
 */
void symtab_init();

/**
 * @brief Enters a new scope.
 *
 * Pushes a new scope onto the scope stack. Called when entering blocks like function bodies,
 * loops, or if-statements.
 */
void symtab_enter_scope();

/**
 * @brief Exits the current scope.
 *
 * Pops the current scope from the scope stack and frees the memory associated with symbols
 * declared in that scope.
 */
void symtab_exit_scope();

/**
 * @brief Inserts a symbol into the current scope.
 *
 * @param name The name of the symbol to insert.
 * @param type The type of the symbol.
 */
void symtab_insert(char* name, SymbolType type);

/**
 * @brief Looks up a symbol by name.
 *
 * Searches from the current (innermost) scope outwards to the global scope.
 *
 * @param name The name of the symbol to find.
 * @return Symbol* Pointer to the found symbol, or NULL if not found.
 */
Symbol* symtab_lookup(char* name);

#endif // SYMTAB_H

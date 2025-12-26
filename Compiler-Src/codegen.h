#ifndef CODEGEN_H
#define CODEGEN_H

#include "icg.h"

/**
 * @brief Generates x86 assembly code from the Intermediate Code (TAC).
 *
 * This function traverses the list of TAC quadruples and translates each
 * instruction into its equivalent 32-bit x86 assembly code (AT&T syntax).
 * The output is written to a file named 'output.s'.
 *
 * @param tac_head The head of the linked list of TAC quadruples.
 */
void generate_assembly(Quad* tac_head);

#endif // CODEGEN_H

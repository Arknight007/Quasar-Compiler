#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"

#define MAX_SYMBOLS 512

/**
 * @brief Simple symbol list to keep track of variables and strings.
 */
typedef struct {
    char* names[MAX_SYMBOLS]; /**< Array of symbol names. */
    int count;                /**< Current number of symbols. */
} SymbolList;

/**
 * @brief Adds a symbol to the list if it's not already present.
 *
 * @param l Pointer to the SymbolList.
 * @param n Name of the symbol to add.
 */
void add_symbol_if_new(SymbolList* l, char* n) {
    for(int i = 0; i < l->count; i++) {
        if(strcmp(l->names[i], n) == 0) return;
    }
    if(l->count < MAX_SYMBOLS) {
        l->names[l->count++] = strdup(n);
    }
}

/**
 * @brief Converts a TAC address to an assembly string operand.
 *
 * @param a The TAC address.
 * @param b The buffer to store the assembly string.
 */
void get_addr_str(Address a, char* b) {
    switch(a.type) {
        case ADDR_VARIABLE: sprintf(b, "%s", a.value.variable_name); break;
        case ADDR_CONSTANT: sprintf(b, "$%d", a.value.int_constant); break;
        case ADDR_TEMP: sprintf(b, "t%d", a.value.temp_id); break;
        case ADDR_LABEL: sprintf(b, "L%d", a.value.label_id); break;
        default: b[0] = '\0'; break;
    }
}

void generate_assembly(Quad* h) {
    FILE* f = fopen("output.s", "w");
    if(!f) {
        perror("Could not open output.s");
        return;
    }

    SymbolList variables = {.count=0};
    SymbolList strings = {.count=0};
    char tmp[20];
    Quad* c = h;

    // Pass 1: Collect all variables and strings for data section
    while(c) {
        if(c->arg1.type == ADDR_STRING_LITERAL) add_symbol_if_new(&strings, c->arg1.value.variable_name);

        if(c->result.type == ADDR_VARIABLE) add_symbol_if_new(&variables, c->result.value.variable_name);
        if(c->arg1.type == ADDR_VARIABLE) add_symbol_if_new(&variables, c->arg1.value.variable_name);
        if(c->arg2.type == ADDR_VARIABLE) add_symbol_if_new(&variables, c->arg2.value.variable_name);

        if(c->result.type == ADDR_TEMP) { sprintf(tmp, "t%d", c->result.value.temp_id); add_symbol_if_new(&variables, tmp); }
        if(c->arg1.type == ADDR_TEMP) { sprintf(tmp, "t%d", c->arg1.value.temp_id); add_symbol_if_new(&variables, tmp); }
        if(c->arg2.type == ADDR_TEMP) { sprintf(tmp, "t%d", c->arg2.value.temp_id); add_symbol_if_new(&variables, tmp); }

        c = c->next;
    }

    // Generate Data Section (Read-Only)
    if(strings.count > 0) {
        fprintf(f, ".section .rodata\n");
        for(int i = 0; i < strings.count; i++) {
            fprintf(f, ".LC%d:\n    .string \"%s\"\n", i, strings.names[i]);
        }
    }

    // Generate BSS Section (Variables)
    if(variables.count > 0) {
        fprintf(f, "\n.bss\n");
        for(int i = 0; i < variables.count; i++) {
            fprintf(f, "    .comm %s, 4, 4\n", variables.names[i]);
        }
    }

    // Generate Text Section (Code)
    fprintf(f, "\n.text\n.globl _my_program\n_my_program:\n");
    fprintf(f, "    pushl %%ebp\n");
    fprintf(f, "    movl %%esp, %%ebp\n");
    fprintf(f, "    andl $-16, %%esp\n"); // Align stack

    c = h;
    char res[50], a1[50], a2[50];

    // Pass 2: Generate Instructions
    while(c) {
        get_addr_str(c->result, res);
        get_addr_str(c->arg1, a1);
        get_addr_str(c->arg2, a2);

        switch(c->op) {
            case TAC_ASSIGN:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_ADD:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    addl %s, %%eax\n", a2);
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_SUB:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    subl %s, %%eax\n", a2);
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_MUL:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    imull %s, %%eax\n", a2);
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_MOD:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    movl %s, %%ebx\n", a2); // Divisor in EBX
                fprintf(f, "    cdq\n"); // Sign extend EAX into EDX
                fprintf(f, "    idivl %%ebx\n");
                fprintf(f, "    movl %%edx, %s\n", res); // Remainder is in EDX
                break;
            case TAC_EQ:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    cmpl %s, %%eax\n", a2);
                fprintf(f, "    sete %%al\n");
                fprintf(f, "    movzbl %%al, %%eax\n");
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_NEQ:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    cmpl %s, %%eax\n", a2);
                fprintf(f, "    setne %%al\n");
                fprintf(f, "    movzbl %%al, %%eax\n");
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_LT:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    cmpl %s, %%eax\n", a2);
                fprintf(f, "    setl %%al\n");
                fprintf(f, "    movzbl %%al, %%eax\n");
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_GT:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    cmpl %s, %%eax\n", a2);
                fprintf(f, "    setg %%al\n");
                fprintf(f, "    movzbl %%al, %%eax\n");
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_LTE:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    cmpl %s, %%eax\n", a2);
                fprintf(f, "    setle %%al\n");
                fprintf(f, "    movzbl %%al, %%eax\n");
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_GTE:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    cmpl %s, %%eax\n", a2);
                fprintf(f, "    setge %%al\n");
                fprintf(f, "    movzbl %%al, %%eax\n");
                fprintf(f, "    movl %%eax, %s\n", res);
                break;
            case TAC_LABEL:
                fprintf(f, "%s:\n", a1);
                break;
            case TAC_GOTO:
                fprintf(f, "    jmp %s\n", a1);
                break;
            case TAC_IFZ:
                fprintf(f, "    movl %s, %%eax\n", a1);
                fprintf(f, "    testl %%eax, %%eax\n");
                fprintf(f, "    jz %s\n", a2);
                break;
            case TAC_RETURN:
                fprintf(f, "    movl %s, %%eax\n", a1);
                goto end_function;
            case TAC_PRINT_STR: {
                char* l = NULL;
                for(int i = 0; i < strings.count; i++) {
                    if(strcmp(strings.names[i], c->arg1.value.variable_name) == 0) {
                        l = malloc(10);
                        sprintf(l, ".LC%d", i);
                        break;
                    }
                }
                if(l) {
                    fprintf(f, "    pushl $%s\n", l);
                    fprintf(f, "    call _display\n"); // Calls the C helper function
                    fprintf(f, "    addl $4, %%esp\n");
                    free(l);
                }
                break;
            }
            default: break;
        }
        c = c->next;
    }

end_function:
    fprintf(f, "    leave\n");
    fprintf(f, "    ret\n");

    for(int i = 0; i < variables.count; i++) { free(variables.names[i]); }
    for(int i = 0; i < strings.count; i++) { free(strings.names[i]); }
    fclose(f);
    printf("Assembly code generated in output.s\n");
}

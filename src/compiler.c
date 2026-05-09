#include "../headers/compiler.h"

/* ============================================
   UTILITY FUNCTIONS (provided — do not modify)
   ============================================ */

static int check(t_compiler* compiler, t_token_type type) {
    if (!compiler->current) return 0;
    return compiler->current->type == type;
}

static void advance(t_compiler* compiler) {
    compiler->previous = compiler->current;
    if (compiler->current) {
        compiler->current = compiler->current->next;
    }
}

static int match(t_compiler* compiler, t_token_type type) {
    if (check(compiler, type)) {
        advance(compiler);
        return 1;
    }
    return 0;
}

static void expect(t_compiler* compiler, t_token_type type, const char* message) {
    if (!check(compiler, type)) {
        fprintf(stderr, "Compilation Error at line %d: %s\n",
                compiler->current ? compiler->current->line : 0, message);
        compiler->had_error = 1;
        if (compiler->current) {
            advance(compiler);
        }
        return;
    }
    advance(compiler);
}

/* ============================================
   EXPRESSION COMPILATION
   ============================================ */

void compile_primary(t_compiler* compiler) {
    if (match(compiler, TOKEN_INT)) {
        int value = atoi(compiler->previous->lexeme);
        add_push_instruction(compiler->code, value);
    } else if (match(compiler, TOKEN_STRING)) {
        add_var_instruction(compiler->code, OP_PUSH_STR, compiler->previous->lexeme);
    } else if (match(compiler, TOKEN_ID)) {
        add_var_instruction(compiler->code, OP_LOAD_VAR, compiler->previous->lexeme);
    } else if (match(compiler, TOKEN_LPAREN)) {
        compile_expression(compiler);
        expect(compiler, TOKEN_RPAREN, "Expected ')' after expression");
    }
}

void compile_factor(t_compiler* compiler) {
    compile_primary(compiler);
    while (check(compiler, TOKEN_MULT) || check(compiler, TOKEN_DIV)) {
        if (match(compiler, TOKEN_MULT)) {
            compile_primary(compiler);
            add_simple_instruction(compiler->code, OP_MUL);
        } else if (match(compiler, TOKEN_DIV)) {
            compile_primary(compiler);
            add_simple_instruction(compiler->code, OP_DIV);
        }
    }
}

void compile_term(t_compiler* compiler) {
    compile_factor(compiler);
    while (check(compiler, TOKEN_PLUS) || check(compiler, TOKEN_MINUS)) {
        if (match(compiler, TOKEN_PLUS)) {
            compile_factor(compiler);
            add_simple_instruction(compiler->code, OP_ADD);
        } else if (match(compiler, TOKEN_MINUS)) {
            compile_factor(compiler);
            add_simple_instruction(compiler->code, OP_SUB);
        }
    }
}

void compile_comparison(t_compiler* compiler) {
    compile_term(compiler);
    while (check(compiler,TOKEN_LT) || check(compiler,TOKEN_GT) ||
           check(compiler,TOKEN_LTE) || check(compiler,TOKEN_GTE)) {
        if (match(compiler,TOKEN_LT)) {
            compile_term(compiler);
            add_simple_instruction(compiler->code,OP_LT);
        } else if (match(compiler,TOKEN_GT)) {
            compile_term(compiler);
            add_simple_instruction(compiler->code, OP_GT);
        } else if (match(compiler, TOKEN_LTE)) {
            compile_term(compiler);
            add_simple_instruction(compiler->code, OP_LTE);
        } else if (match(compiler, TOKEN_GTE)) {
            compile_term(compiler);
            add_simple_instruction(compiler->code, OP_GTE);
        }
           }
}

void compile_equality(t_compiler* compiler) {
    compile_comparison(compiler);
    while (check(compiler,TOKEN_EQ) || check(compiler,TOKEN_NEQ)) {
        if (match(compiler,TOKEN_EQ)) {
            compile_comparison(compiler);
            add_simple_instruction(compiler->code,OP_EQ);
        } else if (match(compiler,TOKEN_NEQ)) {
            compile_comparison(compiler);
            add_simple_instruction(compiler->code,OP_NEQ);
        }
    }
}

void compile_expression(t_compiler* compiler) {
    compile_equality(compiler);
}

/* ============================================
   STATEMENT COMPILATION
   ============================================ */

void compile_let_statement(t_compiler* compiler) {
    expect(compiler,TOKEN_ID,"Expected variable name");
    char *name=strdup(compiler->previous->lexeme);
    expect(compiler,TOKEN_ASSIGN,"Expected '='");
    compile_expression(compiler);
    expect(compiler,TOKEN_SEMICOLON,"Expected ';'");
    add_var_instruction(compiler->code,OP_STORE_VAR,name);
    free(name);
}

void compile_print_statement(t_compiler* compiler) {
    expect(compiler,TOKEN_LPAREN,"Expected '('");
    compile_expression(compiler);
    if(match(compiler,TOKEN_COMMA)){
        add_simple_instruction(compiler->code,OP_PRINT_NO_NEWLINE);
        while(1){
            add_var_instruction(compiler->code,OP_PUSH_STR," ");
            add_simple_instruction(compiler->code,OP_PRINT_NO_NEWLINE);
            compile_expression(compiler);
            if(match(compiler,TOKEN_COMMA))
                add_simple_instruction(compiler->code,OP_PRINT_NO_NEWLINE);
            else{
                add_simple_instruction(compiler->code,OP_PRINT);
                break;
            }
        }
    }
    else
        add_simple_instruction(compiler->code,OP_PRINT);
    expect(compiler,TOKEN_RPAREN,"Expected ')'");
    expect(compiler,TOKEN_SEMICOLON,"Expected ';'");
}

void compile_if_statement(t_compiler* compiler) {
    expect(compiler,TOKEN_LPAREN,"Expected '('");
    compile_expression(compiler);
    expect(compiler,TOKEN_RPAREN,"Expected ')'");
    int idx=compiler->code->count;
    t_bytecode_instruction *jmp=malloc(sizeof(t_bytecode_instruction));
    jmp->opcode=OP_JUMP_IF_FALSE;
    jmp->operand=0;
    jmp->operand_str=NULL;
    jmp->next=NULL;
    add_instruction(compiler->code,jmp);
    compile_block(compiler);
    get_instruction_at(compiler->code,idx)->operand=compiler->code->count;
}

void compile_while_statement(t_compiler* compiler) {
    int loop_start=compiler->code->count;
    expect(compiler,TOKEN_LPAREN,"Expected '('");
    compile_expression(compiler);
    expect(compiler,TOKEN_RPAREN,"Expected ')'");
    int idx=compiler->code->count;
    t_bytecode_instruction *jmp=malloc(sizeof(t_bytecode_instruction));
    jmp->opcode=OP_JUMP_IF_FALSE;
    jmp->operand=0;
    jmp->operand_str=NULL;
    jmp->next=NULL;
    add_instruction(compiler->code,jmp);
    compile_block(compiler);
    t_bytecode_instruction *back=malloc(sizeof(t_bytecode_instruction));
    back->opcode=OP_JUMP;
    back->operand=loop_start;
    back->operand_str=NULL;
    back->next=NULL;
    add_instruction(compiler->code,back);
    get_instruction_at(compiler->code,idx)->operand=compiler->code->count;
}

void compile_block(t_compiler* compiler) {
    expect(compiler, TOKEN_LBRACE, "Expected '{'");
    while (!check(compiler,TOKEN_RBRACE) && !check(compiler,TOKEN_EOF))
        compile_statement(compiler);
    expect(compiler,TOKEN_RBRACE,"Expected '}'");
}

void compile_statement(t_compiler* compiler) {
    if(match(compiler,TOKEN_LET))
        compile_let_statement(compiler);
    else if (match(compiler, TOKEN_IF))
        compile_if_statement(compiler);
    else if(match(compiler,TOKEN_WHILE))
        compile_while_statement(compiler);
    else if (match(compiler, TOKEN_PRINT))
        compile_print_statement(compiler);
    else if(check(compiler,TOKEN_ID)){
        advance(compiler);
        char *name=strdup(compiler->previous->lexeme);
        expect(compiler,TOKEN_ASSIGN,"Expected '='");
        compile_expression(compiler);
        expect(compiler, TOKEN_SEMICOLON, "Expected ';'");
        add_var_instruction(compiler->code,OP_STORE_VAR,name);
        free(name);
    }
}

/* ============================================
   MAIN COMPILATION FUNCTION
   ============================================ */

t_bytecode* compile(t_token_list* tokens) {
    if (!tokens) return NULL;
    t_compiler compiler;
    compiler.current=tokens->head;
    compiler.previous=NULL;
    compiler.code=create_bytecode();
    while (!check(&compiler,TOKEN_EOF))
        compile_statement(&compiler);
    add_simple_instruction(compiler.code,OP_HALT);
    if(compiler.had_error)
        return NULL;
}

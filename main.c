#include <stdio.h>
#include "../headers/lexer.h"
#include "../headers/token.h"
#include "../headers/compiler.h"

int main() {
    const char* source1 = "let x = 2 + 3;";

    t_token_list* tokens = tokenize(source1);
    print_tokens(tokens);

    printf("avant compile\n");
    t_bytecode* code = compile(tokens);
    printf("apres compile, code=%p\n", (void*)code);
    if (code)
        print_bytecode(code);

    return 0;
}
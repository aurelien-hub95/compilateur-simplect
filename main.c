#include "headers/token.h"
#include "headers/lexer.h"
#include "headers/bytecode.h"
#include "headers/compiler.h"
#include "headers/vm.h"
#include "headers/io_utils.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <source_file>\n", argv[0]);
        return 1;
    }

    // 1. Lire le fichier source
    char* source = read_file(argv[1]);
    if (!source) {
        return 1;
    }

    printf("=== SOURCE CODE ===\n%s\n", source);

    // 2. Analyse lexicale — Partie 1
    printf("=== TOKENIZATION ===\n");
    t_token_list* tokens = tokenize(source);
    print_tokens(tokens);

    // 3. Compilation : tokens → bytecode — Partie 2
    printf("\n=== COMPILATION ===\n");
    t_bytecode* code = compile(tokens);
    if (!code) {
        fprintf(stderr, "Compilation failed\n");
        free_token_list(tokens);
        free(source);
        return 1;
    }
    print_bytecode(code);

    // 4. Exécution (VM)
    printf("=== EXECUTION ===\n");
    t_vm* vm = create_vm();
    int result = execute(vm, code);

    if (result != 0) {
        fprintf(stderr, "Execution failed\n");
    }

    // Nettoyage
    free_bytecode(code);
    free_token_list(tokens);
    free_vm(vm);
    free(source);

    return 0;
}
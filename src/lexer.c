#include "../headers/lexer.h"

// peek_char(): returns the current character without advancing the position
char peek_char(t_lexer* lexer) {
    if (lexer->pos>=lexer->length) {
        return '\0';
    }
    return lexer->source[lexer->pos];
}

// peek_next_char(): returns the next character without advancing the position
char peek_next_char(t_lexer* lexer) {
    if (lexer->pos+1>=lexer->length)
        return '\0';
    return lexer->source[lexer->pos+1];
}

// advance_pos(): moves forward by one character and returns it
char advance_pos(t_lexer* lexer) {
    char c=lexer->source[lexer->pos];
    lexer->pos++;
    if (c=='\n')
        lexer->line++;
    return c;
}

// check_keyword(): checks whether a lexeme is a keyword and returns its token type
t_token_type check_keyword(const char* lexeme) {
    if (strcmp(lexeme,"let")==0) return TOKEN_LET;
    if (strcmp(lexeme,"print")==0) return TOKEN_PRINT;
    if (strcmp(lexeme,"if")==0) return TOKEN_IF;
    if (strcmp(lexeme,"while")==0) return TOKEN_WHILE;
    return TOKEN_ID;
}

// scan_identifier(): scans an identifier or a keyword
t_token* scan_identifier(t_lexer* lexer) {
    if (!isalpha(peek_char(lexer)))
        return NULL;
    int debut = lexer->pos;
    while (isalpha(peek_char(lexer))) {
        advance_pos(lexer);
    }
    int taille=lexer->pos-debut;
    char* lexeme=malloc(taille+1);
    strncpy(lexeme, lexer->source+debut,taille);
    lexeme[taille]='\0';

    t_token_type type=check_keyword(lexeme);
    t_token* token=create_token(type,lexeme,lexer->line);
    free(lexeme);
    return token;
}

// scan_number(): scans an integer literal
t_token* scan_number(t_lexer* lexer) {
    if (!isdigit(peek_char(lexer)))
        return NULL;
    int debut = lexer->pos;
    while (isdigit(peek_char(lexer))) {
        advance_pos(lexer);
    }
    int taille=lexer->pos - debut;
    char* lexeme=malloc(taille + 1);
    strncpy(lexeme, lexer->source+debut,taille);
    lexeme[taille]= '\0';
    t_token* token=create_token(TOKEN_INT, lexeme, lexer->line);
    free(lexeme);
    return token;
}

// scan_string(): scans a string literal
t_token* scan_string(t_lexer* lexer){
    advance_pos(lexer);
    int start=lexer->pos;
    while (peek_char(lexer)!='"' && peek_char(lexer)!='\0') {
        advance_pos(lexer);
    }
    if (peek_char(lexer)=='\0') {
        return create_token(TOKEN_ERROR,"string non finie",lexer->line);
    }
    int length=lexer->pos-start;
    char* lexeme =malloc(length+1);
    strncpy(lexeme,lexer->source+start,length);
    lexeme[length]='\0';
    advance_pos(lexer);
    t_token* token=create_token(TOKEN_STRING,lexeme,lexer->line);
    free(lexeme);
    return token;
}


t_token_list* tokenize(const char* source) {
    t_lexer lexer;
    lexer.source=source;
    lexer.length=strlen(source);
    lexer.pos=0;
    lexer.line=1;
    t_token_list* list=create_token_list();
    while (peek_char(&lexer)!='\0') {
        char c=peek_char(&lexer);
        if (isspace(c)) {
            advance_pos(&lexer);
        }
        else if (isalpha(c)) {
            append_token(list,scan_identifier(&lexer));
        }
        else if (isdigit(c)) {
            append_token(list,scan_number(&lexer));
        }
        else if (c == '"') {
            append_token(list,scan_string(&lexer));
        }
        else if (c == '=') {
            if (peek_next_char(&lexer)=='=') {
                advance_pos(&lexer);
                advance_pos(&lexer);
                append_token(list,create_token(TOKEN_EQ,"==", lexer.line));
            } else {
                advance_pos(&lexer);
                append_token(list,create_token(TOKEN_ASSIGN,"=", lexer.line));
            }
        }
        else if (c=='!') {
            if (peek_next_char(&lexer)=='=') {
                advance_pos(&lexer);
                advance_pos(&lexer);
                append_token(list,create_token(TOKEN_NEQ,"!=", lexer.line));
            }
        }
        else if (c == '<') {
            if (peek_next_char(&lexer)=='=') {
                advance_pos(&lexer);
                advance_pos(&lexer);
                append_token(list,create_token(TOKEN_LTE,"<=",lexer.line));
            } else {
                advance_pos(&lexer);
                append_token(list,create_token(TOKEN_LT,"<",lexer.line));
            }
        }
        else if (c == '>') {
            if (peek_next_char(&lexer)=='=') {
                advance_pos(&lexer);
                advance_pos(&lexer);
                append_token(list,create_token(TOKEN_GTE,">=",lexer.line));
            } else {
                advance_pos(&lexer);
                append_token(list,create_token(TOKEN_GT,">",lexer.line));
            }
        }
        else if (c=='+') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_PLUS,"+",lexer.line));
        }
        else if (c=='-') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_MINUS,"-",lexer.line));
        }
        else if (c=='*') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_MULT,"*",lexer.line));
        }
        else if (c=='/') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_DIV,"/",lexer.line));
        }
        else if (c== '(') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_LPAREN,"(",lexer.line));
        }
        else if (c== ')') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_RPAREN,")",lexer.line));
        }
        else if (c== '{') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_LBRACE,"{",lexer.line));
        }
        else if (c== '}') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_RBRACE,"}",lexer.line));
        }
        else if (c== ';') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_SEMICOLON,";",lexer.line));
        }
        else if (c== ',') {
            advance_pos(&lexer); append_token(list,create_token(TOKEN_COMMA,",",lexer.line));
        }
        else {
            char unknown[2]={c,'\0'};
            advance_pos(&lexer);
            append_token(list,create_token(TOKEN_ERROR, unknown,lexer.line));
        }
    }
    append_token(list,create_token(TOKEN_EOF,"EOF",lexer.line));
    return list;
}

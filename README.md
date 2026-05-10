# Partie 1 – Analyse lexicale

## Résumé

Implémentation d'un analyseur lexical (lexer) en C pour un langage source simplifié.
Le lexer parcourt le code source caractère par caractère et produit une séquence de
tokens classés par catégorie : mots-clés, identifiants, littéraux numériques, chaînes
de caractères, opérateurs et symboles de ponctuation.

Les fonctions implémentées couvrent les 8 suites de tests :
`check_keyword`, `peek_char`, `peek_next_char`, `advance_pos`,
`scan_identifier`, `scan_number`, `scan_string`, et `tokenize`.

Les 56 tests unitaires passent avec succès.

## Répartition du travail

- Aurélien Rigault : implémentation de scan_identifier, scan_string, tokenize
- Maxime Marsaud : implémentation de scan_number, check_keyword, débogage

## Utilisation de l'IA

Nous avons utilisé un assistant IA ponctuellement pour :
- Comprendre le fonctionnement de certaines bibliothèques C utilisées dans le projet
- Nous aider à interpréter des messages d'erreur lors du débogage

L'ensemble du code a été écrit et compris par les deux membres du binôme.

## Bugs connus et limitations

Aucun bug connu. Les 56 tests passent avec succès.

---

# Partie 2 – Compilation en bytecode

## Résumé

Implémentation d'un compilateur en C transformant la liste de tokens produite par le
lexer en une séquence d'instructions bytecode exécutable par la machine virtuelle fournie.

Le compilateur suit une approche de parsing récursif descendant pour gérer la priorité
des opérateurs via une chaîne d'appels : `compile_expression` → `compile_equality` →
`compile_comparison` → `compile_term` → `compile_factor` → `compile_primary`.

Pour construire le bytecode, nous avons utilisé les fonctions fournies dans `bytecode.c` :
`add_push_instruction`, `add_simple_instruction`, `add_var_instruction`,
`add_instruction`, `create_instruction` et `get_instruction_at`.

Les 61 tests unitaires passent avec succès.

## Répartition du travail

- Aurélien Rigault : implémentation de `compile_primary`, `compile_factor`, `compile_term`, `compile`
- Maxime Marsaud : implémentation de `compile_comparison`, `compile_equality`, `compile_expression`, `compile_block`
- Louis Vermeren : implémentation de `compile_let_statement`, `compile_print_statement`, `compile_if_statement`, `compile_while_statement`, `compile_statement`

## Utilisation de l'IA

Nous avons utilisé un assistant IA ponctuellement pour :
- Comprendre le fonctionnement de certaines bibliothèques C utilisées dans le projet
- Nous aider à interpréter certains messages d'erreur lors du débogage

L'ensemble du code a été écrit et compris par les trois membres du groupe.

## Bugs connus et limitations

Aucun bug connu. Les 61 tests passent avec succès.
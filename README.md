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
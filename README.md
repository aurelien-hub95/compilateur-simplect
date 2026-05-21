# simplCT

> Un compilateur pour mini-langage de programmation — module TI202

---

## Vue d'ensemble

**simplCT** prend en entrée un fichier source `.simpl` et produit du bytecode exécuté par une machine virtuelle à pile. Le langage supporte les variables entières, les expressions arithmétiques, les conditions et les boucles.

```
Lecture → Tokenisation → Compilation → Exécution
           (lexer.c)    (compiler.c)     (VM)
```

---

## Architecture

| Module | Fichier | Description |
|---|---|---|
| Lexer | `lexer.c` | Lit le source caractère par caractère et produit une liste chaînée de tokens |
| Compilateur | `compiler.c` | Parcourt les tokens et émet les instructions bytecode correspondantes |
| VM / Bytecode / Env | *(fournis)* | `token`, `bytecode`, `environment`, `vm` |

### Pipeline de compilation

```
compile_expression
  └── compile_equality
        └── compile_comparison
              └── compile_term
                    └── compile_factor
                          └── compile_primary
```

---

## Lancer le projet

```powershell
cmake --build cmake-build-debug
.\cmake-build-debug\simplct.exe input\pgcd.simpl
```

### Programmes de démonstration

```
input/pgcd.simpl       # PGCD de 48 et 36  → résultat attendu : 12
input/fibonacci.simpl  # 10 premiers termes → 1 1 2 3 5 8 13 21 34 55
```

---

## Exemple de langage `.simpl`

```simpl
let a = 48
let b = 36
while b != 0 {
    let r = a - (a / b) * b
    let a = b
    let b = r
}
print a
```

---

## Tests

| Partie | Tests | Statut |
|---|---|---|
| Partie 1 — Lexer | 56 | ✅ 56/56 |
| Partie 2 — Compilateur | 61 | ✅ 61/61 |
| **Total** | **117** | **✅ 117/117** |

---

## Répartition du travail

| Module / Fichier | Responsable | Description |
|---|---|---|
| `lexer.c` | Louis Vermeren | Analyse lexicale et tokenisation complète |
| `compiler.c` — Expressions | Maxime Marsaud | Gestion des priorités mathématiques et logiques |
| `compiler.c` — Instructions | Aurélien Rigault | Gestion des structures de contrôle (`let`, `print`, `if`, `while`) |

---

## Utilisation de l'IA

Un assistant IA a été utilisé ponctuellement pour :
- Comprendre le fonctionnement de certaines bibliothèques C
- Interpréter des messages d'erreur lors du débogage

L'ensemble du code a été écrit et compris par les membres du groupe.

---

## Limitations connues

| Limitation | Description |
|---|---|
| Variables | Limitées aux entiers inférieurs à 1000 (contrainte du module `environment`) |
| Division par zéro | Pas de détection avant exécution |
| Fonctionnalités | Pas de fonctions ni de tableaux |
| Encodage | Les fichiers `.simpl` doivent être en ASCII pur ou UTF-8 sans BOM sous Windows |

---

## Difficultés techniques rencontrées

### 1. Rétro-patch (*Backpatching*)

La gestion des structures de contrôle (`if`, `while`) a été la partie la plus complexe. Émettre un saut conditionnel `OP_JUMP_IF_FALSE` vers une adresse provisoire `0`, puis la corriger *a posteriori* via `get_instruction_at`, a demandé une rigueur absolue pour éviter les décalages d'index dans le bytecode.

### 2. Encodages sous Windows

Des crashs du lexer étaient provoqués par des caractères BOM invisibles et des retours chariots `\r\n` injectés par PowerShell. Résolu en forçant l'encodage `utf8NoBOM` et en adaptant le lexer pour ignorer les `\r`.

---

## Perspectives — simplCT 2.0

| Limitation actuelle | Solution envisagée |
|---|---|
| Table des symboles statique | Table de hachage dynamique pour lever la limite des entiers |
| Sécurité d'exécution | Analyse sémantique pour intercepter les divisions par zéro |
| Richesse du langage | Portée des variables, fonctions, tableaux |
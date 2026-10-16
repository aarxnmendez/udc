0;;
(* - : int = 0 *)
0.;;
(* - : float = 0. *)
(* un comentario es como un espacio en blanco *) "abc";;
(* - : string = "abc" *)
2 + 5 * 3;;
(* - : int = 17 *)
2 + (* 5 **) 3;;
(* - : int = 5 *)
2 + (* 5 *(*esto es un comentario anidado*)*) 3;;
(* - : int = 5 *)
(* 1.5 * 2;; *)
(* Line 1, characters 0-3: *)
(* 1 | 1.5 * 2;; *)
(*     ^^^ *)
(* Error: This expression has type "float" but an expression was expected of type *)
(*          "int" *)
(* Error de tipo: el operador * es para enteros, el elemento 1.5 es float. *)
(* 1.5 *. 2;; *)
(* Line 1, characters 7-8: *)
(* 1 | 1.5 *. 2;; *)
(*            ^ *)
(* Error: This expression has type "int" but an expression was expected of type *)
(*          "float" *)
(*   Hint: Did you mean "2."? *)
(* Error de tipo: el operador *. es para float, el elemento 2 es int. *)
1.5 *. 2.;;
(* - : float = 3. *)
(* 2 - 0.5;; *)
(* Line 1, characters 4-7: *)
(* 1 | 2 - 0.5;; *)
(*         ^^^ *)
(* Error: This expression has type "float" but an expression was expected of type *)
(*          "int" *)
(* Error de tipo: el operador - es para enteros, 0.5 es float. *)
(* 2. - 0.5;; *)
(* Line 1, characters 0-2: *)
(* 1 | 2. - 0.5;; *)
(*     ^^ *)
(* Error: This expression has type "float" but an expression was expected of type *)
(*          "int" *)
(* Error de tipo: el operador - es para enteros, 2. es float. *)
2. -. 2.0;;
(* - : float = 0. *)
(* 2.5 - 0.5;; *)
(* Line 1, characters 0-3: *)
(* 1 | 2.5 - 0.5;; *)
(*     ^^^ *)
(* Error: This expression has type "float" but an expression was expected of type *)
(*          "int" *)
(* Error de tipo: el operador - es para enteros, 2.5 y 0.5 son float. *)
2.5 -. 0.5;;
(* - : float = 2. *)
5 / 2;;
(* - : int = 2 *)
5. /. 2.;;
(* - : float = 2.5 *)
25 mod 3;;
(* - : int = 1 *)
(* 2 ** 3;; *)
(* Line 1, characters 0-1: *)
(* 1 | 2 ** 3;; *)
(*     ^ *)
(* Error: This expression has type "int" but an expression was expected of type *)
(*          "float" *)
(*   Hint: Did you mean "2."? *)
(* Error de tipo: el operador ** es para float, 2 y 3 son int. *)
(* 2. ** 3;; *)
(* Line 1, characters 6-7: *)
(* 1 | 2. ** 3;; *)
(*           ^ *)
(* Error: This expression has type "int" but an expression was expected of type *)
(*          "float" *)
(*   Hint: Did you mean "3."? *)
(* Error de tipo: el operador ** es para float,  3 es int. *)
2. ** 3.;;
(* - : float = 8. *)
2. *. 3. ** 2.;;
(* - : float = 18. *)
(2. *. 3.) ** 2.;;
(* - : float = 36. *)
2. ** 3. ** 2.;;
(* - : float = 512. *)
(2. ** 3.) ** 2.;;
(* - : float = 64. *)
sqrt 2.;;
(* - : float = 1.41421356237309515 *)
(* sqrt 4;; *)
(* Line 1, characters 5-6: *)
(* 1 | sqrt 4;; *)
(*          ^ *)
(* Error: This expression has type "int" but an expression was expected of type *)
(*          "float" *)
(*   Hint: Did you mean "4."? *)
(* Error de tipo: sqrt espera un float, 4 es int. *)
sqrt 2. *. 3.;;
(* - : float = 4.24264068711928566 *)
sqrt (2. *. 3.);;
(* - : float = 2.44948974278317788 *)
2 + 1 = 23 / 7;;
(* - : bool = true *)
2 + 1 <> 23 / 7;;
(* - : bool = false *)
sin 1. ** 2. +. cos 1. ** 2. = 1.;;
(* - : bool = true *)
sqrt 2. ** 2. = 2.;;
(* - : bool = false *)
1 + 2 <= 3;;
(* - : bool = true *)
0.1 +. 0.2 <= 0.3;;
(* - : bool = false *)
3.0 = float_of_int 3;;
(* - : bool = true *)
int_of_float 2.1;;
(* - : int = 2 *)
(* int_of_float -2.9;; *)
(* Line 1, characters 0-12: *)
(* 1 | int_of_float -2.9;; *)
(*     ^^^^^^^^^^^^ *)
(* Error: This expression has type "float -> int" *)
(*        but an expression was expected of type "int" *)
(* Error de tipo: se parsea como (int_of_float) - (2.9), no como int_of_float (-2.9). *)
int_of_float 2.1 + int_of_float (-2.9);;
(* - : int = 0 *)
truncate 2.1 + truncate (-2.9);;
(* - : int = 0 *)
floor 2.1 +. floor (-2.9);;
(* - : float = -1. *)
ceil 2.1 +. ceil (-2.9);;
(* - : float = 1. *)
'A';;
(* - : char = 'A' *)
'0';;
(* - : char = '0' *)
int_of_char 'A';;
(* - : int = 65 *)
char_of_int 66;;
(* - : char = 'B' *)
Char.code 'B';;
(* - : int = 66 *)
Char.chr 67;;
(* - : char = 'C' *)
'\067';;
(* - : char = 'C' *)
'\n';;
(* - : char = '\n' *)
Char.code '\n';;
(* - : int = 10 *)
'\010';;
(* - : char = '\n' *)
'\t';;
(* - : char = '\t' *)
Char.chr (Char.code 'M' + Char.code 'a' - Char.code 'A');;
(* - : char = 'm' *)
Char.lowercase_ascii 'M';;
(* - : char = 'm' *)
Char.uppercase_ascii 'm';;
(* - : char = 'M' *)
Char.lowercase_ascii 'm';;
(* - : char = 'm' *)
Char.uppercase_ascii '0';;
(* - : char = '0' *)
Char.lowercase_ascii '0';;
(* - : char = '0' *)
"this is a string";;
(* - : string = "this is a string" *)
"A";;
(* - : string = "A" *)
"AB";;
(* - : string = "AB" *)
(* 'AB';; *)
(* Line 1, characters 0-1: *)
(* 1 | 'AB';; *)
(*     ^ *)
(* Error: Syntax error *)
(* Error sintactico: un elemento de tipo char solo puede contener un caracter. *)
String.length "longitud";;
(* - : int = 8 *)
(* "1999" + "1";; *)
(* Line 1, characters 0-6: *)
(* 1 | "1999" + "1";; *)
(*     ^^^^^^ *)
(* Error: This expression has type "string" but an expression was expected of type *)
(*          "int" *)
(* Error de tipo: + no esta definido para strings, se usa ^. *)
"1999" ^ "1";;
(* - : string = "19991" *)
int_of_string "1999" + 1;;
(* - : int = 2000 *)
"\065\066";;
(* - : string = "AB" *)
"\t\n";;
(* - : string = "\t\n" *)
010 = 10;;
(* - : bool = true *)
char_of_int 010;;
(* - : char = '\n' *)
string_of_int 10;;
(* - : string = "10" *)
string_of_int 010;;
(* - : string = "10" *)
not true;;
(* - : bool = false *)
true && false;;
(* - : bool = false *)
true || false;;
(* - : bool = true *)
(1 < 2) = false;;
(* - : bool = false *)
not (1 < 2);;
(* - : bool = false *)
'1' < '2';;
(* - : bool = true *)
"1" < "2";;
(* - : bool = true *)
2 < 12;;
(* - : bool = true *)
"2" < "12";;
(* - : bool = false *)
"uno" < "dos";;
(* - : bool = false *)
if 3 = 4 then 0 else 4;;
(* - : int = 4 *)
if 3 = 4 then "0" else "4";;
(* - : string = "4" *)
(* if 3 = 4 then 0 else "4";; *)
(* Line 1, characters 21-24: *)
(* 1 | if 3 = 4 then 0 else "4";; *)
(*                          ^^^ *)
(* Error: This expression has type "string" but an expression was expected of type *)
(*          "int" *)
(* Error de tipo: las ramas del if deben tener el mismo tipo, es este caso una rama es int y la otra es string). *)
(if 3 < 5 then 8 else 10) + 4;;
(* - : int = 12 *)
2.3;;
(* - : float = 2.3 *)
2,3;;
(* - : int * int = (2, 3) *)
(2, 3);;
(* - : int * int = (2, 3) *)
('1', '2');;
(* - : char * char = ('1', '2') *)
(1, '2');;
(* - : int * char = (1, '2') *)
1, ('a', 'b');;
(* - : int * (char * char) = (1, ('a', 'b')) *)
(true, "not false");;
(* - : bool * string = (true, "not false") *)
1, 'a', 'b';;
(* - : int * char * char = (1, 'a', 'b') *)
(1, '1', "1");;
(* - : int * char * string = (1, '1', "1") *)
("1");;
(* - : string = "1" *)
();;
(* - : unit = () *)
(());;
(* - : unit = () *)
0, ();;
(* - : int * unit = (0, ()) *)
[1; 2; 3];;
(* - : int list = [1; 2; 3] *)
[1; 1; 1];;
(* - : int list = [1; 1; 1] *)
[3; 2; 1; 0];;
(* - : int list = [3; 2; 1; 0] *)
['a'; 'b'];;
(* - : char list = ['a'; 'b'] *)
(* ['a'; 2];; *)
(* Line 1, characters 6-7: *)
(* 1 | ['a'; 2];; *)
(*           ^ *)
(* Error: This expression has type "int" but an expression was expected of type *)
(*          "char" *)
(* Error de tipo: todos los elementos de la lista deben ser del mismo tipo, no pueden ser uno un char y otro un int). *)
['0'];;
(* - : char list = ['0'] *)
[1; 2; 3] @ [-1; 11];;
(* - : int list = [1; 2; 3; -1; 11] *)
[];;
(* - : 'a list = [] *)
[1; 2; 3] @ [];;
(* - : int list = [1; 2; 3] *)

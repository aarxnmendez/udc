let maximo = max_int;;
(* val maximo : int = 4611686018427387903 *)

let minimo = min_int;;
(* val minimo : int = -4611686018427387904 *)

minimo + maximo;;
(* - : int = -1 *)

minimo + maximo + 1;;
(* - : int = 0 *)

maximo + 1;;
(* - : int = -4611686018427387904 *)

minimo = maximo + 1;;
(* - : bool = true *)

2 * minimo;;
(* - : int = 0 *)

minimo - 1 = maximo;;
(* - : bool = true *)

2 * maximo;;
(* - : int = -2 *)

let maximo = 1. /. 0.;;
(* val maximo : float = infinity *)

let minimo = -1.0 /. 0.;;
(* val minimo : float = neg_infinity *)

1. /. maximo;;
(* - : float = 0. *)

1. /. minimo;;
(* - : float = -0. *)

1. /. maximo = 1. /. minimo;;
(* - : bool = true *)

0. /. 0.;;
(* - : float = nan *)

maximo +. maximo;;
(* - : float = infinity *)

maximo -. maximo;;
(* - : float = nan *)

-. maximo = minimo;;
(* - : bool = true *)

(* maximo + minimo;; *)
(* Line 1, characters 0-6: *)
(* 1 | maximo + minimo;; *)
(*     ^^^^^^ *)
(* Error: This expression has type "float" but an expression was expected of type *)
(*          "int" *)
(* Error de tipo: + es para int, maximo y minimo son float. *)

not (minimo < maximo);;
(* - : bool = false *)

let not = "no";;
(* val not : string = "no" *)

(* not (minimo < maximo);; *)
(* Line 1, characters 0-3: *)
(* 1 | not (minimo < maximo);; *)
(*     ^^^ *)
(* Error: This expression has type "string" *)
(*        This is not a function; it cannot be applied. *)
(* Error de tipo: not es un string, lo asignamos a "no" en la linea 66, no se puede aplicar como una funcion. *)

Stdlib.not (minimo < maximo);;
(* - : bool = false *)

let not = "si" in not ^ not;;
(* - : string = "sisi" *)

not;;
(* - : string = "no" *)

(function x -> 2 * x);;
(* - : int -> int = <fun> *)

(function x -> 2 * x) (2 + 1);;
(* - : int = 6 *)

(function x -> 2 * x) 2 + 1;;
(* - : int = 5 *)

(function y -> 2 * y) ((function y -> 2 * y) 3);;
(* - : int = 12 *)

let doble = function z -> 2 * z;;
(* val doble : int -> int = <fun> *)

doble 2 + 1;;
(* - : int = 5 *)

doble (doble 3);;
(* - : int = 12 *)

(* doble doble 3;; *)
(* Line 1, characters 0-13: *)
(* 1 | doble doble 3;; *)
(*     ^^^^^^^^^^^^^ *)
(* Error: The function "doble" has type int -> int *)
(*        It is applied to too many arguments *)
(* Line 1, characters 12-13: *)
(* 1 | doble doble 3;; *)
(*                 ^ *)
(*   This extra argument is not expected. *)
(* Error de tipo: doble solo admite un argumento, falta parentesis doble (doble 3). *)

abs (1 - 2);;
(* - : int = 1 *)

abs 1;;
(* - : int = 1 *)

(* abs -1;; *)
(* Line 1, characters 0-3: *)
(* 1 | abs -1;; *)
(*     ^^^ *)
(* Error: This expression has type "int -> int" *)
(*        but an expression was expected of type "int" *)
(* Error de tipo: abs -1 lo interpreta como abs - 1, hay que escribir abs (-1). *)

let abs = function x -> if x >= 0. then x else -. x;;
(* val abs : float -> float = <fun> *)

(* abs 1;; *)
(* Line 1, characters 4-5: *)
(* 1 | abs 1;; *)
(*         ^ *)
(* Error: This expression has type "int" but an expression was expected of type *)
(*          "float" *)
(*   Hint: Did you mean "1."? *)
(* Error de tipo: abs ahora es float -> float, 1 es int. *)

abs 1.5;;
(* - : float = 1.5 *)

Stdlib.abs 1;;
(* - : int = 1 *)

let suma = function (x,y) -> x + y;;
(* val suma : int * int -> int = <fun> *)

2 * suma (2,3) - suma (1,1);;
(* - : int = 8 *)

let sumac = function x -> (function y -> x + y);;
(* val sumac : int -> int -> int = <fun> *)

sumac 3;;
(* - : int -> int = <fun> *)

(sumac 3) 2;;
(* - : int = 5 *)

sumac 3 2;;
(* - : int = 5 *)

suma (3,2) = sumac 3 2;;
(* - : bool = true *)

(* suma 3;; *)
(* Line 1, characters 5-6: *)
(* 1 | suma 3;; *)
(*          ^ *)
(* Error: This expression has type "int" but an expression was expected of type *)
(*          "int * int" *)
(* Error de tipo: suma espera unos parametros de la forma int * int, no un parametro unico. *)

let suma5 = sumac 5;;
(* val suma5 : int -> int = <fun> *)

suma5 10;;
(* - : int = 15 *)

let sumac x = function y -> x + y;;
(* val sumac : int -> int -> int = <fun> *)

sumac 3 2;;
(* - : int = 5 *)

let sumac x y = x + y;;
(* val sumac : int -> int -> int = <fun> *)

sumac 3 2;;
(* - : int = 5 *)

(+);;
(* - : int -> int -> int = <fun> *)

(+) 3 2;;
(* - : int = 5 *)

(<=);;
(* - : 'a -> 'a -> bool = <fun> *)

let adult = (<=) 18;;
(* val adult : int -> bool = <fun> *)

adult 18;;
(* - : bool = true *)

adult 12;;
(* - : bool = false *)

adult 25;;
(* - : bool = true *)

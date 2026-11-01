let curry f x y = f (x, y)

let uncurry f (x, y) = f x y

(* uncurry (+);;
   Predicción: - : int * int -> int = <fun>
   Resultado:  - : int * int -> int = <fun> *)

let sum = (uncurry (+));;
(* Predicción: val sum : int * int -> int = <fun>
   Resultado:  val sum : int * int -> int = <fun> *)

(* sum 1;;
   Predicción: error de tipos, sum espera un par y 1 es un int
   Resultado:  Error: This expression has type int but an expression was
               expected of type int * int *)

(* sum (2,1);;
   Predicción: - : int = 3
   Resultado:  - : int = 3 *)

let g = curry (function p -> 2 * fst p + 3 * snd p);;
(* Predicción: val g : int -> int -> int = <fun>
   Resultado:  val g : int -> int -> int = <fun> *)

(* g (2,5);;
   Predicción: error de tipos, g espera un int y recibe un par
   Resultado:  Error: This expression has type 'a * 'b but an expression was
               expected of type int *)

let h = g 2;;
(* Predicción: val h : int -> int = <fun>
   Resultado:  val h : int -> int = <fun> *)

(* h 1, h 2, h 3;;
   Predicción: - : int * int * int = (7, 10, 13)
   Resultado:  - : int * int * int = (7, 10, 13) *)

let comp f g x = f (g x)

let f = let square x = x * x in comp square ((+) 1);;
(* Predicción: val f : int -> int = <fun>
   Resultado:  val f : int -> int = <fun> *)

(* f 1, f 2, f 3;;
   Predicción: - : int * int * int = (4, 9, 16)
   Resultado:  - : int * int * int = (4, 9, 16) *)

let i x = x

let j (x, _) = x

let k (_, y) = y

let l _ = 0

(* ¿Cuántas funciones se pueden escribir para cada tipo?
   i : 'a -> 'a        Sólo una (la identidad): lo único que se puede
                       devolver de tipo 'a es el propio argumento.
   j : 'a * 'b -> 'a   Sólo una (la primera proyección).
   k : 'a * 'b -> 'b   Sólo una (la segunda proyección).
   l : 'a -> int       Infinitas, pues no se puede usar el argumento (es de
                       tipo 'a) pero se puede devolver cualquier int
                       constante: fun _ -> 0, fun _ -> 1, ... *)

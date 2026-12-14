let pi = 2.0 *. asin 1.0

let e = exp 1.0

let max_int_f = float_of_int max_int

let per = function r -> 2.0 *. pi *. r

let area = function r -> pi *. r *. r

let next_char = function c -> Char.chr (Char.code c + 1)

let abs_f = function x -> Float.abs x

let odd = function x -> x mod 2 <> 0

let next_3_mult = function x -> x + 3 - (x mod 3 + 3) mod 3

let is_letter = function c ->
  ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z')

let string_of_bool = function
  | true -> "verdadero"
  | false -> "falso"
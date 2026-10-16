let pi = 2.0 *. asin 1.0

let e = exp 1.0

let max_int_f = float_of_int max_int

let per r = 2.0 *. pi *. r

let area r = pi *. r *. r

let next_char c = Char.chr (Char.code c + 1)

let abs_f x = Float.abs x

let odd x = x mod 2 <> 0

let next_3_mult x = x + 3 - (x mod 3 + 3) mod 3

let is_letter c =
  ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z')

let string_of_bool b =
  match b with
  | true -> "verdadero"
  | false -> "falso"
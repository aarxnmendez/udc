type nat = Z | S of nat

let rec nat_of_int n =
  if n <= 0 then Z
  else S (nat_of_int (n - 1))

let rec int_of_nat = function
    Z -> 0
  | S n -> 1 + int_of_nat n

let rec add m = function
    Z -> m
  | S n -> S (add m n)

let pred = function
    S n -> n

let rec sub m n =
  match (m, n) with
    (Z, _) -> Z
  | (_, Z) -> m
  | (S m', S n') -> sub m' n'

let rec mult m = function
    Z -> Z
  | S n -> add m (mult m n)

let rec div m n =
  if m < n then Z
  else S (div (sub m n) n)

let rec rem m n =
  if m < n then m
  else rem (sub m n) n

let rec exp m = function
    Z -> S Z
  | S n -> mult m (exp m n)

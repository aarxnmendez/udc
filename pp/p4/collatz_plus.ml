let rec length_and_top n =
  if n = 1 then (1, 1)
  else
    let (l, t) = length_and_top (if n mod 2 = 0 then n / 2 else 3 * n + 1) in
    (l + 1, max n t);;

let rec lengths n =
  if n = 1 then (1, 1)
  else if n mod 2 = 0 then
    let (a, b) = lengths (n / 2) in
    (a + 1, b + 1)
  else
    let (a, b) = lengths ((3 * n + 1) / 2) in
    (a + 2, b + 1);;

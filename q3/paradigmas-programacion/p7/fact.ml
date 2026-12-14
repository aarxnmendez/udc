let fact n =
  let rec aux n =
    if n = 0 then 1 else n * aux (n-1)
  in
  if n < 0 then invalid_arg "fact"
  else aux n

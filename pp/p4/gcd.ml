let rec gcd (x, y) =
  if y = 0 then x
  else if x = 0 then y
  else if x > y then gcd (x - y, y)
  else gcd (x, y - x);;

let rec gcd' (x, y) =
  if y = 0 then x
  else if x = 0 then y
  else if x > y then gcd' (x mod y, y)
  else gcd' (x, y mod x);;

let rec gcd_steps (x, y) =
  if y = 0 then (x, 1)
  else if x = 0 then (y, 1)
  else
    let (g, s) = if x > y then gcd_steps (x mod y, y) else gcd_steps (x, y mod x) in
    (g, s + 1);;

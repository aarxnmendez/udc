let rec sum_to = function 0 -> 0 | n -> n + sum_to(n - 1);;

let rec exp_2 n =
	if n > 0 then 2 * exp_2(n - 1)
	else if n = 0 then 1
	else 0;;

let rec num_digits n =
  let abs_n = abs n in
  if abs_n < 10 then 1
  else 1 + num_digits (abs_n / 10);;

let rec sum_digits n =
	let abs_n = abs n in
	if abs_n < 10 then abs_n
	else abs_n mod 10 + sum_digits (abs_n / 10);;

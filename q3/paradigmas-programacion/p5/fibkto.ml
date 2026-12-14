let rec fibk k n =
  if n < k - 1 then 0
  else if n = k - 1 then 1
  else sum_prev k n 1

and sum_prev k n i =
  if i > k then 0
  else fibk k (n-i) + sum_prev k n (i+1)

let rec fibks_from k i n =
  if fibk k i >= n then ""
  else (if i = 0 then "" else ", ") ^ string_of_int (fibk k i) ^ fibks_from k (i+1) n

let () =
  if Array.length Sys.argv <> 3
  then
    let () = prerr_endline "fibkto: Invalid number of arguments" in
    exit 1
  else print_endline (fibks_from (int_of_string Sys.argv.(1)) 0 (int_of_string Sys.argv.(2)))

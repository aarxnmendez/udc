let rec fib n =
  if n <= 1 then n
  else fib (n-1) + fib (n-2)

let rec fibs_from i n =
  if i > 90 || fib i >= n then ""
  else (if i = 0 then "" else ", ") ^ string_of_int (fib i) ^ fibs_from (i+1) n

let () =
  if Array.length Sys.argv <> 2
  then
    let () = prerr_endline "fibto: Invalid number of arguments" in
    exit 1
  else print_endline (fibs_from 0 (int_of_string Sys.argv.(1)))


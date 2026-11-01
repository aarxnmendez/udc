let rec fibw_from w i =
  if i = String.length w then ""
  else (if w.[i] = '0' then "1" else "01") ^ fibw_from w (i+1)

let fibw w = fibw_from w 0

let rec fibws_from w n =
  if String.length w >= n then ""
  else (if w = "0" then "" else ", ") ^ w ^ fibws_from (fibw w) n

let () =
  if Array.length Sys.argv <> 2
  then
    let () = prerr_endline "fibwto: Invalid number of arguments" in
    exit 1
  else print_endline (fibws_from "0" (int_of_string Sys.argv.(1)))

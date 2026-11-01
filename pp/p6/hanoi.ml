let otro ori des = 6 - ori - des

let mueve (ori, des) =
  match (ori, des) with
    (1, 2) -> "1-->2   3\n"
  | (2, 3) -> "1   2-->3\n"
  | (1, 3) -> "1---2-->3\n"
  | (2, 1) -> "1<--2   3\n"
  | (3, 2) -> "1   2<--3\n"
  | (3, 1) -> "1<--2---3\n"
  | _ -> invalid_arg "mueve"

let rec hanoi n ori des =
  (* n número de discos, 1 <= ori <= 3, 1 <= dest <= 3, ori <> des *)
  if n = 0 then ""
  else
    let otro = otro ori des in
    hanoi (n-1) ori otro ^ mueve (ori, des) ^ hanoi (n-1) otro des

let hanoi n ori des =
  if n = 0 || ori = des then ""
  else hanoi n ori des

let print_hanoi n ori des =
  if n < 0 || ori < 1 || ori > 3 || des < 1 || des > 3
  then print_endline "**ERROR**"
  else print_endline ("=========\n" ^
                      hanoi n ori des ^
                      "=========")

let crono f x =
  let t = Sys.time () in
  let _ = f x in
  Sys.time () -. t

let rec n_hanoi_mov n nd ori des =
  let mitad = 1 lsl (nd - 1) in
  let otro = otro ori des in
  if n < mitad then n_hanoi_mov n (nd-1) ori otro
  else if n = mitad then (ori, des)
  else n_hanoi_mov (n - mitad) (nd-1) otro des

(* Experimento con hanoi (tiempo de CPU en segundos, compilado con ocamlopt):

   crono (fun n -> String.length (hanoi n 1 3)) n

   n = 20 -> 0.047
   n = 21 -> 0.069
   n = 22 -> 0.136
   n = 23 -> 0.287
   n = 24 -> 0.596
   n = 25 -> 1.284

   Cada vez que se añade un disco el tiempo se multiplica aproximadamente
   por 2 (de 22 en adelante: 0.136, 0.287, 0.596, 1.284), así que los
   resultados avalan la complejidad teórica O(2^n).

   Experimento con n_hanoi_mov:

   crono (fun () -> n_hanoi_mov max_int (Sys.int_size - 1) 3 2) ()
   -> 0.000001

   Incluso en el peor caso ,62 discos, el tiempo es practicamente nulo, lo
   que avala la complejidad O(nd): la función hace una única llamada
   recursiva por disco y no enumera los movimientos anteriores. *)

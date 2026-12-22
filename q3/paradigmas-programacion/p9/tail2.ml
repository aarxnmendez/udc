(* Pueden implementarse con TMC front y compress, porque su llamada recursiva
   está dentro de un constructor (h :: ...). fold_right no, porque aplica una
   función cualquiera f al resultado de la llamada recursiva. *)

let[@tail_mod_cons] rec front = function
    [] -> raise (Failure "front")
  | [_] -> []
  | h::t -> h :: front t

let[@tail_mod_cons] rec compress = function
    h1::h2::t ->
      if h1 = h2 then compress (h2::t)
      else h1 :: compress (h2::t)
  | l -> l

let fold_right f l acc =
  List.fold_left (fun acc x -> f x acc) acc (List.rev l)

(* Tiempos con 10_000_000 de elementos (acumulador y List.rev / TMC):
   front: 0.209 s / 0.095 s     compress: 0.137 s / 0.095 s

   Las dos son terminales, pero las de TMC son unas 1.5-2 veces más rápidas
   y más sencillas: no recorren la lista dos veces (acumular y List.rev). *)

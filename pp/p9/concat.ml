(* Las versiones del examen (con List.append acc h) son lentas porque
   List.append acc h copia toda la lista acc, que va creciendo en cada paso:
   se copian 1, 2, 3, ..., n elementos y el coste total es cuadrático.
   Con 50_000 listas: 8.75 s frente a 0.0013 s de List.concat. *)

(* Más eficiente que con fold_left porque concatena de derecha a izquierda:
   List.append h acc sólo recorre h (la lista pequeña), así que cada elemento
   se copia una sola vez y el coste es lineal (0.0007 s). *)
let concat' l = List.fold_right List.append l []

let concat'' l =
  let rec aux acc = function
      [] -> List.rev acc
    | h::t -> aux (List.rev_append h acc) t
  in aux [] l

let rec sublists = function
    [] -> [[]]
  | h::t ->
      let s = sublists t in
      List.append s (List.map (fun l -> h :: l) s)

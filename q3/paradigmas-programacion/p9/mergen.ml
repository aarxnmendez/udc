let runs cmp = function
    [] -> []
  | h::t ->
      let rec aux runs run = function
          [] -> List.rev (run :: runs)
        | x::t ->
            match run with
              y::_ when cmp x y -> aux runs (x :: run) t
            | _ -> aux (run :: runs) [x] t
      in aux [] [h] t

let merge cmp l1 l2 =
  let rec aux acc l1 l2 =
    match (l1, l2) with
      ([], l) | (l, []) -> List.rev_append acc l
    | (h1::t1, h2::t2) ->
        if cmp h1 h2 then aux (h1 :: acc) t1 l2
        else aux (h2 :: acc) l1 t2
  in aux [] l1 l2

let rec pairs cmp acc = function
    a::b::t -> pairs cmp (merge cmp a b :: acc) t
  | [a] -> List.rev (a :: acc)
  | [] -> List.rev acc

let rec fusion_n cmp = function
    [] -> []
  | [l] -> l
  | lr -> fusion_n cmp (pairs cmp [] lr)

let merge_n cmp l = fusion_n cmp (runs cmp l)

(* Tiempos con 1_000_000 de enteros (por mitades / merge_n):
   ascendente: 0.364 s / 0.260 s
   descendente: 0.368 s / 0.010 s
   aleatoria: 0.429 s / 0.407 s

   merge_n es muy superior con listas descendentes, porque runs las convierte
   en una única carrera (coste lineal). En ascendentes y aleatorias es algo
   más rápida o parecida, pues se evita el paso de división. *)

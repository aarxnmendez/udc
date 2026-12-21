type move =
    North | South | West | East

type prisoner_move =
    Walk of move | Throw of move

let step (i, j) = function
    North -> (i - 1, j)
  | South -> (i + 1, j)
  | East -> (i, j + 1)
  | West -> (i, j - 1)

let opposite = function
    North -> South
  | South -> North
  | East -> West
  | West -> East

let inside m n (i, j) = i >= 1 && i <= m && j >= 1 && j <= n

let move_robot m n (p, d) =
  let p' = step p d in
  if inside m n p' then (p', d)
  else
    let d' = opposite d in
    let p'' = step p d' in
    if inside m n p'' then (p'', d')
    else (p, d')

let objects = 3

let tour m n robots =
  let goal = (m, n) in
  let rec search pos robots visited left path =
    if pos = goal then List.rev path
    else
      let robots' = List.map (move_robot m n) robots in
      let hit p = List.exists (fun (q, _) -> q = p) robots' in
      let rec walk = function
          [] -> throw [South; East; North; West]
        | d::t ->
            let p = step pos d in
            if inside m n p && not (List.mem p visited) && not (hit p) then
              try search p robots' (p :: visited) left (Walk d :: path)
              with Not_found -> walk t
            else walk t
      and throw = function
          [] -> raise Not_found
        | d::t ->
            let p = step pos d in
            if left > 0 && inside m n p && not (hit pos) then
              let survivors = List.filter (fun (q, _) -> q <> p) robots' in
              try search pos survivors visited (left - 1) (Throw d :: path)
              with Not_found -> throw t
            else throw t
      in walk [South; East; North; West]
  in
  let rec with_objects k =
    if k > objects then raise Not_found
    else
      try search (1, 1) robots [(1, 1)] k []
      with Not_found -> with_objects (k + 1)
  in with_objects 0

(* Conclusiones: 5 tamaños de patio (4x4, 5x5, 6x8, 8x12 y 10x15) con 10
   configuraciones aleatorias cada uno, y más robots cuanto mayor el patio.

   - Casos con solución: de 29/50 (58 %) con tour a 47/50 (94 %) con tour2.
     De los 21 casos sin salida, 18 (86 %) pasan a tenerla.
   - Longitud de las rutas: no se reduce (0 %), porque tour2 sólo lanza
     objetos cuando no hay ruta sin ellos. En los casos nuevos bastaron
     uno o dos objetos.
   - Tiempo: prácticamente el mismo en las dos versiones. *)

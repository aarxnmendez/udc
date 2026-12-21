type move =
    North | South | West | East

let move_to_string = function
    North -> "North"
  | South -> "South"
  | East -> "East"
  | West -> "West"

let print_tour l =
  let rec aux = function
      [] -> ""
    | h::t -> move_to_string h ^ " " ^ aux t
  in print_endline (aux l)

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

let tour m n robots =
  let goal = (m, n) in
  let rec search pos robots visited path =
    if pos = goal then List.rev path
    else
      let robots' = List.map (move_robot m n) robots in
      let free p =
        inside m n p
        && not (List.mem p visited)
        && not (List.exists (fun (q, _) -> q = p) robots')
      in
      let rec try_moves = function
          [] -> raise Not_found
        | d::t ->
            let p = step pos d in
            if free p then
              try search p robots' (p :: visited) (d :: path)
              with Not_found -> try_moves t
            else try_moves t
      in try_moves [South; East; North; West]
  in search (1, 1) robots [(1, 1)] []

type 'a g_tree =
    Gt of 'a * 'a g_tree list

type 'a t = 'a g_tree

let leaf_tree x = Gt (x, [])

let root (Gt (x, _)) = x

let branches (Gt (_, l)) = l

let rec size (Gt (_, l)) =
  List.fold_left (fun n t -> n + size t) 1 l

let rec height (Gt (_, l)) =
  1 + List.fold_left (fun h t -> max h (height t)) 0 l

let preorder t =
  let rec aux acc (Gt (x, l)) = x :: List.fold_right (fun t acc -> aux acc t) l acc
  in aux [] t

let postorder t =
  let rec aux acc (Gt (x, l)) = List.fold_right (fun t acc -> aux acc t) l (x :: acc)
  in aux [] t

let breadth t =
  let rec aux acc front back =
    match front, back with
      [], [] -> List.rev acc
    | [], _ -> aux acc (List.rev back) []
    | Gt (x, l) :: f, _ -> aux (x :: acc) f (List.rev_append l back)
  in aux [] [t] []

let leaves t =
  let rec aux acc = function
      Gt (x, []) -> x :: acc
    | Gt (_, l) -> List.fold_right (fun t acc -> aux acc t) l acc
  in aux [] t

let rec find_in_depth p (Gt (x, l)) =
  if p x then x
  else
    let rec aux = function
        [] -> raise Not_found
      | t :: r -> try find_in_depth p t with Not_found -> aux r
    in aux l

let breadth_find p t =
  let rec aux front back =
    match front, back with
      [], [] -> raise Not_found
    | [], _ -> aux (List.rev back) []
    | Gt (x, l) :: f, _ -> if p x then x else aux f (List.rev_append l back)
  in aux [t] []

let rec exists p (Gt (x, l)) = p x || List.exists (exists p) l

let rec for_all p (Gt (x, l)) = p x && List.for_all (for_all p) l

let rec map f (Gt (x, l)) = let y = f x in Gt (y, List.map (map f) l)

let rec mirror (Gt (x, l)) = Gt (x, List.rev_map mirror l)

let rec from_bin t =
  if BinTree.is_empty t then raise (Failure "from_bin")
  else
    let l = List.filter (fun b -> not (BinTree.is_empty b))
              [BinTree.left_branch t; BinTree.right_branch t]
    in Gt (BinTree.root t, List.map from_bin l)

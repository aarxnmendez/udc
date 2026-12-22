type 'a bin_tree =
    Empty
  | Node of 'a bin_tree * 'a * 'a bin_tree

type 'a t =
  'a bin_tree

let empty = Empty

let is_empty = function
    Empty -> true
  | Node _ -> false

let leaf_tree x = Node (Empty, x, Empty)

let comb x l r = Node (l, x, r)

let root = function
    Empty -> raise (Failure "root")
  | Node (_, x, _) -> x

let left_branch = function
    Empty -> raise (Failure "left_branch")
  | Node (l, _, _) -> l

let right_branch = function
    Empty -> raise (Failure "right_branch")
  | Node (_, _, r) -> r

let rec size = function
    Empty -> 0
  | Node (l, _, r) -> 1 + size l + size r

let rec height = function
    Empty -> 0
  | Node (l, _, r) -> 1 + max (height l) (height r)

let preorder t =
  let rec aux acc = function
      Empty -> acc
    | Node (l, x, r) -> x :: aux (aux acc r) l
  in aux [] t

let inorder t =
  let rec aux acc = function
      Empty -> acc
    | Node (l, x, r) -> aux (x :: aux acc r) l
  in aux [] t

let postorder t =
  let rec aux acc = function
      Empty -> acc
    | Node (l, x, r) -> aux (aux (x :: acc) r) l
  in aux [] t

let breadth t =
  let rec aux acc front back =
    match front, back with
      [], [] -> List.rev acc
    | [], _ -> aux acc (List.rev back) []
    | Empty :: f, _ -> aux acc f back
    | Node (l, x, r) :: f, _ -> aux (x :: acc) f (r :: l :: back)
  in aux [] [t] []

let leaves t =
  let rec aux acc = function
      Empty -> acc
    | Node (Empty, x, Empty) -> x :: acc
    | Node (l, _, r) -> aux (aux acc r) l
  in aux [] t

let rec find_in_depth p = function
    Empty -> raise Not_found
  | Node (l, x, r) ->
      if p x then x
      else try find_in_depth p l with Not_found -> find_in_depth p r

let rec exists p = function
    Empty -> false
  | Node (l, x, r) -> p x || exists p l || exists p r

let rec for_all p = function
    Empty -> true
  | Node (l, x, r) -> p x && for_all p l && for_all p r

let rec map f = function
    Empty -> Empty
  | Node (l, x, r) -> let y = f x in Node (map f l, y, map f r)

let rec mirror = function
    Empty -> Empty
  | Node (l, x, r) -> Node (mirror r, x, mirror l)

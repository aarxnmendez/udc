let hd = function
    [] -> raise (Failure "hd")
  | h::_ -> h

let tl = function
    [] -> raise (Failure "tl")
  | _::t -> t

let rec last = function
    [] -> raise (Failure "last")
  | [x] -> x
  | _::t -> last t

let rec length = function
    [] -> 0
  | _::t -> 1 + length t

let length' l =
  let rec aux acc = function
      [] -> acc
    | _::t -> aux (acc + 1) t
  in aux 0 l

let rec compare_lengths l1 l2 =
  match (l1, l2) with
    ([], []) -> 0
  | ([], _) -> -1
  | (_, []) -> 1
  | (_::t1, _::t2) -> compare_lengths t1 t2

let rec append l1 l2 =
  match l1 with
    [] -> l2
  | h::t -> h :: append t l2

let rec rev_append l1 l2 =
  match l1 with
    [] -> l2
  | h::t -> rev_append t (h :: l2)

let rev l = rev_append l []

let rec concat = function
    [] -> []
  | h::t -> append h (concat t)

let flatten = concat

let init len f =
  if len < 0 then raise (Invalid_argument "List.init")
  else
    let rec aux i acc =
      if i = len then rev acc
      else aux (i + 1) (f i :: acc)
    in aux 0 []

let nth l n =
  if n < 0 then raise (Invalid_argument "List.nth")
  else
    let rec aux l n =
      match l with
        [] -> raise (Failure "nth")
      | h::t -> if n = 0 then h else aux t (n - 1)
    in aux l n

let rec map f = function
    [] -> []
  | h::t -> let r = f h in r :: map f t

let rev_map f l =
  let rec aux acc = function
      [] -> acc
    | h::t -> aux (f h :: acc) t
  in aux [] l

let rec map2 f l1 l2 =
  match (l1, l2) with
    ([], []) -> []
  | (h1::t1, h2::t2) -> let r = f h1 h2 in r :: map2 f t1 t2
  | _ -> raise (Invalid_argument "List.map2")

let rec combine l1 l2 =
  match (l1, l2) with
    ([], []) -> []
  | (h1::t1, h2::t2) -> (h1, h2) :: combine t1 t2
  | _ -> raise (Invalid_argument "List.combine")

let rec split = function
    [] -> ([], [])
  | (a, b)::t -> let (l1, l2) = split t in (a :: l1, b :: l2)

let rec find p = function
    [] -> raise Not_found
  | h::t -> if p h then h else find p t

let rec filter p = function
    [] -> []
  | h::t -> if p h then h :: filter p t else filter p t

let filter' p l =
  let rec aux acc = function
      [] -> rev acc
    | h::t -> if p h then aux (h :: acc) t else aux acc t
  in aux [] l

let rec partition p = function
    [] -> ([], [])
  | h::t ->
      let (yes, no) = partition p t in
      if p h then (h :: yes, no) else (yes, h :: no)

let partition' p l =
  let rec aux yes no = function
      [] -> (rev yes, rev no)
    | h::t -> if p h then aux (h :: yes) no t else aux yes (h :: no) t
  in aux [] [] l

let rec for_all p = function
    [] -> true
  | h::t -> p h && for_all p t

let rec exists p = function
    [] -> false
  | h::t -> p h || exists p t

let rec mem x = function
    [] -> false
  | h::t -> h = x || mem x t

let rec take n l =
  if n <= 0 then []
  else
    match l with
      [] -> []
    | h::t -> h :: take (n - 1) t

let rec drop n l =
  if n <= 0 then l
  else
    match l with
      [] -> []
    | _::t -> drop (n - 1) t

let rec fold_left f acc = function
    [] -> acc
  | h::t -> fold_left f (f acc h) t

let rec fold_right f l acc =
  match l with
    [] -> acc
  | h::t -> f h (fold_right f t acc)

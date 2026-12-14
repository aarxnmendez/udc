let front l =
  let rec aux acc = function
      [] -> raise (Failure "front")
    | [_] -> List.rev acc
    | h::t -> aux (h :: acc) t
  in aux [] l

let compress l =
  let rec aux acc = function
      h1::h2::t ->
        if h1 = h2 then aux acc (h2::t)
        else aux (h1 :: acc) (h2::t)
    | l -> List.rev_append acc l
  in aux [] l

let fold_right f l acc =
  List.fold_left (fun acc x -> f x acc) acc (List.rev l)

let i_prod l = List.fold_left ( * ) 1 l

let f_prod l = List.fold_left ( *. ) 1.0 l

let lmin = function
  [] -> raise (Failure "lmin")
  | h::t -> List.fold_left min h t

let lmin_lmax = function
  [] -> raise (Failure "lmin_lmax")
  | h::t -> List.fold_left (fun (mn, mx) x -> (min mn x, max mx x)) (h, h) t

let last = function
  [] -> raise (Failure "last")
  | h::t -> List.fold_left (fun _ x -> x) h t

let rev l = List.fold_left (fun acc x -> x::acc) [] l

let rev_append l1 l2 = List.fold_left (fun acc x -> x::acc) l2 l1

let rev_map f l = List.fold_left (fun acc x -> f x :: acc) [] l

let concat sl = List.fold_left (^) "" sl

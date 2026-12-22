open BinTree

let is_bst ord t =
  let rec aux lo hi t =
    is_empty t ||
    let x = root t in
    (match lo with None -> true | Some a -> ord a x) &&
    (match hi with None -> true | Some b -> ord x b) &&
    aux lo (Some x) (left_branch t) &&
    aux (Some x) hi (right_branch t)
  in aux None None t

let rec mem ord x t =
  if is_empty t then false
  else
    let r = root t in
    if ord x r then mem ord x (left_branch t)
    else if ord r x then mem ord x (right_branch t)
    else true

let rec add ord x t =
  if is_empty t then leaf_tree x
  else
    let r = root t in
    if ord x r then comb r (add ord x (left_branch t)) (right_branch t)
    else if ord r x then comb r (left_branch t) (add ord x (right_branch t))
    else t

let rec min_elt t =
  let l = left_branch t in
  if is_empty l then root t else min_elt l

let rec remove ord x t =
  if is_empty t then t
  else
    let r = root t and l = left_branch t and rt = right_branch t in
    if ord x r then comb r (remove ord x l) rt
    else if ord r x then comb r l (remove ord x rt)
    else if is_empty l then rt
    else if is_empty rt then l
    else
      let m = min_elt rt in
      comb m l (remove ord m rt)

type 'a a_tree = 'a option array
type 'a t = 'a a_tree

let from_bin t =
  let a = Array.make (1 lsl BinTree.height t - 1) None in
  let rec fill i t =
    if not (BinTree.is_empty t) then begin
      a.(i) <- Some (BinTree.root t);
      fill (2 * i + 1) (BinTree.left_branch t);
      fill (2 * i + 2) (BinTree.right_branch t)
    end
  in fill 0 t; a

let fold_tree f acc a =
  let acc = ref acc and i = ref 0 in
  while !i < Array.length a do
    (match a.(!i) with
       None -> ()
     | Some x -> acc := f !acc x);
    i := !i + 1
  done;
  !acc

let size a = fold_tree (fun n _ -> n + 1) 0 a

let height a =
  let nodes = ref 0 in
  for i = 0 to Array.length a - 1 do
    if a.(i) <> None then nodes := i + 1
  done;
  let h = ref 0 in
  while !nodes > 0 do
    h := !h + 1;
    nodes := !nodes / 2
  done;
  !h

let mem x a =
  try
    for i = 0 to Array.length a - 1 do
      if a.(i) = Some x then raise Exit
    done;
    false
  with Exit -> true

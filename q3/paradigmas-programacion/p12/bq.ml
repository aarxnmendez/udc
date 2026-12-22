open BinTree

let breadth t =
  let q = new Queue.queue in
  let rec aux acc =
    match q#pop with
      None -> List.rev acc
    | Some t ->
        if is_empty t then aux acc
        else begin
          q#push (left_branch t);
          q#push (right_branch t);
          aux (root t :: acc)
        end
  in q#push t; aux []

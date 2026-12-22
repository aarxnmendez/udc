
class ['a] queue = object (self)
  val mutable front = []
  val mutable back = []
  method push (e : 'a) =
    back <- e::back
  method peek =
    match front, back with
      h::t, _ -> Some h
    | [], [] -> None
    | [], _ ->
        front <- List.rev back;
        back <- [];
        self#peek
  method pop =
    match front, back with
      h::t, _ -> front <- t; Some h
    | [], [] -> None
    | [], _ ->
        front <- List.rev back;
        back <- [];
        self#pop
end

class ['a] queue' = object (self)
  inherit ['a] queue
  method private push_front (e : 'a) =
    front <- e::front
  method private pop_back =
    match back, front with
      h::t, _ -> back <- t; Some h
    | [], [] -> None
    | [], _ ->
        back <- List.rev front;
        front <- [];
        self#pop_back
  method rotate_left k =
    for _ = 1 to k do
      match self#pop with
        None -> ()
      | Some e -> self#push e
    done
  method rotate_right k =
    for _ = 1 to k do
      match self#pop_back with
        None -> ()
      | Some e -> self#push_front e
    done
end

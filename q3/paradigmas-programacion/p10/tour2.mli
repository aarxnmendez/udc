
type move =
    North | South | West | East

type prisoner_move =
    Walk of move | Throw of move

val tour :
    int -> int -> ((int * int) * move) list -> prisoner_move list


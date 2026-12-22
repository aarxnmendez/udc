type 'a a_tree = 'a option array
type 'a t = 'a a_tree

val from_bin : 'a BinTree.t -> 'a t
val fold_tree : ('acc -> 'a -> 'acc) -> 'acc -> 'a t -> 'acc
val size : 'a t -> int
val height : 'a t -> int
val mem : 'a -> 'a t -> bool


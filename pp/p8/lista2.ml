type 'a lista = Nil | Cons of 'a * 'a lista

let lista_of_list l = List.fold_right (fun x acc -> Cons (x, acc)) l Nil

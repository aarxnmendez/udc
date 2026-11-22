package e3;

import java.util.Collection;
import java.util.Iterator;

public interface Bag<E> extends Collection<E> {

  boolean add (E e);
  boolean addAll (Collection<? extends E> c);
  void clear ();
  boolean contains (Object o);
  boolean isEmpty ();
  Iterator<E> iterator ();
  int size ();
  E extract ();
  void emptyIn (Bag<? super E> b);
}

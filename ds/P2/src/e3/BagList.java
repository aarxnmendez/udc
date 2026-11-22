package e3;

import java.util.List;
import java.util.Random;
import java.util.Iterator;
import java.util.ArrayList;
import java.util.Collection;
import java.util.Collections;
import java.util.NoSuchElementException;

public class BagList<E> implements Bag<E> {

  private final List<E> elements = new ArrayList<>();
  private final Random random = new Random();

  @Override
  public boolean add (E e) { return elements.add(e); }

  @Override
  public boolean addAll (Collection<? extends E> c) {
    return elements.addAll(c);
  }

  @Override
  public boolean remove (Object o) { return elements.remove(o); }

  @Override
  public boolean removeAll (Collection<?> c) { return elements.removeAll(c); }

  @Override
  public boolean retainAll (Collection<?> c) { return elements.retainAll(c); }

  @Override
  public void clear () { elements.clear(); }

  @Override
  public boolean contains (Object o) { return elements.contains(o); }

  @Override
  public boolean containsAll (Collection<?> c) {
    return elements.containsAll(c);
  }

  @Override
  public boolean isEmpty () { return elements.isEmpty(); }

  @Override
  public int size () { return elements.size(); }

  @Override
  public Iterator<E> iterator () { return elements.iterator(); }

  @Override
  public Object[] toArray () { return elements.toArray(); }

  @Override
  public <T> T[] toArray (T[] a) { return elements.toArray(a); }

  @Override
  public String toString () { return elements.toString(); }

  @Override
  public E extract () {
    if (elements.isEmpty()) {
      throw new NoSuchElementException("The bag is empty");
    }
    int last = elements.size() - 1;
    Collections.swap(elements, random.nextInt(elements.size()), last);
    return elements.remove(last);
  }

  @Override
  public void emptyIn (Bag<? super E> b) {
    if (b == this) return;
    b.addAll(elements);
    elements.clear();
  }
}

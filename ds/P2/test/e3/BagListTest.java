package e3;

import java.util.Map;
import java.util.List;
import java.util.HashMap;
import java.util.Iterator;
import java.util.ArrayList;
import java.util.Collection;
import java.util.Collections;
import java.util.NoSuchElementException;

import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

class BagListTest {

  private Bag<Integer> bagOf (Integer... values) {
    Bag<Integer> bag = new BagList<>();
    for (Integer v : values) { bag.add(v); }
    return bag;
  }

  @Test
  void nuevaBolsaVacia () {
    Bag<String> bag = new BagList<>();

    assertTrue(bag.isEmpty());
    assertEquals(0, bag.size());
    assertFalse(bag.iterator().hasNext());
  }

  @Test
  void addDevuelveTrueYAumentaTamano () {
    Bag<String> bag = new BagList<>();

    assertTrue(bag.add("a"));
    assertTrue(bag.add("a"));

    assertFalse(bag.isEmpty());
    assertEquals(2, bag.size());
  }

  @Test
  void addAllAnadeTodosLosElementos () {
    Bag<Number> bag = new BagList<>();
    bag.add(1);

    assertTrue(bag.addAll(List.of(2, 3)));
    assertTrue(bag.addAll(List.of(4.5)));

    assertEquals(4, bag.size());
    assertTrue(bag.contains(3));
    assertTrue(bag.contains(4.5));
  }

  @Test
  void addAllColeccionVaciaNoCambiaLaBolsa () {
    Bag<Integer> bag = bagOf(1);

    assertFalse(bag.addAll(List.of()));
    assertEquals(1, bag.size());
  }

  @Test
  void clearVaciaLaBolsa () {
    Bag<Integer> bag = bagOf(1, 2, 3);

    bag.clear();

    assertTrue(bag.isEmpty());
    assertEquals(0, bag.size());
  }

  @Test
  void contains () {
    Bag<String> bag = new BagList<>();
    bag.add("a");
    bag.add(null);

    assertTrue(bag.contains("a"));
    assertTrue(bag.contains(null));
    assertFalse(bag.contains("b"));
    assertFalse(bag.contains(1));
  }

  @Test
  void iteratorRecorreTodosLosElementos () {
    Bag<Integer> bag = bagOf(1, 2, 2, 3);

    List<Integer> recorridos = new ArrayList<>();
    Iterator<Integer> it = bag.iterator();
    while (it.hasNext()) { recorridos.add(it.next()); }
    Collections.sort(recorridos);

    assertEquals(List.of(1, 2, 2, 3), recorridos);
  }

  @Test
  void iteratorRemoveEliminaDeLaBolsa () {
    Bag<Integer> bag = bagOf(1, 2, 3);

    Iterator<Integer> it = bag.iterator();
    it.next();
    it.remove();

    assertEquals(2, bag.size());
  }

  @Test
  void extractSacaUnElementoQueEstabaYLoElimina () {
    Bag<Integer> bag = bagOf(1, 2, 3);

    int extraido = bag.extract();

    assertTrue(List.of(1, 2, 3).contains(extraido));
    assertEquals(2, bag.size());
    assertFalse(bag.contains(extraido));
  }

  @Test
  void extractRespetaLosRepetidos () {
    Bag<Integer> bag = bagOf(7, 7);

    assertEquals(7, bag.extract());
    assertTrue(bag.contains(7));
    assertEquals(7, bag.extract());
    assertTrue(bag.isEmpty());
  }

  @Test
  void extractAgotaTodosLosElementos () {
    Bag<Integer> bag = bagOf(1, 2, 3, 4, 5);

    List<Integer> extraidos = new ArrayList<>();
    while (!bag.isEmpty()) { extraidos.add(bag.extract()); }
    Collections.sort(extraidos);

    assertEquals(List.of(1, 2, 3, 4, 5), extraidos);
  }

  @Test
  void extractEnBolsaVaciaLanzaExcepcion () {
    Bag<Integer> bag = new BagList<>();

    assertThrows(NoSuchElementException.class, bag::extract);
  }

  @Test
  void extractNoSiempreDevuelveElMismoElemento () {
    Map<Integer, Integer> apariciones = new HashMap<>();

    for (int i = 0; i < 1000; i++) {
      apariciones.merge(bagOf(1, 2, 3).extract(), 1, Integer::sum);
    }

    assertEquals(3, apariciones.size());
    for (int veces : apariciones.values()) {
      assertTrue(veces > 200, "Distribución sospechosa: " + apariciones);
    }
  }

  @Test
  void emptyInVaciaLaBolsaActualEnLaDestino () {
    Bag<Integer> origen = bagOf(1, 2);
    Bag<Integer> destino = bagOf(3);

    origen.emptyIn(destino);

    assertTrue(origen.isEmpty());
    assertEquals(3, destino.size());
    assertTrue(destino.contains(1));
    assertTrue(destino.contains(2));
    assertTrue(destino.contains(3));
  }

  @Test
  void emptyInAdmiteBolsaDeSupertipo () {
    Bag<Integer> origen = bagOf(1, 2);
    Bag<Number> destino = new BagList<>();
    Bag<Object> destinoObject = new BagList<>();

    origen.emptyIn(destino);
    destino.emptyIn(destinoObject);

    assertTrue(origen.isEmpty());
    assertTrue(destino.isEmpty());
    assertEquals(2, destinoObject.size());
  }

  @Test
  void emptyInConLaMismaBolsaNoPierdeElementos () {
    Bag<Integer> bag = bagOf(1, 2);

    bag.emptyIn(bag);

    assertEquals(2, bag.size());
  }

  @Test
  void seComportaComoUnaCollectionDelApi () {
    Bag<Integer> bag = bagOf(4, 9, 2);

    assertEquals(9, Collections.max(bag));
    assertEquals(2, Collections.min(bag));
    assertEquals(1, Collections.frequency(bag, 9));
  }

  @Test
  void sePuedeUsarComoCollectionEnOtrasColecciones () {
    Bag<Integer> bag = bagOf(1, 2, 2);
    Collection<Integer> coleccion = bag;

    List<Integer> lista = new ArrayList<>(coleccion);
    Collections.sort(lista);

    assertEquals(List.of(1, 2, 2), lista);
    assertTrue(coleccion.containsAll(List.of(1, 2)));
    assertSame(bag, coleccion);
  }
}

package eventos;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

// Base de los observadores que muestran texto: lo imprimen y se quedan una copia
public abstract class ObservadorConsola implements ObservadorCombate {

  private final List<String> lineas = new ArrayList<>();

  protected void escribir (String linea) {
    lineas.add(linea);
    System.out.println(linea);
  }

  // Getters
  public List<String> getLineas () { return Collections.unmodifiableList(lineas); }
}

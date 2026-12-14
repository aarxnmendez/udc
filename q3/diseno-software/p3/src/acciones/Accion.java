package acciones;

import arena.Entrenador;
import eventos.ObservadorCombate;

public interface Accion {

  void ejecutar (Entrenador entrenador, Entrenador rival, ObservadorCombate obs);
}

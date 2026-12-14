package acciones;

import arena.Criatura;
import arena.Entrenador;
import eventos.ObservadorCombate;

public class CambiarCriatura implements Accion {

  private final Criatura nueva;

  public CambiarCriatura (Criatura nueva) { this.nueva = nueva; }

  @Override
  public void ejecutar (Entrenador entrenador, Entrenador rival, ObservadorCombate obs) {
    Criatura retirada = entrenador.getActiva();
    entrenador.cambiarA(nueva);
    obs.criaturaCambiada(entrenador, retirada, nueva);
  }

  // Getters
  public Criatura getNueva () { return this.nueva; }
}

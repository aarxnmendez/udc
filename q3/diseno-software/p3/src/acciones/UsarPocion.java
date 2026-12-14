package acciones;

import arena.Criatura;
import arena.Entrenador;
import eventos.ObservadorCombate;

public class UsarPocion implements Accion {

  @Override
  public void ejecutar (Entrenador entrenador, Entrenador rival, ObservadorCombate obs) {
    Criatura activa = entrenador.getActiva();
    entrenador.gastarPocion();
    obs.pocionUsada(entrenador, activa);
    obs.curacion(activa, activa.curar(Entrenador.CURACION_POCION));
  }
}

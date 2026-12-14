package alteraciones;

import arena.Criatura;
import eventos.ObservadorCombate;

public abstract class AlteracionTemporal implements Alteracion {

  public static final int DURACION = 3;

  private int turnosRestantes = DURACION;

  protected abstract void aplicarEfecto (Criatura c, ObservadorCombate obs);

  @Override
  public boolean esAlteracion () { return true; }

  @Override
  public void alFinalDelTurno (Criatura c, ObservadorCombate obs) {
    aplicarEfecto(c, obs);
    turnosRestantes--;
    if (turnosRestantes == 0 && !c.estaDebilitada()) {
      c.quitarAlteracion();
      obs.alteracionTerminada(c, this);
    }
  }

  // Getters
  public int getTurnosRestantes () { return this.turnosRestantes; }
}

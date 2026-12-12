package acciones;

import arena.Criatura;
import arena.Entrenador;
import eventos.ObservadorCombate;
import movimientos.Movimiento;

public class UsarMovimiento implements Accion {

  private final Movimiento movimiento;

  public UsarMovimiento (Movimiento movimiento) { this.movimiento = movimiento; }

  @Override
  public void ejecutar (Entrenador entrenador, Entrenador rival, ObservadorCombate obs) {
    Criatura activa = entrenador.getActiva();
    if (!activa.puedeUsarMovimientos()) {
      obs.noPuedeActuar(activa, activa.getAlteracion());
      return;
    }
    obs.movimientoUsado(activa, movimiento);
    movimiento.usar(activa, rival.getActiva(), obs);
  }

  // Getters
  public Movimiento getMovimiento () { return this.movimiento; }
}

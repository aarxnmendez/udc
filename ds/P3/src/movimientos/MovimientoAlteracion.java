package movimientos;

import alteraciones.Alteracion;
import arena.Criatura;
import eventos.ObservadorCombate;

public class MovimientoAlteracion extends Movimiento {

  private final Alteracion alteracion;

  public MovimientoAlteracion (String nombre, Alteracion alteracion) {
    super(nombre);
    this.alteracion = alteracion;
  }

  @Override
  public boolean esAlteracion () { return true; }

  // Se aplica una copia nueva, cada criatura lleva su propia cuenta de turnos
  @Override
  public void usar (Criatura usuario, Criatura rival, ObservadorCombate obs) {
    Alteracion nueva = alteracion.nueva();
    if (rival.alterar(nueva)) obs.alteracionAplicada(rival, nueva);
    else obs.alteracionSinEfecto(rival, rival.getAlteracion());
  }
}

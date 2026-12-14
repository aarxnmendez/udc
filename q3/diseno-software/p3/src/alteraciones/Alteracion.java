package alteraciones;

import arena.Criatura;
import eventos.ObservadorCombate;

public interface Alteracion {

  String getNombre ();
  boolean esAlteracion ();
  boolean permiteMovimiento ();
  void alFinalDelTurno (Criatura c, ObservadorCombate obs);

  // Crea otra del mismo tipo con los turnos al máximo
  Alteracion nueva ();
}
